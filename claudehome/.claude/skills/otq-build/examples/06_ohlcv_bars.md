# OHLCV bars from trades

**What it does:** Builds 10-minute Open/High/Low/Close/Volume bars from trades with one `COMPUTE` node, then renames the output fields to plain column names.
**Data:** `DEMO_L1::A`, tick type `TRD`, 2003-12-01 09:30 to 16:00 EST5EDT.
**Key EPs:** [`COMPUTE`](../../../../kb/ep/ep_docs/COMPUTE.md) with [`FIRST`](../../../../kb/ep/ep_docs/FIRST.md), [`HIGH`](../../../../kb/ep/ep_docs/HIGH.md), [`LOW`](../../../../kb/ep/ep_docs/LOW.md), [`LAST`](../../../../kb/ep/ep_docs/LAST.md), [`SUM`](../../../../kb/ep/ep_docs/SUM.md); [`RENAME_FIELDS`](../../../../kb/ep/ep_docs/RENAME_FIELDS.md)
**File:** [otq/OHLCV_DEMO_L1_A.otq](otq/OHLCV_DEMO_L1_A.otq)

## Graph
```
TRD ──► NODE_2 COMPUTE(FIRST,HIGH,LOW,LAST,SUM; BUCKET_INTERVAL=600) ──► ROOT RENAME_FIELDS(*.VALUE → plain names)
```

## How it works
1. `NODE_2 = COMPUTE(...)`, tick type `TRD`: runs five aggregations over the same buckets.
   - `FIRST(INPUT_FIELD_NAME='PRICE') OPEN`, `HIGH(...) HIGH`, `LOW(...) LOW`, `LAST(...) CLOSE` on `PRICE`, and `SUM(INPUT_FIELD_NAME='SIZE') VOLUME`. The word after each aggregation is its label.
   - `BUCKET_INTERVAL=600` with the default unit `SECONDS`: one bar per 10 minutes, starting at the query start time.
   - Output fields are named `<label>.<output field>`, here `OPEN.VALUE`, `HIGH.VALUE`, and so on.
2. `ROOT = RENAME_FIELDS(RENAME_FIELDS="OPEN.VALUE=OPEN,...,VOLUME.VALUE=VOLUME")`: turns those names into `OPEN`, `HIGH`, `LOW`, `CLOSE`, `VOLUME`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/OHLCV_DEMO_L1_A.otq::Graph_1" -s 20031201093000 -e 20031201160000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Bar length: `BUCKET_INTERVAL=60` for 1-minute bars, `BUCKET_INTERVAL=0` for one bar over the whole query range.
- Instead of `RENAME_FIELDS`, set `APPEND_OUTPUT_FIELD_NAME=false` on `COMPUTE`; the fields are then named by the label alone.
- Add more aggregations to the list, e.g. `VWAP` (output field `VWAP.VALUE`), as in [07_vwap_time_and_volume_buckets.md](07_vwap_time_and_volume_buckets.md).
- Set `SHOW_INTERVALS_WITHOUT_TICKS=false` to drop bars that had no trades.

## Gotchas
- The bar timestamp is the bucket end: the 09:30–09:40 bar is stamped 09:40.
