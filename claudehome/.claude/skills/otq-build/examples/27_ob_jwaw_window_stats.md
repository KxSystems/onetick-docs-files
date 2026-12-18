# Order book statistics over the 10 seconds before each trade

**What it does:** Takes a 2-level order book snapshot every 5 seconds and joins each trade with statistics over the snapshots of the previous 10 seconds: summed best-ask size, highest best ask, lowest best bid.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick types `PRL` and `TRD`, 2018-02-01 09:00 to 09:30 (EST5EDT).
**Key EPs:** [OB_SNAPSHOT_FLAT](../../../../kb/ep/ep_docs/OB_SNAPSHOT_FLAT.md), [JOIN_WITH_AGGREGATED_WINDOW](../../../../kb/ep/ep_docs/JOIN_WITH_AGGREGATED_WINDOW.md), [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/OB_JWAW_WINDOW_STATS.otq](otq/OB_JWAW_WINDOW_STATS.otq)

## Graph
```
PRL ──► OB_SNAPSHOT_FLAT(BUCKET_INTERVAL=5, MAX_LEVELS=2)  [OB] ──┐
TRD ──► PASSTHROUGH                                        [P]  ──┴► JOIN_WITH_AGGREGATED_WINDOW(BUCKET_INTERVAL=10, AGGREGATION_SOURCE=OB, PASS_SOURCE=P) ──► ROOT
```
Graph section: `Graph_1`.

## How it works
1. **NODE_1 `OB_SNAPSHOT_FLAT`** on `PRL` (price-level book): `BUCKET_INTERVAL=5`, `MAX_LEVELS=2`. One tick every 5 s with `BID_PRICE1, BID_SIZE1, ASK_PRICE1, ASK_SIZE1, ... BID_PRICE2 ...` in flat form. Node name `OB`.
2. **NODE_3 `PASSTHROUGH`** on `TRD`, node name `P`. The join refers to its inputs by these node names.
3. **ROOT `JOIN_WITH_AGGREGATED_WINDOW`**:
   - `AGGREGATION_SOURCE=OB`: the snapshots are aggregated.
   - `PASS_SOURCE=P`: every trade passes through and gets the aggregation result added.
   - `BUCKET_INTERVAL=10`: the window is the 10 seconds before the trade, so it usually holds two 5-second snapshots.
   - `AGGREGATION="SUM(INPUT_FIELD_NAME=ASK_SIZE1),HIGH(INPUT_FIELD_NAME=ASK_PRICE1),LOW(INPUT_FIELD_NAME=BID_PRICE1)"`: no labels and `APPEND_OUTPUT_FIELD_NAME` left at its default (true), so the new fields are `SUM.VALUE`, `HIGH.VALUE`, `LOW.VALUE`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/OB_JWAW_WINDOW_STATS.otq::Graph_1" -s 20180201090000 -e 20180201093000 -timezone America/New_York -readable_time true
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Readable field names: add labels and `APPEND_OUTPUT_FIELD_NAME=false`, e.g. `AGGREGATION="AVERAGE(INPUT_FIELD_NAME=ASK_SIZE1) AVG_ASK_SIZE1,..."`.
- Window and snapshot rate: change `BUCKET_INTERVAL` in the join (window) and in OB_SNAPSHOT_FLAT (sampling).
- Book on every update instead of every 5 s: `OB_SNAPSHOT_FLAT(IS_RUNNING_AGGR=true, MAX_LEVELS=2)`.
- Keep only some trade fields: set `FIELDS` on the PASSTHROUGH node.

## Gotchas
- `-readable_time true` prints timestamps in the machine's local time zone unless you add `-timezone`.
- `SUM` adds up `ASK_SIZE1` across snapshots, so its value depends on how many snapshots fall in the window. Use `AVERAGE` for a size that does not depend on the sampling rate.
