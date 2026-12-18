# Get the last N ticks of a symbol

**What it does:** Returns the last 20 quotes of the query range.
**Data:** `DEMO_L1::AAPL`, tick type `QTE`, 2003-12-01 09:30 to 16:00 America/New_York.
**Key EPs:** [`LAST_TICK`](../../../../kb/ep/ep_docs/LAST_TICK.md)
**File:** [otq/LAST_20_TICKS.otq](otq/LAST_20_TICKS.otq)

## Graph
```
QTE ──► LAST_TICK(NUM_TICKS=20) ──► output
```

## How it works
1. `ROOT = LAST_TICK(NUM_TICKS=20)` with `ROOT_TICK_TYPE = QTE` reads the quotes directly (no separate input node).
   - `NUM_TICKS=20` keeps the last 20 ticks of each bucket.
   - `BUCKET_INTERVAL` is not set, so it is `0`: one bucket covers the whole query range, and you get the last 20 quotes before the end time.
   - LAST_TICK adds a `TICK_TIME` field with the original tick time.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/LAST_20_TICKS.otq::Graph_1" -s 20031201093000 -e 20031201160000 -timezone America/New_York -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Change `NUM_TICKS` for a different N.
- Change `ROOT_TICK_TYPE` to `TRD` for trades.
- Set `BUCKET_INTERVAL=60` to get the last N ticks of every minute instead of the whole range.
- Use `FIRST_TICK(NUM_TICKS=n)` for the first N ticks.

## Gotchas
- `TIMESTAMP` of every output tick is the bucket end (here the query end time). The real tick time is in `TICK_TIME`.
