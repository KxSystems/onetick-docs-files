# OneTick SQL: quick guide

This part is written by hand. The official SQL documentation follows it in full (converted from `<OneTick>/docs/sql*.html` and `arrow_flight_sql.html`). Every example marked **verified** was run on CLOUDDEV on 2026-10-21.

## When to use SQL and when to use a graph

- **SQL** is good for ad-hoc SELECTs, simple aggregations, an as-of join of trades with quotes, and for connecting OneTick to ODBC, Excel, MS SQL, Oracle or Arrow Flight clients. It is translated into an ordinary OneTick graph (`omdsql -save_prefix` saves it), so it is no slower for the same logic.
- **A graph** (`TYPE = GRAPH`) is better for anything beyond that: order books, state, bucketed features, multi-stage queries, writing to a database. The OneTick docs themselves recommend putting the logic in `.otq` files and calling them from SQL with `OTQ_FILES`.

## Tools

| Tool | Use |
|---|---|
| `TYPE = SQL` section in an `.otq` | Store a SQL query next to graph queries. Run it with `tickdb_query -otq_file file.otq::Section`. |
| `omdsql.exe` | An interactive or batch SQL shell. Batch mode: `printf "select ...\ngo\n" \| omdsql.exe -context CLOUDDEV -exit_after_eval -readable_time -display_tz EST5EDT -leading_time`. Add `-save_prefix p` to see the generated `.otq`. |
| OneTick ODBC driver | Excel, BI tools, MS SQL linked server, Oracle heterogeneous services (see the sub-sections below). |
| Arrow Flight SQL | Set the `ARROW_FLIGHT_SERVER_PORT` config variable. Python, Java and other clients are shown below. |

## Rules that trip people up

- **The table is `DB.TICK_TYPE`** (or `DB..TICK_TYPE` in catalog form), for example `US_COMP.TRD` or `US_COMP.NBBO`.
- **`symbol_name`, `start_time` and `end_time` are conditions in the WHERE clause**, not columns you select. Write them in the form `start_time = '2026-10-20 09:30:00 EST5EDT'`.
- **The as-of join is `SAMETIME_AS_EXISTING(t.timestamp, q.timestamp, 0) = TRUE`**. It joins each trade to the quote prevailing at that time.
- **An `.otq` is queried as a view:** `select * from OTQ_FILES."dir/file::Query" where symbol_name = 'DB::SYM'`. It can also be called as a procedure: `exec OTQ_FILES."file::Query" _START_TIME='...',PARAM='v'`. Set parameters in a SELECT with `param_assign('NAME','value') = 1`.
- **A chain query is also a view:** `select * from OTQ_CHAIN."PASSTHROUGH;TRD" where symbol_name=... and start_time=... and end_time=...`.
- **Join output columns are prefixed with the table alias** (`T.PRICE`, `Q.BID_PRICE`).
- **`TYPE = SQL` sections continue lines with a trailing `\`** (see the examples).

## Verified examples (`NVDA_SQL_EXAMPLES.otq`)

```sql
-- TradesFirst10: plain SELECT
SELECT TIMESTAMP, PRICE, SIZE, EXCHANGE FROM US_COMP.TRD
WHERE symbol_name = 'NVDA'
  AND start_time = '2026-10-20 09:30:00 EST5EDT' AND end_time = '2026-10-20 09:31:00 EST5EDT'
LIMIT 10
-- -> 215.96,104,Q / 215.98,15,K / ...

-- TradeStats: aggregations over the interval
SELECT COUNT(*) AS N_TRADES, AVG(PRICE) AS AVG_PRICE, MIN(PRICE) AS LOW, MAX(PRICE) AS HIGH, SUM(SIZE) AS VOLUME
FROM US_COMP.TRD
WHERE symbol_name = 'NVDA'
  AND start_time = '2026-10-20 09:30:00 EST5EDT' AND end_time = '2026-10-20 10:00:00 EST5EDT'
-- -> 210343 trades, avg 214.18, low 212.77, high 216.48, volume 14,302,278

-- TradeWithNbbo: each trade with the prevailing NBBO
SELECT t.TIMESTAMP, t.PRICE, t.SIZE, q.BID_PRICE, q.ASK_PRICE
FROM US_COMP.TRD t, US_COMP.NBBO q
WHERE t.symbol_name = 'NVDA' AND q.symbol_name = 'NVDA'
  AND SAMETIME_AS_EXISTING(t.timestamp, q.timestamp, 0) = TRUE
  AND start_time = '2026-10-20 09:30:00 EST5EDT' AND end_time = '2026-10-20 09:30:05 EST5EDT'
LIMIT 10
-- -> 215.98,15 against bid 215.96 / ask 216.00 ...
```

More SQL `.otq` files in Part 3: `JOIN_A_TRD_AA_QTE.otq` (as-of join on DEMO_L1), `NASDAQ_EQ_EOD.otq`, `NASDAQ_IDX_PROBE.otq`, `NASDAQ_IDX_SYMBOLS.otq`, `DEMO_L1_AA_SIZE_GT_1000.otq`.

> Conversion note: in the official text below, a few multi-line code samples lost their line breaks during HTML conversion (`...QTE qwhere ...` should read `... QTE q` + newline + `where ...`).
