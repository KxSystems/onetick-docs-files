# VWAP and time-weighted price per minute and per volume bucket

**What it does:** Computes VWAP and time-weighted average price two ways, per 1-minute bucket and per bucket of about 4000 shares, and merges both results into one stream tagged by `BUCKET_TYPE`.
**Data:** `DEMO_L1::AAPL`, tick type `TRD`, 2003-12-01 09:30 to 16:00 America/New_York.
**Key EPs:** [`PASSTHROUGH`](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [`COMPUTE`](../../../../kb/ep/ep_docs/COMPUTE.md) with [`VWAP`](../../../../kb/ep/ep_docs/VWAP.md) and [`TW_AVERAGE`](../../../../kb/ep/ep_docs/TW_AVERAGE.md), [`PER_TICK_SCRIPT`](../../../../kb/ep/ep_docs/PER_TICK_SCRIPT.md), [`RENAME_FIELDS`](../../../../kb/ep/ep_docs/RENAME_FIELDS.md), [`ADD_FIELD`](../../../../kb/ep/ep_docs/ADD_FIELD.md), [`MERGE`](../../../../kb/ep/ep_docs/MERGE.md)
**File:** [otq/VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq](otq/VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq)

## Graph
```
TRD ──► NODE_1 PASSTHROUGH ─┬─► NODE_2 COMPUTE(VWAP,TW_AVERAGE; 60 s) ──► NODE_3 RENAME_FIELDS ──► NODE_4 ADD_FIELD(BUCKET_TYPE="PER_MINUTE") ──┐
                            └─► NODE_10 PER_TICK_SCRIPT(BEND) ──► NODE_11 COMPUTE(VWAP,TW_AVERAGE; FLEXIBLE, BEND=1) ──► NODE_12 RENAME_FIELDS ──► NODE_13 ADD_FIELD(BUCKET_TYPE="VOLUME_4000") ──┴──► ROOT MERGE(STABILIZE_SCHEMA=true)
```

## How it works
1. `NODE_1 = PASSTHROUGH`, tick type `TRD`: reads trades once and feeds both branches.
2. `NODE_2 = COMPUTE(COMPUTE="VWAP,TW_AVERAGE",BUCKET_INTERVAL=60,BUCKET_INTERVAL_UNITS=SECONDS)`: VWAP and time-weighted average of `PRICE` per minute.
3. `NODE_3 = RENAME_FIELDS(...)`: `VWAP.VALUE` → `VWAP`, `TW_AVERAGE.VALUE` → `TW_AVERAGE`.
4. `NODE_4 = ADD_FIELD(FIELD=BUCKET_TYPE,VALUE="\"PER_MINUTE\"")`: tags the rows. The escaped quotes make `VALUE` a string literal.
5. `NODE_10 = PER_TICK_SCRIPT(...)`: marks where each volume bucket ends.
   - `static long LOCAL::CUM_SUM` keeps the running size across ticks; `LOCAL::` variables do not become tick fields.
   - When `CUM_SUM / 4000` (integer division) goes up, the script sets `BEND = 1` and resets `CUM_SUM` to 0. Because of the reset, a bucket ends on the first tick where the size since the last bucket end reaches 4000 or more.
   - `BEND`, `CROSSING_NUMBER` and `CSUM` are new tick fields (declared without `LOCAL::`).
6. `NODE_11 = COMPUTE(COMPUTE="VWAP,TW_AVERAGE",BUCKET_INTERVAL_UNITS=FLEXIBLE,BUCKET_END_CRITERIA="BEND=1",BOUNDARY_TICK_BUCKET=PREVIOUS)`: `FLEXIBLE` buckets end when `BUCKET_END_CRITERIA` is true. `PREVIOUS` keeps the `BEND=1` tick in the bucket it closes.
7. `NODE_12`, `NODE_13`: same renaming, tag `VOLUME_4000`.
8. `ROOT = MERGE(STABILIZE_SCHEMA=true)`: one time-ordered stream; `STABILIZE_SCHEMA` gives all output ticks the union of the input fields.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq::VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS" -s 20031201093000 -e 20031201160000 -timezone America/New_York -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Volume bucket size: change `4000` in both places inside `NODE_10`'s script, and the `VOLUME_4000` tag in `NODE_13`.
- Time bucket length: change `BUCKET_INTERVAL=60` in `NODE_2`.
- Symbol: change `SECURITY`; tick type: change `NODE_1_TICK_TYPE`.
- Add more aggregations to both `COMPUTE` lists (and to both `RENAME_FIELDS`).

## Gotchas
- Volume buckets are not exactly 4000 shares: a bucket closes on the tick that reaches 4000, so it can be larger, and one big trade can make a bucket by itself.
- Per-minute rows are stamped with the bucket end (09:31:00 for 09:30–09:31). Volume rows are stamped with the tick that closed the bucket.
- The script state starts at the query start time, so different start times give different volume buckets.
