# CME order book snapshot every minute (top 3 levels)

**What it does:** Rebuilds the order book of one CME futures contract from order-level data and outputs the top 3 price levels per side once a minute, showing only the levels that changed since the previous minute.
**Data:** `CME_FEED::ZTH6`, tick type `PRL_FULL`, 2026-01-07 18:00 to 18:10 (EST5EDT).
**Key EPs:** [OB_SNAPSHOT](../../../../kb/ep/ep_docs/OB_SNAPSHOT.md)
**File:** [otq/CME_TOB_1MIN.otq](otq/CME_TOB_1MIN.otq)

## Graph
```
PRL_FULL ──► OB_SNAPSHOT(BUCKET_INTERVAL=60, MAX_LEVELS=3, SHOW_FULL_DETAIL=true, SHOW_ONLY_CHANGES=true) ──► ROOT
```
Graph section: `Graph_1` (a single node).

## How it works
1. **ROOT `OB_SNAPSHOT`** reads `PRL_FULL` (order-level book updates) and keeps the book state.
   - `BUCKET_INTERVAL=60`: one snapshot at the end of every 60-second bucket.
   - `MAX_LEVELS=3`: top 3 price levels per side.
   - `SHOW_ONLY_CHANGES=true`: output only changed or added levels; a removed level is shown with `SIZE` 0 and `LEVEL` 0. Without it, every snapshot repeats all levels.
   - `SHOW_FULL_DETAIL=true`: when the book's state key has fields besides `PRICE` (here, order fields), each output tick carries all input fields for that entry, not just `PRICE, UPDATE_TIME, SIZE, LEVEL, BUY_SELL_FLAG`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/CME_TOB_1MIN.otq::Graph_1" -s 20260107180000 -e 20260107181000 -timezone America/New_York -readable_time true
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Another contract: change `SECURITY = CME_FEED::ZTH6 0` (symbol naming depends on your CME database).
- Full book every bucket: set `SHOW_ONLY_CHANGES=false`.
- Price-level view only: set `SHOW_FULL_DETAIL=false` (aggregates by price level).
- Snapshot on every update: `BUCKET_INTERVAL=0` with `IS_RUNNING_AGGR=true`.

## Gotchas
- With `SHOW_FULL_DETAIL=true`, an order modify can show as two rows with the same order id: one with `SIZE` 0 at the old level and one at the new level. That is the change being shown, not a data error.
- Check the `BUY_SELL_FLAG` convention of your feed before labelling sides; it differs between data sources.
