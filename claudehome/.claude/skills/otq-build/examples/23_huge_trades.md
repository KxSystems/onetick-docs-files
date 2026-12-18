# Huge trades: trades many times the day's average size

**What it does:** Lists every trade whose size is at least `$MULT` (default 100) times the symbol's average trade size for the day, and in a second graph summarises them per symbol (count, volume, notional, share of the day's volume, largest one).
**Data:** `US_COMP::TSM, QCOM, MU, NVDA, PLTR, ASML, AMZN`, tick type `TRD`, 2026-10-20 09:30 to 16:00 (EST5EDT).
**Key EPs:** [WHERE_CLAUSE](../../../../kb/ep/ep_docs/WHERE_CLAUSE.md), [JOIN_WITH_AGGREGATED_WINDOW](../../../../kb/ep/ep_docs/JOIN_WITH_AGGREGATED_WINDOW.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md), [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/HUGE_TRADES_US_COMP.otq](otq/HUGE_TRADES_US_COMP.otq)

## Graph
```
HugeTrades:
TRD ──► WHERE_CLAUSE(no auction prints)  [name TRD] ──IF──┐
TRD ──► WHERE_CLAUSE(no auction prints)  [name DAY] ──IF──┴► JOIN_WITH_AGGREGATED_WINDOW(AVG_SIZE, DAY_VOLUME, N_TRADES; whole day)
    ──► ADD_FIELDS(SIZE_X_AVG, NOTIONAL) ──► WHERE_CLAUSE(SIZE >= $MULT*AVG_SIZE) ──IF──► PASSTHROUGH(FIELDS=...) ──► ROOT

HugeTradesSummary:
... same five nodes ... ──IF──► COMPUTE(BUCKET_INTERVAL=0: N_HUGE, HUGE_VOLUME, ...) ──► ADD_FIELDS(HUGE_PCT_OF_VOLUME) ──► ROOT
```

## How it works
1. **NODE_1 / NODE_2 `WHERE_CLAUSE`** both read `TRD` and keep `SIZE > 0 AND NOT REGEX_MATCH(COND, '.*[$EXCLUDE_COND].*')`. Any sale-condition character in `$EXCLUDE_COND` (default `OQ6M59`: opening print, official open, closing print, official close, reopening print, corrected close) drops the trade, so auctions and official prints neither count as huge nor move the average. The two copies get node names `TRD` (trades to test) and `DAY` (trades for the average), because the join needs named inputs.
2. **NODE_3 `JOIN_WITH_AGGREGATED_WINDOW`** `AGGREGATION_SOURCE=DAY, PASS_SOURCE=TRD, BUCKET_INTERVAL=0, PASS_SOURCE_DELAY_MSEC=-86400000, APPEND_OUTPUT_FIELD_NAME=false`. With `BUCKET_INTERVAL=0` the aggregation covers all `DAY` ticks from the query start up to the trade time minus `PASS_SOURCE_DELAY_MSEC`. The delay of −24 h moves that end 24 h past each trade, so every trade sees the average of the whole interval (`AVG_SIZE`), the total volume (`DAY_VOLUME`) and the trade count (`N_TRADES`).
3. **NODE_4 `ADD_FIELDS`**: `SIZE_X_AVG` = SIZE / AVG_SIZE, `NOTIONAL` = PRICE × SIZE.
4. **NODE_5 `WHERE_CLAUSE`** `SIZE >= $MULT * AVG_SIZE`.
5. **HugeTrades ROOT `PASSTHROUGH`** keeps price, size, notional, the averages, exchange and condition.
6. **HugeTradesSummary NODE_6 `COMPUTE`** `BUCKET_INTERVAL=0`: one row per symbol with count, total size and notional of huge trades, largest multiple and size, plus the day's `AVG_SIZE`, `N_TRADES`, `DAY_VOLUME`. **ROOT** adds `HUGE_PCT_OF_VOLUME`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/HUGE_TRADES_US_COMP.otq::HugeTrades" -s 20261020093000 -e 20261020160000 -timezone America/New_York -readable_time true -otq_params MULT=100,EXCLUDE_COND=OQ6M59
tickdb_query -context <CONTEXT> -otq_file "otq/HUGE_TRADES_US_COMP.otq::HugeTradesSummary" -s 20261020093000 -e 20261020160000 -timezone America/New_York -readable_time true -otq_params MULT=100,EXCLUDE_COND=OQ6M59
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Threshold: `MULT=50`.
- Keep every print, auctions included: `EXCLUDE_COND=~` (a character no trade uses).
- Symbols: edit the `SECURITY` lines in both sections, or use `-symbol_file`.

## Gotchas
- Run one trading day per query. The average covers the whole query interval, so a multi-day run compares each trade with a multi-day average.
- The −24 h delay makes the join look ahead: a trade early in the day is compared with an average that includes later trades. Fine for history, not usable live. For a live version that uses only the average so far, see [30_huge_trades_cep_alert.md](30_huge_trades_cep_alert.md).
