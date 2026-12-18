# Moving-average crossover on daily trade size (simple moving averages)

**What it does:** For each of seven large-cap stocks, computes the average trade size per day, a trailing 15-day and 200-day simple moving average of it, and flags the day the 15-day average crosses the 200-day one.
**Data:** `US_COMP::AAPL, NVDA, AMZN, META, MSFT, GOOGL, TSLA`, tick type `TRD`, 2025-01-01 to 2026-08-18 (America/New_York).
**Key EPs:** [AVERAGE](../kb/ep/ep_docs/AVERAGE.md), [WHERE_CLAUSE](../kb/ep/ep_docs/WHERE_CLAUSE.md), [PER_TICK_SCRIPT](../kb/ep/ep_docs/PER_TICK_SCRIPT.md), [PASSTHROUGH](../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/MAG7_SIZE_MA_15_200_CROSSOVER_SMA.otq](otq/MAG7_SIZE_MA_15_200_CROSSOVER_SMA.otq)

## Graph
```
TRD ──► PASSTHROUGH ──► AVERAGE(1 day, SIZE→DAILY_AVG_SIZE) ──► WHERE_CLAUSE(DAILY_AVG_SIZE != NAN()) ──IF──►
    AVERAGE(15 ticks, sliding → MA_15) ──► AVERAGE(200 ticks, sliding → MA_200) ──► PER_TICK_SCRIPT(CROSS_SIGNAL) ──► ROOT
```
Graph section: `Graph_1`. Seven unbound `SECURITY` lines, so the graph runs once per symbol.

## How it works
1. **NODE_1 `PASSTHROUGH`** reads `TRD`.
2. **NODE_2 `AVERAGE`** `BUCKET_INTERVAL=1, BUCKET_INTERVAL_UNITS=DAYS, INPUT_FIELD_NAME=SIZE, OUTPUT_FIELD_NAME=DAILY_AVG_SIZE`: one tick per calendar day with the average trade size. The tick is stamped at the end of the bucket (next midnight).
3. **NODE_5 `WHERE_CLAUSE`** `DAILY_AVG_SIZE != NAN()`: a day with no trades (weekend, holiday) still produces a tick, with NaN. This filter removes those ticks, so the next windows count trading days only. Per the built-in function docs, comparing to `NAN()` is the way to test for NaN.
4. **NODE_3 `AVERAGE`** `BUCKET_INTERVAL=15, BUCKET_INTERVAL_UNITS=TICKS, IS_RUNNING_AGGR=true, ALL_FIELDS_FOR_SLIDING=true, OUTPUT_FIELD_NAME=MA_15`: a sliding window over the last 15 daily ticks. `ALL_FIELDS_FOR_SLIDING=true` outputs one tick per arriving day with all input fields plus `MA_15` (and no extra ticks when old values leave the window).
5. **NODE_4 `AVERAGE`** same settings with `BUCKET_INTERVAL=200`, output `MA_200`. It is chained after NODE_3, so each tick carries both averages.
6. **ROOT `PER_TICK_SCRIPT`**: `CUR_STATE` = 1 if `MA_15 > MA_200`, -1 if below, 0 if equal. `static long LOCAL::PREV_STATE` keeps the previous state between ticks (and per symbol, since each unbound symbol runs its own copy of the graph). `CROSS_SIGNAL` = 1 when the state turns to 1, -1 when it turns to -1, else 0. `CUR_STATE` and `CROSS_SIGNAL` are declared without `LOCAL::`, so they become output fields.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/MAG7_SIZE_MA_15_200_CROSSOVER_SMA.otq::Graph_1" -s 20250101000000 -e 20260818000000 -timezone America/New_York -readable_time true
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Symbols: edit the `SECURITY = US_COMP::<TICKER> 0` lines, or pass a symbol file with `-symbol_file`.
- Window lengths: change `BUCKET_INTERVAL=15` / `=200` in NODE_3 / NODE_4 (they count trading days).
- Measure: change `INPUT_FIELD_NAME=SIZE` in NODE_2 to `PRICE` for a price crossover.
- No output until the window is full: add `PARTIAL_BUCKET_HANDLING=DISCARD` to NODE_3 / NODE_4.

## Gotchas
- Without the NaN filter, empty days enter the 15/200-tick windows, so "15 days" becomes 15 calendar days, and a window full of NaN days compares as a false "cross".
- During the first 15 days both windows hold the same days, so `MA_15 = MA_200`. The first day they differ is flagged as a cross. Ignore signals in the warm-up, and start the query at least 200 trading days before the period you care about.
- US_COMP lists Alphabet class A as `GOOGL`. `GOOGLE` returns rows with NaN only.
- For an exponential version see [21_ma_crossover_ema.md](21_ma_crossover_ema.md).
