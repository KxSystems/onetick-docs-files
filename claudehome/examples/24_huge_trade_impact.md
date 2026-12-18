# Huge-trade impact: mid-price move after large trades

**What it does:** Event study of huge trades (size at least `$MULT` times the day's average trade size). Each trade gets a buy/sell side from the prevailing NBBO and the mid-price return 1, 5, 30 and 60 minutes later and at the close. A second graph averages the returns and hit rates per side.
**Data:** `US_COMP::TSM, QCOM, MU, NVDA, PLTR, ASML, AMZN`, tick types `TRD` and `NBBO`, 2026-10-20 09:30 to 16:00 (EST5EDT).
**Key EPs:** [JOIN_WITH_AGGREGATED_WINDOW](../kb/ep/ep_docs/JOIN_WITH_AGGREGATED_WINDOW.md), [WHERE_CLAUSE](../kb/ep/ep_docs/WHERE_CLAUSE.md), [ADD_FIELDS](../kb/ep/ep_docs/ADD_FIELDS.md), [COMPUTE](../kb/ep/ep_docs/COMPUTE.md), [PASSTHROUGH](../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/HUGE_TRADE_IMPACT.otq](otq/HUGE_TRADE_IMPACT.otq)

## Graph
```
Events:
TRD  ──► WHERE_CLAUSE(no excluded COND, SIZE>=$MIN_SIZE) [EV0] ──IF──┐
NBBO ──► WHERE_CLAUSE(valid) ──IF──► ADD_FIELDS(MID) [NBBO] ─────────┼──────────────┬──────┬──────┬──────┐
                                                                      ▼              ▼      ▼      ▼      ▼
         JWAW(prevailing BID/ASK/MID0) ──► ADD_FIELDS(SIDE) [EV1] ──► JWAW(+1m) ──► JWAW(+5m) ──► JWAW(+30m) ──► JWAW(+60m) ──► JWAW(+24h, close)
     ──► ADD_FIELDS(RET_*) [EVR] ──┐
TRD  ──► WHERE_CLAUSE(no excluded COND) [DAY] ──IF──┴► JWAW(AVG_SIZE, +24h)  ◄── look-ahead on trades, LAST
     ──► WHERE_CLAUSE(SIZE >= $MULT*AVG_SIZE) ──IF──► ADD_FIELDS(OK_*, HIT_*, SIZE_X_AVG, NOTIONAL) ──► PASSTHROUGH(FIELDS=...) ──► ROOT

Impact:
... same nodes up to ADD_FIELDS(OK_*, HIT_*) ... ──► ADD_FIELDS(per-horizon counters) ──► COMPUTE(GROUP_BY=SIDE) ──► ADD_FIELDS(AVG_RET_*, HIT_RATE_*) ──► PASSTHROUGH ──► ROOT
```
(JWAW = JOIN_WITH_AGGREGATED_WINDOW; names in brackets are node names used as join sources.)

## How it works
1. **Candidates (NODE_1 `EV0`)**: `TRD` without sale conditions in `$EXCLUDE_COND` (default `OQ6M597`: opening/closing prints, official open/close, reopening, corrected close, QCT) and `SIZE >= $MIN_SIZE`. `MIN_SIZE` only speeds things up; keep it below `$MULT` × the smallest expected average.
2. **Quotes (NODE_2, NODE_3 `NBBO`)**: valid NBBO, plus `MID`.
3. **Prevailing quote (NODE_4)**: JWAW with `BUCKET_INTERVAL=0` and `LAST(BID_PRICE/ASK_PRICE/MID)`. `BOUNDARY_AGGR_TICK_BEHAVIOR=NEXT_WINDOW` leaves out quotes with the same timestamp as the trade, which are often caused by it.
4. **Side (NODE_5 `EV1`)**: Lee-Ready: at/above ask = +1 (buy), at/below bid = −1 (sell), inside the spread by side of the mid, exactly at mid = 0.
5. **Forward mids (NODE_6..NODE_10)**: one JWAW per horizon on the `NBBO` source with `PASS_SOURCE_DELAY_MSEC` = −60000, −300000, −1800000, −3600000, −86400000. A negative delay joins each trade with the aggregation at trade time + |delay|, so `LAST(MID)` is the mid that horizon later (or the last quote of the interval if the horizon runs past the end). Each join's output is the next one's `PASS_SOURCE`.
6. **Returns (NODE_11 `EVR`)**: `RET_h` = 10000 × (MID_h − MID0) / MID0, in bps.
7. **Day average (NODE_12 `DAY`, NODE_13)**: JWAW on all filtered trades with `BUCKET_INTERVAL=0, PASS_SOURCE_DELAY_MSEC=-86400000`, so each candidate gets the average trade size of the whole interval. This is the only look-ahead join on a different stream, and it is placed after all NBBO joins (see Gotchas).
8. **Filter and score (NODE_14, NODE_15)**: keep `SIZE >= $MULT * AVG_SIZE`; `OK_h` = 1 when the horizon fits before the query end (`_END_TIME - TIMESTAMP`), `HIT_h` = 1 if the mid moved in the `SIDE` direction, 0 against, −1 unknown side or no move.
9. **Impact graph (NODE_16..ROOT)**: per-horizon counters that skip events whose horizon runs past the end, `COMPUTE(GROUP_BY=SIDE, BUCKET_INTERVAL=0)`, then `AVG_RET_h`, `HIT_RATE_h` (0.5 = no skill) and `SN_h` (events counted).

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/HUGE_TRADE_IMPACT.otq::Events" -s 20261020093000 -e 20261020160000 -timezone America/New_York -readable_time true -otq_params MULT=100,EXCLUDE_COND=OQ6M597,MIN_SIZE=500
tickdb_query -context <CONTEXT> -otq_file "otq/HUGE_TRADE_IMPACT.otq::Impact" -s 20261020093000 -e 20261020160000 -timezone America/New_York -readable_time true -otq_params MULT=100,EXCLUDE_COND=OQ6M597,MIN_SIZE=500
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Horizons: change the `PASS_SOURCE_DELAY_MSEC` values (and labels) in NODE_6..NODE_10, and the matching `60000`, `300000` ... constants in NODE_15.
- Threshold: `MULT=50`; lower `MIN_SIZE` too if averages are small.
- Pool several days (one query per day, then combine) before trusting `HIT_RATE_h`.

## Gotchas
- **Keep the 24-hour look-ahead join on trades (NODE_13) last, after every NBBO join.** When it was placed before the NBBO joins, all forward mids came out wrong. A join with a large negative `PASS_SOURCE_DELAY_MSEC` can only emit a trade once its aggregation input has moved that far past it, so the trade reaches later joins out of step with the quote stream they read. The NBBO joins themselves are ordered by increasing look-ahead.
- `MID_h`, `RET_h` and `HIT_h` look into the future. They are for evaluation only and cannot be computed live.
- Run one trading day per query: the average and the "close" horizon are taken over the query interval.
