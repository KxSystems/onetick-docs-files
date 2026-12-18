# Constant-volume buckets

**What it does:** Groups trades into buckets of about 1000 shares and outputs the total size of each bucket, next to the per-tick view that shows where each bucket ends.
**Data:** `DEMO_L1::A`, tick type `TRD`, 2003-12-01 09:30 to 16:00 EST5EDT.
**Key EPs:** [`PASSTHROUGH`](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [`PER_TICK_SCRIPT`](../../../../kb/ep/ep_docs/PER_TICK_SCRIPT.md), [`SUM`](../../../../kb/ep/ep_docs/SUM.md), [`MERGE`](../../../../kb/ep/ep_docs/MERGE.md)
**File:** [otq/CONSTANT_VOLUME_BUCKETS.otq](otq/CONSTANT_VOLUME_BUCKETS.otq)

## Graph
```
TRD ──► NODE_2 PASSTHROUGH(PRICE,SIZE) ──► NODE_5 PER_TICK_SCRIPT(BEND) ─┬─► NODE_6 PASSTHROUGH ─────────────────────────────┐
                                                                          └─► NODE_8 SUM(SIZE; FLEXIBLE, BEND=1) → SIZEVOL ───┴──► ROOT MERGE
```

## How it works
1. `NODE_2 = PASSTHROUGH(FIELDS="PRICE,SIZE")`, tick type `TRD`: keeps only price and size.
2. `NODE_5 = PER_TICK_SCRIPT(...)`: marks bucket ends.
   - `static long LOCAL::CUM_SUM` keeps the size added since the last bucket end; `static` keeps the value between ticks, and `LOCAL::` variables do not become tick fields.
   - On each tick: `PREV_SUM = CUM_SUM`, then `CUM_SUM += SIZE`. If `CUM_SUM / 1000 > PREV_SUM / 1000` (integer division), the script sets `BEND = 1` and resets `CUM_SUM` to 0. Because of the reset, this fires on the first tick where the size since the last bucket end reaches 1000 or more.
   - New tick fields: `BEND` (1 on the closing tick, else 0), `CROSSING_NUMBER` (`CUM_SUM / 1000` on the closing tick, else 0), `CSUM` (size accumulated so far in the bucket, including this tick).
3. `NODE_6 = PASSTHROUGH`: passes the marked ticks on unchanged, so you can see `BEND` and `CSUM` per tick.
4. `NODE_8 = SUM(BUCKET_INTERVAL_UNITS=FLEXIBLE,BUCKET_END_CRITERIA="BEND=1",BOUNDARY_TICK_BUCKET=PREVIOUS,OUTPUT_FIELD_NAME=SIZEVOL,INPUT_FIELD_NAME=SIZE)`:
   - `FLEXIBLE` units: a bucket ends when `BUCKET_END_CRITERIA` is true, not after a fixed time.
   - `BOUNDARY_TICK_BUCKET=PREVIOUS`: the `BEND=1` tick is the last tick of the bucket it closes (with the default `NEW` it would start the next bucket).
   - The sum is written to `SIZEVOL`.
5. `ROOT = MERGE`: interleaves the per-tick rows and the bucket rows by time.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/CONSTANT_VOLUME_BUCKETS.otq::Graph_1" -s 20031201093000 -e 20031201160000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Bucket size: change `1000` in both places in `NODE_5`'s script.
- Only the bucket totals: set `ROOT_SOURCE = NODE_8` (or remove `NODE_6`).
- More statistics per bucket: replace `SUM` with `COMPUTE` and the same bucket parameters, as in [07_vwap_time_and_volume_buckets.md](07_vwap_time_and_volume_buckets.md).

## Gotchas
- Buckets are not exactly 1000 shares: the bucket closes on the tick that reaches 1000, so it can be larger, and one large trade can make a bucket by itself.
- The script state starts at the query start time, so a different start time gives different buckets.
- The two MERGE inputs have different fields, so `tickdb_query` prints a new header line each time the row type changes.
