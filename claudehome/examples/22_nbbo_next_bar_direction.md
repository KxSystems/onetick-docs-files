# Next-bar price direction from NBBO features

**What it does:** Builds one bar per `$BUCKET` seconds from NBBO quotes with three features (book imbalance, microprice deviation, order flow imbalance) plus 5-bar momentum, votes them into an UP / DOWN / FLAT prediction for the next bar, and scores the prediction against what happened.
**Data:** `US_COMP::NVDA` (parameter `$SYMBOL`), tick type `NBBO`, 2026-10-20 09:30 to 16:00 (EST5EDT).
**Key EPs:** [WHERE_CLAUSE](../kb/ep/ep_docs/WHERE_CLAUSE.md), [ADD_FIELDS](../kb/ep/ep_docs/ADD_FIELDS.md), [COMPUTE](../kb/ep/ep_docs/COMPUTE.md), [PASSTHROUGH](../kb/ep/ep_docs/PASSTHROUGH.md), [CORRELATION](../kb/ep/ep_docs/CORRELATION.md)
**File:** [otq/NVDA_DIRECTION.otq](otq/NVDA_DIRECTION.otq)

## Graph
Two graph sections share the first six nodes.
```
Signals:
NBBO ──► WHERE_CLAUSE(two-sided, uncrossed) ──IF──► ADD_FIELDS(MID, IMB1, MICRO_DEV, OFI) ──► COMPUTE(bars of $BUCKET s)
     ──► ADD_FIELDS(MOM_5, SCORE, PRED_DIR, PREDICTION) ──► ADD_FIELDS(NEXT_RET, HIT) ──► PASSTHROUGH(FIELDS=...) ──► ROOT

Summary:
... same six nodes ... ──► WHERE_CLAUSE(FUT_MID > 0) ──IF──► ADD_FIELDS(counters)
     ──► COMPUTE(BUCKET_INTERVAL=0: correlations, counts) ──► ADD_FIELDS(HIT_RATE, BASE_UP_RATE) ──► ROOT
```

## How it works
1. **NODE_1** reads `NBBO`. **NODE_2 `WHERE_CLAUSE`** keeps quotes with both sizes > 0 and `ASK_PRICE > BID_PRICE`; NODE_3 takes the `..IF` branch.
2. **NODE_3 `ADD_FIELDS`** per quote:
   - `MID` = (bid + ask) / 2
   - `IMB1` = (bid size − ask size) / (bid size + ask size), top-of-book imbalance
   - `MICRO_DEV` = size-weighted microprice − mid
   - `OFI` = order flow imbalance from the change in best bid/ask price and size versus the previous quote (`BID_PRICE[-1]` etc.). The `BID_PRICE[-1] > 0` guard returns 0 on the first quote.
3. **NODE_4 `COMPUTE`** `BUCKET_INTERVAL=$BUCKET, APPEND_OUTPUT_FIELD_NAME=false`: one bar per bucket with last `MID`/`BID`/`ASK`, average `IMB` and `MICRO_DEV`, summed `OFI`. `APPEND_OUTPUT_FIELD_NAME=false` keeps plain field names (`MID`, not `MID.VALUE`).
4. **NODE_5 `ADD_FIELDS`**: `MOM_5` = MID − MID 5 bars ago; `SCORE` = SIGN(IMB) + SIGN(OFI) + SIGN(MOM_5), range −3..+3; `PRED_DIR` = SIGN(SCORE); `PREDICTION` = "UP" / "DOWN" / "FLAT".
5. **NODE_6 `ADD_FIELDS`** (evaluation only): `MID[1]` is the next bar's mid. `NEXT_RET` = next mid − mid; `HIT` = 1 right, 0 wrong, −1 no prediction or no move.
6. **Signals ROOT `PASSTHROUGH(FIELDS=...)`** keeps the listed fields.
7. **Summary**: NODE_7 drops the last bar (no next bar), NODE_8 adds 0/1 counters, NODE_9 `COMPUTE` with `BUCKET_INTERVAL=0` aggregates the whole interval into one row (correlation of each feature and of `SCORE` with `NEXT_RET`, counts), ROOT computes `HIT_RATE` = hits / signalled bars and `BASE_UP_RATE` (share of moving bars that went up, the naive benchmark).

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/NVDA_DIRECTION.otq::Signals" -s 20261020093000 -e 20261020160000 -timezone America/New_York -readable_time true -otq_params SYMBOL=US_COMP::NVDA,BUCKET=60
tickdb_query -context <CONTEXT> -otq_file "otq/NVDA_DIRECTION.otq::Summary" -s 20261020093000 -e 20261020160000 -timezone America/New_York -readable_time true -otq_params SYMBOL=US_COMP::NVDA,BUCKET=60
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Symbol: `-otq_params SYMBOL=US_COMP::AAPL`.
- Bar length: `BUCKET=10` for 10-second bars.
- Momentum lookback: change the `[-5]` offsets in NODE_5.
- `HIT_RATE` near 0.5 means no skill; compare it with `BASE_UP_RATE` and run several days before drawing conclusions.

## Gotchas
- `MID[1]` reads the next tick, i.e. the future. It is used only in the evaluation fields (`FUT_MID`, `NEXT_RET`, `HIT`); never use positive offsets in a live signal.
- `ADD_FIELDS` cannot use a field created in the same node. That is why NODE_5 repeats the `MOM_5` expression inside `SCORE`, `PRED_DIR` and `PREDICTION`, and why the evaluation fields sit in a separate node.
