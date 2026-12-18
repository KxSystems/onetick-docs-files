# Moving-average crossover on daily trade size (exponential, in a script)

**What it does:** Same signal as [20_ma_crossover_sma.md](20_ma_crossover_sma.md), but the 15-day and 200-day averages are exponential moving averages kept in `PER_TICK_SCRIPT` state variables instead of sliding-window aggregations.
**Data:** `US_COMP::AAPL, NVDA, AMZN, META, MSFT, GOOGL, TSLA`, tick type `TRD`, 2025-01-01 to 2026-08-18 (America/New_York).
**Key EPs:** [AVERAGE](../kb/ep/ep_docs/AVERAGE.md), [WHERE_CLAUSE](../kb/ep/ep_docs/WHERE_CLAUSE.md), [PER_TICK_SCRIPT](../kb/ep/ep_docs/PER_TICK_SCRIPT.md), [PASSTHROUGH](../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/MAG7_SIZE_MA_15_200_CROSSOVER.otq](otq/MAG7_SIZE_MA_15_200_CROSSOVER.otq)

## Graph
```
TRD ──► PASSTHROUGH ──► AVERAGE(1 day, SIZE→DAILY_AVG_SIZE) ──► WHERE_CLAUSE(DAILY_AVG_SIZE != NAN()) ──IF──► PER_TICK_SCRIPT(EMA15, EMA200, CROSS_SIGNAL) ──► ROOT
```
Graph section: `Graph_1`. Seven unbound `SECURITY` lines, one graph copy per symbol.

## How it works
1. **NODE_1 `PASSTHROUGH`** reads `TRD`.
2. **NODE_2 `AVERAGE`** `BUCKET_INTERVAL=1, BUCKET_INTERVAL_UNITS=DAYS, INPUT_FIELD_NAME=SIZE`: one tick per calendar day, field `DAILY_AVG_SIZE`.
3. **NODE_5 `WHERE_CLAUSE`** `DAILY_AVG_SIZE != NAN()` drops days without trades. This matters more here than in the SMA version: one NaN fed into the EMA recurrence makes every later value NaN.
4. **ROOT `PER_TICK_SCRIPT`**:
   - `static double LOCAL::EMA15`, `LOCAL::EMA200`, `LOCAL::INITIALIZED`, `LOCAL::PREV_STATE` keep their values from tick to tick (static `LOCAL::` variables are initialised once and are not output fields).
   - First day: both EMAs are set to `DAILY_AVG_SIZE`. After that: `EMA = ALPHA * x + (1 - ALPHA) * EMA` with `ALPHA = 2 / (N + 1)`, N = 15 and 200.
   - `CUR_STATE` and `CROSS_SIGNAL` work as in the SMA version. `MA_15` / `MA_200` copy the EMAs into output fields.
   - All declarations come before the first statement, as the script language requires.
   - Non-static declarations without `LOCAL::` (`ALPHA15`, `ALPHA200`, `CUR_STATE`, `CROSS_SIGNAL`, `MA_15`, `MA_200`) become output fields.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/MAG7_SIZE_MA_15_200_CROSSOVER.otq::Graph_1" -s 20250101000000 -e 20260818000000 -timezone America/New_York -readable_time true
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- EMA lengths: change `15.0` / `200.0` in the `ALPHA15` / `ALPHA200` lines.
- Symbols: edit the `SECURITY` lines or use `-symbol_file`.
- To hide the helper fields, add a `PASSTHROUGH(FIELDS="DAILY_AVG_SIZE,MA_15,MA_200,CROSS_SIGNAL")` after the script.

## Gotchas
- On the second day the EMAs move apart from their common seed, and that day is flagged as a cross. Treat early signals as warm-up.
- An EMA never "forgets" the seed fully; a 200-day EMA needs a long history before it settles. Start the query well before the period you analyse.
- SMA or EMA: the SMA version ([20](20_ma_crossover_sma.md)) uses only built-in aggregations; this version shows how to keep your own state in `PER_TICK_SCRIPT`.
