# Join trades and quotes on exact timestamp

**What it does:** Joins each trade with the quotes that have exactly the same timestamp. Trades without such a quote are dropped.
**Data:** `DEMO_L1::AA`, tick types `TRD` and `QTE`, 2003-12-01 00:00 to 17:00 EST5EDT.
**Key EPs:** [`PASSTHROUGH`](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [`JOIN`](../../../../kb/ep/ep_docs/JOIN.md)
**File:** [otq/TRD_QTE_EXACT_TIME_JOIN.otq](otq/TRD_QTE_EXACT_TIME_JOIN.otq)

## Graph
```
TRD ──► NODE_1 PASSTHROUGH (name TRD) ──┐
QTE ──► NODE_2 PASSTHROUGH (name QTE) ──┴──► ROOT JOIN(TRD.TIMESTAMP = QTE.TIMESTAMP, INNER)
```

## How it works
1. `NODE_1 = PASSTHROUGH`, tick type `TRD`, `NODE_1_NAME = TRD`.
2. `NODE_2 = PASSTHROUGH`, tick type `QTE`, `NODE_2_NAME = QTE`. JOIN needs a name on each input; the names are used in `JOIN_CRITERIA` and as field prefixes.
3. `ROOT = JOIN(JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP",JOIN_TYPE=INNER,LEFT_SOURCE=TRD)`:
   - Timestamp equality is one of the time restrictions JOIN optimizes, so it does not keep the whole input in memory.
   - `INNER`: only matching pairs are output.
   - `LEFT_SOURCE=TRD`: `TRD.*` fields come first.
   - `ADD_SOURCE_PREFIX` defaults to `TRUE`, so output fields are `TRD.PRICE`, `QTE.BID_PRICE`, and so on, plus `TRD.TIMESTAMP` and `QTE.TIMESTAMP`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/TRD_QTE_EXACT_TIME_JOIN.otq::Graph_1" -s 20031201000000 -e 20031201170000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- `JOIN_TYPE=LEFT_OUTER` keeps every trade; trades with no same-time quote get empty `QTE.*` fields. Useful to measure how many trades have an exact quote.
- Allow a small window, e.g. `TRD.TIMESTAMP - QTE.TIMESTAMP <= 5` (milliseconds) together with `TRD.TIMESTAMP >= QTE.TIMESTAMP`.
- Add a field condition, e.g. `... AND TRD.EXCHANGE = QTE.EXCHANGE`, or use `JOIN_KEYS=EXCHANGE`.
- Change `SECURITY` for another symbol.

## Gotchas
- A trade is joined with every quote at the same timestamp, so one trade can appear in several output rows. If you need one quote per trade, use `SAMETIME_AS_EXISTING` ([11_sql_asof_trade_quote_join.md](11_sql_asof_trade_quote_join.md)) or `TRD_QUOTE_JOIN`.
