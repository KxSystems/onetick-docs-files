# OneTick SQL: practical guide

How to query OneTick with SQL, and how to keep SQL inside `.otq` files.

The guide combines the OneTick docs (`docs/sql.html`, `docs/sql_examples.html`, build `rel_20260924_update1`) with tests run on 2026-10-19/20 in the **default context** against the training database `TRAIN_A_PRL_TRD`. Every example in sections 6–8 was run, and the results shown are real output.

---

## 1. What OneTick SQL is

- It is a **front end, not a separate engine**. Every SQL statement is translated into an ordinary OneTick graph (EPs such as `PASSTHROUGH`, `COMPUTE`, `JOIN`, `LIMIT`) and then run like any other query.
- It supports a **subset of SQL**: `SELECT` (with joins, subqueries, `GROUP BY`, `HAVING`, window functions, `ORDER BY`, `LIMIT/OFFSET`, `UNION ALL`), plus `EXEC`/`CALL` of OTQ files, and `INSERT`/`UPDATE`/`DELETE` for corrections.
- There are four ways to run it:

| Way | Tool | Notes |
|---|---|---|
| Interactive or batch | `bin/omdsql.exe` | End each query with a line `go`, and finish with `quit`. |
| Inside an OTQ file | `TYPE = SQL` query | Run it with `tickdb_query.exe`, the Designer, or a dashboard. See §4. |
| Converted to a graph OTQ | `omdsql.exe -save_prefix` | Saves the translated graph as a normal `TYPE = GRAPH` OTQ. See §4. |
| ODBC / Arrow Flight SQL | OneTick ODBC driver, `arrow_flight_sql_server` | For Excel, BI tools, pyodbc. |

---

## 2. Data model mapping

| SQL concept | OneTick concept | Example |
|---|---|---|
| schema (owner) | database | `TRAIN_A_PRL_TRD` |
| table | tick type | `TRAIN_A_PRL_TRD.TRD`, `TRAIN_A_PRL_TRD.PRL` |
| row | tick | |
| implicit columns | `TIMESTAMP`, `SYMBOL_NAME`, and `TICK_TYPE` (output only) | |
| view / procedure | OTQ file | `OTQ_FILES."path/file.otq::Query"` |
| view | chain query | `OTQ_CHAIN."PASSTHROUGH;TRD"` |

- **Table naming:** `DB.TT`, `DB..TT` and `.DB.TT` are all accepted.
- **Columns:** the column set is the union of all symbols' schemas. Selecting a field that doesn't exist in a database table returns empty values instead of an error. That leniency does **not** apply to OTQ files.
- **Case:** field names are uppercased. Double-quote names that contain special characters, e.g. `"PRICE.VALUE"` from an OTQ output.

---

## 3. Mandatory WHERE parts: time and symbols

Every query against a database needs a **time range** and a **symbol set**. Queries against an OTQ can take both from the OTQ instead.

### Time
```sql
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT'
```
- **Formats:** `'YYYY-MM-DD hh:mm[:ss[.fffffffff]] [TZ]'`, `'YYYYMMDDhhmmss.nnn'`, `{ts '...'}`, or a OneTick time expression such as `'NOW()'` or `'PARSE_TIME(''%Y-%m-%d'',''2018-02-01'',''GMT'')'`.
- **No time zone given:** the time is read as **local machine time**, so always give a time zone. Alternatively, set one for the whole query with `assign_query_property('tz','EST5EDT') = 1`.
- **`TIMESTAMP` conditions:** `timestamp >= t`, `timestamp < t` and `timestamp IN (...)` also define the range.
- **Combining:** all time conditions must be AND-ed with the rest of the WHERE clause.

### Symbols
```sql
SYMBOL_NAME = 'MSFT'
SYMBOL_NAME IN ('MSFT','ORCL')
SYMBOL_NAME LIKE 'M%'            -- also NOT LIKE, ILIKE
SYMBOL_NAME IN (SELECT ... )     -- subquery returning one column or a SYMBOL_NAME column
SYMBOL_NAME = '_ALL_SYMBOLS_'    -- every symbol (same as LIKE '%');  '_ALL_DATA_' = all ticks of the tick type at once
```
- **The database comes from the table.** Write `'MSFT'`, not `'TRAIN_A_PRL_TRD::MSFT'`. A `db::` prefix is allowed, and it then also appears in the output.
- **`LIKE` can be heavy.** It scans every symbol of the database in the query range.

### Other WHERE helpers

| Pseudo-condition | Meaning |
|---|---|
| `symbol_date = 20180201` | Symbol date. |
| `t.init_lookback = 300` | Start with the last tick from up to 300 s before start time (`GO_BACK_TO_FIRST_TICK`). |
| `param_assign('NAME','value') = 1` | Set an OTQ parameter when selecting from `OTQ_FILES`. |
| `assign_query_property('tz','EST5EDT') = 1` | Query property. Also available: `apply_times_daily`, `continuous_query`, `merge`. |

---

## 4. SQL in OTQ files: three ways (all verified)

### 4a. Native SQL query: `TYPE = SQL` (recommended for SQL users)
The SQL text sits in the OTQ. Lines continue with `\`, as in `PER_TICK_SCRIPT`.
```ini
[Query]
CPU_NUMBER = 1
NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE
one_to_many_symbol_mapping = 0
PARAMETER = SYM MSFT
PARAMETER = BUCKET 1h
SQL = SELECT vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) VWAP, SUM(SIZE) VOLUME\
FROM TRAIN_A_PRL_TRD.TRD\
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = '$SYM'\
GROUP BY time_bucket($BUCKET)
TYPE = SQL

[_meta]
start = 20180201093000000
end = 20180201100000000
TZ = EST5EDT
file_version = 1.0
```
Run it:
```
tickdb_query.exe -otq_file "../examples/example8.otq::Query" -readable_time true -separator ","
```

Verified behaviour:
- **`$PARAMETERS` are substituted** in the SQL text. `$SYM` and `$BUCKET` above worked.
- **Times written in the SQL win.** The `[_meta]` start/end times are ignored when the SQL has `start_time`/`end_time` (`example8.otq` has 2026 times in `[_meta]` but ran on 2018-02-01).
- **No times in the SQL means `[_meta]` times are used.** Query `MetaTimes` had no time condition and ran 09:30–10:00 from `[_meta]`.
- **The SQL is translated at run time.** The graph is built each time the query runs; `tickdb_query` prints it at INFO level.

### 4b. SQL converted to a graph OTQ: `omdsql -save_prefix`
```
omdsql.exe -save_prefix "../examples/otq/train_sql" < train_examples.sql
```
- **Output files:** each SQL query that converts successfully is saved as `<prefix>_1.otq`, `<prefix>_2.otq`, … as a `TYPE = GRAPH` query named `SQL_Query`. A `LIKE` symbol lookup is saved as `<prefix>_N_symbols1.otq`.
- **What it's good for:** seeing which EPs the SQL becomes, editing the graph in the Designer, and running it without the SQL translation step. The doc says that is faster.
- **Hard-coded values:** times are stored as Unix time (`start = UT1517495400.0.0`) and symbols as `SECURITY` lines. To reuse a query for another day or symbol, edit those or regenerate.
- **Example translation**, OHLC per 30 minutes:
  ```
  PASSTHROUGH(FIELDS="PRICE,SIZE")  [TRAIN_A_PRL_TRD::TRD]
   → COMPUTE(FIRST, HIGH, LOW, LAST, SUM, NUM_TICKS, BUCKET_INTERVAL=1800)
   → ADD_FIELDS(OPEN=expr1.VALUE, …)
   → TABLE(FIELDS="OPEN,HIGH,LOW,CLOSE,VOLUME,TRADES")
  ```
  `ORDER BY … LIMIT n` becomes a `LIMIT` node, and `GROUP BY col` becomes `GROUP_BY` on `COMPUTE`.

### 4c. SQL that calls an OTQ (`OTQ_FILES`)
```sql
SELECT * FROM OTQ_FILES."../examples/otq/train_sql_5_top10_trades_msft.otq::SQL_Query" LIMIT 3
```
- **Paths:** absolute paths work. Relative names resolve against `OTQ_FILE_PATH`, and `.otq` may be omitted.
- **What the outer query can override:** symbols (`WHERE symbol_name = 'DB::SYM'`), times (`start_time`/`end_time`) and parameters (`param_assign`). In the test, the outer `TYPE = SQL` query's `[_meta]` time (09:30–10:00) applied to the inner OTQ.
- **Procedure syntax:** `EXEC OTQ_FILES."file::Query" _START_TIME='2018-02-01 9:30 EST5EDT', SYM='MSFT'` uses named parameters. Positional parameters go start, end, then OTQ params in order. The two styles can't be mixed.
- **Requirement:** the called OTQ must have a single output node.

---

## 5. Using `omdsql.exe`

```
omdsql.exe [-context CLOUD2] -readable_time true -display_tz EST5EDT [-leading_time true] < queries.sql
```
- **Query terminator:** each query ends with a line `go` (or `go N` to show only N rows). `clear` discards the current query, and `quit` exits.
- **Times in the output:** without `-readable_time` they are Unix seconds. `-display_tz` sets the output time zone; the default is GMT.
- **Bucket times:** `-leading_time true` adds the timestamp column. **Use it for `time_bucket` queries**, which otherwise print no time.
- **Other options:**
  - `-exit_after_eval true`: run the first query, then exit.
  - `-merge false`: don't merge symbols into one time-ordered stream.
  - `-allow_select_of_missing_fields true`.
  - `-log_file`.
  - `-symbol_date`.
- **Repeated headers:** with several symbols, the header line repeats once per symbol before the rows. That is how per-symbol results are merged, not an error.

---

## 6. Discovery queries (metadata through `OTQ_CHAIN`)

```sql
-- databases in the context
SELECT * FROM OTQ_CHAIN."SHOW_DB_LIST" WHERE start_time='2024-01-01 00:00 GMT' AND end_time='2024-01-02 00:00 GMT' AND SYMBOL_NAME='DUMMY'
go
-- tick types of a database
SELECT * FROM OTQ_CHAIN."DB/SHOW_TICK_TYPES" WHERE start_time='2018-02-01 00:00 GMT' AND end_time='2018-02-02 00:00 GMT' AND SYMBOL_NAME='TRAIN_A_PRL_TRD::'
go
-- fields of a tick type
SELECT * FROM OTQ_CHAIN."SHOW_TICK_DESCRIPTOR;TRD" WHERE start_time='2018-02-01 00:00 GMT' AND end_time='2018-02-02 00:00 GMT' AND SYMBOL_NAME='TRAIN_A_PRL_TRD::MSFT'
go
-- symbols with data that day
SELECT COUNT(*) N, SYMBOL_NAME FROM TRAIN_A_PRL_TRD.TRD WHERE start_time='2018-02-01 00:00 GMT' AND end_time='2018-02-02 00:00 GMT' AND SYMBOL_NAME LIKE '%' GROUP BY SYMBOL_NAME
go
```
Results in the default context:
- **TRAIN databases:** `TRAIN_A_PRL_TRD`, `TRAIN_A_PRL_TRD_ALT`, `TRAIN_A_PRL_TRD_SMALL`, `TRAIN_B_PRL_TRD`. Only `TRAIN_A_PRL_TRD` was explored.
- **`TRAIN_A_PRL_TRD` on 2018-02-01:** tick types `DAY`, `IMB`, `PRL`, `TRD`. Symbols ACC, BLV, DRH, ECL, FXE, INFN, MJX, MSFT (29,216 trades), ORCL, RARE, SBCF, TJX.
- **`TRD` fields:** `PRICE`, `SIZE`, `EXCHANGE` (empty here), `BUY_SELL_FLAG` (always 0 here), `TRADE_ID`, `ACC_VOLUME`, `EXCH_TIME`, …
- **`PRL` fields:** order-level book (state keys `ORDER_ID`, `BUY_SELL_FLAG`); also `PRICE`, `SIZE`, `MMID`, `RECORD_TYPE`, `IS_BBO`, …

---

## 7. Syntax reference with tested examples

### Aggregations and GROUP BY
Available aggregations:
- Basic: `SUM`, `AVG`, `MIN`, `MAX`, `COUNT`, `FIRST`, `LAST`.
- Statistics: `VAR(P)`, `STDDEV(P)`, `MEDIAN`, `CORRELATION`, `SLOPE`, `INTERCEPT`, `SKEWNESS`, `KURTOSIS`, `STANDARDIZED_MOMENT`.
- Price and weighting: `VWAP`, `TW_AVG`, `EXP_W_AVERAGE`, `EXP_TW_AVERAGE`.
- Timing and position: `FIRST_TIME`, `LAST_TIME`, `HIGH_TIME`, `LOW_TIME`, `RANKING`, `AT_HIGH`, `AT_LOW`.
- Ordered-set: `PERCENTILE_CONT(p) WITHIN GROUP (ORDER BY col)`, `PERCENTILE_DISC(...)`.

Rules:
- **Alias every aggregate** (`AS NAME` or just `NAME`).
- **Named parameters** work for OneTick aggregations, e.g. `vwap(PRICE_FIELD_NAME=PRICE, SIZE_FIELD_NAME=SIZE)` or `EXP_W_AVERAGE(PRICE, DECAY=0.1)`.
- **`GROUP BY` takes** columns, column numbers, `CASE`, scalar functions, `time_bucket(...)` or `ticks_bucket(n)`. Use at most one bucket function.
  - `time_bucket(30m)`, `time_bucket(1h, BUCKET_START)`, or `time_bucket(INTERVAL '5' MINUTE)`. Units: `ms s m h d w`.
  - The default bucket timestamp is the **bucket end**.

```sql
-- OHLC + volume per 30 min (verified: 13 rows, open 94.50, close 94.28)
SELECT first(PRICE) OPEN, MAX(PRICE) HIGH, MIN(PRICE) LOW, last(PRICE) CLOSE, SUM(SIZE) VOLUME, COUNT(*) TRADES
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time='2018-02-01 09:30 EST5EDT' AND end_time='2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME='MSFT'
GROUP BY time_bucket(30m)

-- per-symbol stats + percentile (verified: MSFT std 0.667, max 13,952; ORCL; TJX)
SELECT SYMBOL_NAME, PERCENTILE_CONT(0.5) WITHIN GROUP (ORDER BY SIZE) MEDIAN_SIZE, STDDEV(PRICE) PX_STD, MAX(SIZE) MAX_SIZE
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time='2018-02-01 09:30 EST5EDT' AND end_time='2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME IN ('MSFT','ORCL','TJX')
GROUP BY SYMBOL_NAME

-- CASE in GROUP BY + HAVING (verified: MSFT 63 block trades >= 1000 sh, 124,332 shares)
SELECT CASE WHEN SIZE >= 1000 THEN 'BLOCK' ELSE 'NORMAL' END KIND, COUNT(*) TRADES, SUM(SIZE) VOLUME
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time='2018-02-01 09:30 EST5EDT' AND end_time='2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME='MSFT'
GROUP BY CASE WHEN SIZE >= 1000 THEN 'BLOCK' ELSE 'NORMAL' END
HAVING COUNT(*) > 10
```
`PERCENTILE_CONT(0.5)` of the integer `SIZE` came back as 99.85 for MSFT. That looks like an interpolated or approximate value, not the exact median; use `MEDIAN(SIZE)` if you need the exact one.

### Window functions
```
agg OVER ([PARTITION BY ...] ORDER BY TIMESTAMP [ROWS n PRECEDING | RANGE INTERVAL 'n' MINUTE PRECEDING | RANGE BETWEEN n PRECEDING AND CURRENT ROW])
```
- **Functions:** any aggregate, plus `FIRST_VALUE`, `LAST_VALUE`, `RANK`, `DENSE_RANK`, `ROW_NUMBER`, `LAG(expr[,n])` and `LEAD(expr[,n])`.
- **`ORDER BY` is mandatory.** `RANGE` frames are time-based and need `ORDER BY TIMESTAMP`; a plain number means seconds.
- **No frame clause** with `RANK`, `ROW_NUMBER`, `LAG` or `LEAD`.
- **Differences from standard SQL:** `CURRENT ROW` excludes later rows with the same timestamp (peers). In `RANGE` frames, the row that closes the window isn't included.
```sql
-- verified on ORCL 10:00-10:01: first row PREV_PX = nan, RN = 1, 2, 3 ...
SELECT TIMESTAMP, PRICE, LAG(PRICE) OVER (ORDER BY TIMESTAMP) PREV_PX, LEAD(PRICE) OVER (ORDER BY TIMESTAMP) NEXT_PX,
       ROW_NUMBER() OVER (ORDER BY TIMESTAMP) RN
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time='2018-02-01 10:00 EST5EDT' AND end_time='2018-02-01 10:01 EST5EDT' AND SYMBOL_NAME='ORCL'

-- 5-minute moving average (verified)
SELECT TIMESTAMP, PRICE, AVG(PRICE) OVER (ORDER BY TIMESTAMP RANGE INTERVAL '5' MINUTE PRECEDING) MA_5M
FROM TRAIN_A_PRL_TRD.TRD TRD
WHERE start_time='2018-02-01 10:00 EST5EDT' AND end_time='2018-02-01 10:30 EST5EDT' AND SYMBOL_NAME='MSFT'
LIMIT 10
```

### ORDER BY / LIMIT / OFFSET
```sql
-- ten largest MSFT trades (verified: 13,952 @ 95.42 at 09:38:09)
SELECT TIMESTAMP, PRICE, SIZE FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time='2018-02-01 09:30 EST5EDT' AND end_time='2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME='MSFT'
ORDER BY SIZE DESC LIMIT 10
-- LIMIT 5 OFFSET 7 -> rows 8..12
```

### Joins (time-aware)
- **Syntax:** `FROM a, b WHERE ...` or `a [LEFT|INNER] JOIN b ON ... | USING (col, ...)`.
- **Time matching:**
  - `SAMETIME(t1.timestamp, t2.timestamp) = TRUE`: the two ticks were in effect at the same time.
  - `SAMETIME_AS_EXISTING(trd.timestamp, qte.timestamp, 0) = TRUE`: the quote in effect when the trade happened (an as-of join). A shift in ms can go in the last argument.
- **Qualify every field** when there is more than one table.
- **Output timestamp** comes from the left table.
- **Symbol matching:** `USING (SYMBOL_NAME)` or `t1.symbol_name = t2.symbol_name` matches symbols across tables.
- **No NULLs:** OneTick has no NULL. In a LEFT join, unmatched doubles read as NaN, while ints read 0 and strings read ''. A `WHERE` condition on the right table turns the LEFT join into an INNER one.
```sql
-- trades with the prevailing quote (docs example, DEMO_L1)
SELECT * FROM DEMO_L1.TRD t LEFT JOIN DEMO_L1.QTE q ON sametime_as_existing(t.timestamp, q.timestamp, 0) = TRUE
WHERE t.symbol_name='A' AND q.symbol_name='A' AND start_time='2003-12-01 9:30 EST5EDT' AND end_time='2003-12-01 10:30 EST5EDT'
```

### Subqueries, UNION ALL, scalar functions, comments
- **Subqueries:** only in `FROM (...) alias` and `SYMBOL_NAME IN (SELECT ...)`. The time and symbol conditions can be in any level.
- **`UNION ALL`:** output schemas don't have to match.
- **Scalar functions:** all OneTick built-in functions, plus `TIMESTAMPADD`, `TIMESTAMPDIFF` and `{fn DATEDIFF(...)}`. They take positional arguments only.
- **Comments:** `-- comment` to end of line.
- **Time shift:** `time_shift('PRICE', -300000)` gives the price 5 minutes back.

### Modifications
`INSERT INTO DB.TT (SYMBOL_NAME,TIMESTAMP,...) VALUES (...)`, `UPDATE DB.TT SET ... WHERE ...`, `DELETE DB.TT WHERE ...`:
- **Archives:** the change is stored as a correction file and reapplied whenever the archive is reloaded.
- **INSERT** needs existing ticks for that time series.

---

## 8. Gotchas found in testing

1. **`time_bucket` queries show no bucket time in `omdsql`** unless you add `-leading_time true`. `tickdb_query` always prints `TIMESTAMP`, which is the bucket end.
2. **`tickdb_query -readable_time` prints machine local time** (UTC+4 on this PC), not the query time zone. For example, 10:30 EST prints as 19:30.
3. **Times without a time zone are local machine time.** Always add `EST5EDT`, `GMT`, etc.
4. **Multi-symbol output repeats the header line** once per symbol, and rows come per symbol then merged. Add `ORDER BY TIMESTAMP` for strict time order across symbols.
5. **`DATA_QUALITY_CHANGE … MISSING` lines** appear when symbols are scanned with `LIKE`. They are notices, not errors.
6. **Hourly buckets start at the query start.** With 09:30–16:00 and `time_bucket(1h)`, the last bucket is 15:30–16:00, half an hour.
7. **`-save_prefix` OTQs hard-code** times (Unix time) and symbols. A `TYPE = SQL` OTQ with `$PARAMETERS` is easier to reuse.

---

## 9. Files

All under `../examples/`:

| File | What |
|---|---|
| `train_examples.sql` | 8 example SQL queries on `TRAIN_A_PRL_TRD`, for `omdsql` |
| `train_examples_output.txt` | Their output |
| `otq\train_sql_1_ohlc_30m_msft.otq` … `train_sql_8_hourly_vwap_msft_orcl.otq` | The same 8 queries converted to graph OTQs (`-save_prefix`), query name `SQL_Query` |
| `example8.otq` | Native `TYPE = SQL` OTQ (hourly VWAP of MSFT and ORCL) |
| `sql_feature_tests.otq` | `TYPE = SQL` tests: `ParamSymbol`, `MetaTimes`, `LagLead`, `Percentile`, `TicksBucketHaving`, `UnionAll`, `CallOtq` |
| `OneTick_SQL_Guide.md` | This guide |

Quick commands:
```
omdsql.exe -readable_time true -display_tz EST5EDT -leading_time true < train_examples.sql
omdsql.exe -save_prefix "../examples/otq/train_sql" < train_examples.sql
tickdb_query.exe -otq_file "../examples/sql_feature_tests.otq::ParamSymbol" -readable_time true -separator ","
tickdb_query.exe -otq_file "../examples/sql_feature_tests.otq::ParamSymbol" -otq_params "SYM=ORCL,BUCKET=30m"
```
