# SQL vs graph: time bars, VWAP and a moving average

Four OneTick SQL statements next to the graph queries they compile to. Each SQL statement is stored as a `TYPE = SQL` section in one OTQ file. The graph versions were made from the same SQL with `omdsql -save_prefix`, which saves the translated graph as a normal `TYPE = GRAPH` query named `SQL_Query`. Both versions return the same rows.

All four use the training database `TRAIN_A_PRL_TRD`, 2018-02-01.

Common files:
- SQL versions: [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (sections `Ohlc30m`, `VwapAllSymbols`, `MovingAvg5m`, `HourlyVwap`)
- Graph versions: one file per query, listed below.

Columns at the end of each `tickdb_query` output row are the symbol and the name of the output node. They are not part of the result.

---

## 1. OHLC bars every 30 minutes

**What it does:** Builds 30-minute open/high/low/close bars with volume and trade count for MSFT over the regular session.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `GROUP BY time_bucket(30m)`, `first()`, `last()`; graph: [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) with [FIRST](../../../../kb/ep/ep_docs/FIRST.md), [HIGH](../../../../kb/ep/ep_docs/HIGH.md), [LOW](../../../../kb/ep/ep_docs/LOW.md), [LAST](../../../../kb/ep/ep_docs/LAST.md), [SUM](../../../../kb/ep/ep_docs/SUM.md), [NUM_TICKS](../../../../kb/ep/ep_docs/NUM_TICKS.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [TABLE](../../../../kb/ep/ep_docs/TABLE.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`Ohlc30m`), [otq/SQL_TRAIN_1_OHLC_30M.otq](otq/SQL_TRAIN_1_OHLC_30M.otq) (`SQL_Query`)

### Query
```sql
SELECT first(PRICE) OPEN, MAX(PRICE) HIGH, MIN(PRICE) LOW, last(PRICE) CLOSE, SUM(SIZE) VOLUME, COUNT(*) TRADES
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = 'MSFT'
GROUP BY time_bucket(30m)
```
Graph version:
```
PASSTHROUGH(FIELDS="PRICE,SIZE")            tick type TRAIN_A_PRL_TRD::TRD, symbol MSFT
  -> COMPUTE(FIRST, HIGH, LOW, LAST of PRICE; SUM of SIZE; NUM_TICKS;  BUCKET_INTERVAL=1800)
  -> ADD_FIELDS(OPEN=expr1.VALUE, HIGH=expr2.VALUE, ... )
  -> TABLE(FIELDS="OPEN,HIGH,LOW,CLOSE,VOLUME,TRADES")
```

### How it works
1. The table name is `DB.TICK_TYPE`. The time range and the symbol are conditions in the `WHERE` clause (`start_time`, `end_time`, `SYMBOL_NAME`), not columns.
2. `time_bucket(30m)` becomes `BUCKET_INTERVAL=1800` (seconds) on `COMPUTE`. `MAX`/`MIN` become `HIGH`/`LOW`, `COUNT(*)` becomes `NUM_TICKS`.
3. `COMPUTE` names its outputs `expr1.VALUE`, `expr2.VALUE`, ...; `ADD_FIELDS` renames them to the SQL aliases and `TABLE` keeps only those columns.
4. Each output row is stamped with the bucket end.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::Ohlc30m" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_1_OHLC_30M.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```
The SQL text can also be run in the SQL shell (end each statement with a line `go`):
```
omdsql -context <CONTEXT> -readable_time true -display_tz EST5EDT -leading_time true < queries.sql
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Change the bar size: `time_bucket(5m)`, `time_bucket(1h)`. Units are `ms s m h d w`.
- Stamp bars with their start: `time_bucket(30m, BUCKET_START)`.
- More symbols: `SYMBOL_NAME IN ('MSFT','ORCL')` and add `SYMBOL_NAME` to the select list and `GROUP BY`.

---

## 2. Daily VWAP for every symbol

**What it does:** Computes the day's VWAP, volume and trade count for every symbol in the database.
**Data:** `TRAIN_A_PRL_TRD`, all symbols, tick type `TRD`, 2018-02-01 00:00–2018-02-02 00:00 GMT.
**Key EPs / SQL features:** `SYMBOL_NAME LIKE '%'`, OneTick aggregation `vwap()` with named parameters, `GROUP BY SYMBOL_NAME`; graph: [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [MERGE](../../../../kb/ep/ep_docs/MERGE.md), [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) with [VWAP](../../../../kb/ep/ep_docs/VWAP.md), [SUM](../../../../kb/ep/ep_docs/SUM.md), [NUM_TICKS](../../../../kb/ep/ep_docs/NUM_TICKS.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [TABLE](../../../../kb/ep/ep_docs/TABLE.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`VwapAllSymbols`), [otq/SQL_TRAIN_2_VWAP_ALL_SYMBOLS.otq](otq/SQL_TRAIN_2_VWAP_ALL_SYMBOLS.otq) (`SQL_Query`)

### Query
```sql
SELECT SYMBOL_NAME, vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) VWAP, SUM(SIZE) VOLUME, COUNT(*) TRADES
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 00:00 GMT' AND end_time = '2018-02-02 00:00 GMT' AND SYMBOL_NAME LIKE '%'
GROUP BY SYMBOL_NAME
```
Graph version:
```
PASSTHROUGH(FIELDS="PRICE,SIZE")            tick type TRAIN_A_PRL_TRD::TRD, symbols ACC ... TJX (12 SECURITY lines)
  -> MERGE(IDENTIFY_INPUT_TS=IF_NO_CONFLICT)
  -> COMPUTE(VWAP; SUM of SIZE; NUM_TICKS)  one bucket = whole range
  -> ADD_FIELDS(SYMBOL_NAME=_SYMBOL_NAME)
  -> ADD_FIELDS(VWAP=expr1.VALUE, VOLUME=expr2.VALUE, TRADES=expr3.VALUE)
  -> TABLE(FIELDS="SYMBOL_NAME,VWAP,VOLUME,TRADES")
```

### How it works
1. `SYMBOL_NAME LIKE '%'` selects every symbol of the database that the table names. Symbol names are written without the `DB::` prefix.
2. `vwap(...)` is a OneTick aggregation; its parameters are passed by name, exactly as on the EP.
3. Each symbol is processed separately, so `GROUP BY SYMBOL_NAME` needs no extra grouping in the graph; `SYMBOL_NAME` is filled from the `_SYMBOL_NAME` pseudo-field.
4. When the SQL was saved as a graph, the `LIKE` lookup was resolved once and saved as fixed `SECURITY` lines (12 symbols).

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::VwapAllSymbols" -timezone GMT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_2_VWAP_ALL_SYMBOLS.otq::SQL_Query" -timezone GMT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Narrow the universe: `SYMBOL_NAME LIKE 'M%'` or `SYMBOL_NAME IN (...)`.
- For the graph version, edit the `SECURITY` lines; the saved list does not pick up new symbols.
- Add `MIN(PRICE) LOW, MAX(PRICE) HIGH` for a daily range.

### Gotchas
- `LIKE` scans every symbol in the database for the range, and prints one `DATA_QUALITY_CHANGE ... MISSING` notice per symbol. These are notices, not errors.
- With several symbols the header line is printed once per symbol before the rows.

---

## 3. Price with its 5-minute moving average

**What it does:** Shows each MSFT trade price next to the average price of the trades in the 5 minutes before it, for the first 10 trades after 10:00.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, 2018-02-01 10:00–10:30 EST5EDT.
**Key EPs / SQL features:** window function `AVG(...) OVER (ORDER BY TIMESTAMP RANGE INTERVAL '5' MINUTE PRECEDING)`, `LIMIT`; graph: [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) with [AVERAGE](../../../../kb/ep/ep_docs/AVERAGE.md) (`IS_RUNNING_AGGR=TRUE`), [LIMIT](../../../../kb/ep/ep_docs/LIMIT.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`MovingAvg5m`), [otq/SQL_TRAIN_6_MOVING_AVG_5M.otq](otq/SQL_TRAIN_6_MOVING_AVG_5M.otq) (`SQL_Query`)

### Query
```sql
SELECT TIMESTAMP, PRICE, AVG(PRICE) OVER (ORDER BY TIMESTAMP RANGE INTERVAL '5' MINUTE PRECEDING) MA_5M
FROM TRAIN_A_PRL_TRD.TRD TRD
WHERE start_time = '2018-02-01 10:00 EST5EDT' AND end_time = '2018-02-01 10:30 EST5EDT' AND SYMBOL_NAME = 'MSFT'
LIMIT 10
```
Graph version:
```
PASSTHROUGH(FIELDS=PRICE)                   tick type TRAIN_A_PRL_TRD::TRD, symbol MSFT
  -> COMPUTE(AVERAGE of PRICE; IS_RUNNING_AGGR=TRUE, SHOW_ALL_FIELDS=TRUE, BUCKET_INTERVAL=300)
  -> ADD_FIELDS(MA_5M=expr1.VALUE)
  -> LIMIT(TICK_LIMIT=10, APPLY_ACROSS_SYMBOLS=TRUE)
  -> TABLE(FIELDS="PRICE,MA_5M")
```

### How it works
1. A time-based `RANGE` window becomes a running (sliding) aggregation: `IS_RUNNING_AGGR=TRUE` with a 300-second window.
2. `SHOW_ALL_FIELDS=TRUE` keeps the trade's own fields, so each output row is one trade plus its moving average.
3. `LIMIT 10` becomes the `LIMIT` EP.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::MovingAvg5m" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_6_MOVING_AVG_5M.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Change the window: `RANGE INTERVAL '1' MINUTE PRECEDING`, or count-based `ROWS 20 PRECEDING`.
- Other window aggregates work the same way (`SUM`, `MIN`, `MAX`, `STDDEV`).
- Remove `LIMIT 10` to get every trade in the range.

### Gotchas
- The window starts at the query start: there is no look-back before 10:00, so the first trades average over less than 5 minutes.
- `RANGE` frames need `ORDER BY TIMESTAMP`.

---

## 4. Hourly VWAP for two symbols

**What it does:** Computes VWAP and volume per hour for MSFT and ORCL over the regular session.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, `TRAIN_A_PRL_TRD::ORCL`, tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `SYMBOL_NAME IN (...)`, `GROUP BY SYMBOL_NAME, time_bucket(1h)`; graph: [MERGE](../../../../kb/ep/ep_docs/MERGE.md), [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) with [VWAP](../../../../kb/ep/ep_docs/VWAP.md) and [SUM](../../../../kb/ep/ep_docs/SUM.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [TABLE](../../../../kb/ep/ep_docs/TABLE.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`HourlyVwap`), [otq/SQL_TRAIN_8_HOURLY_VWAP.otq](otq/SQL_TRAIN_8_HOURLY_VWAP.otq) (`SQL_Query`)

### Query
```sql
SELECT SYMBOL_NAME, vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) VWAP, SUM(SIZE) VOLUME
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME IN ('MSFT', 'ORCL')
GROUP BY SYMBOL_NAME, time_bucket(1h)
```
Graph version:
```
PASSTHROUGH(FIELDS="PRICE,SIZE")            tick type TRAIN_A_PRL_TRD::TRD, symbols MSFT, ORCL
  -> MERGE(IDENTIFY_INPUT_TS=IF_NO_CONFLICT)
  -> COMPUTE(VWAP; SUM of SIZE;  BUCKET_INTERVAL=3600)
  -> ADD_FIELDS(SYMBOL_NAME=_SYMBOL_NAME)
  -> ADD_FIELDS(VWAP=expr1.VALUE, VOLUME=expr2.VALUE)
  -> TABLE(FIELDS="SYMBOL_NAME,VWAP,VOLUME")
```

### How it works
1. `IN ('MSFT','ORCL')` becomes two `SECURITY` lines in the graph.
2. `time_bucket(1h)` becomes `BUCKET_INTERVAL=3600`. Buckets start at the query start time, so they run 09:30–10:30, 10:30–11:30, ... and the last one is 15:30–16:00.
3. Each row is stamped with the bucket end.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::HourlyVwap" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_8_HOURLY_VWAP.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Align buckets to clock hours by starting the query on the hour (e.g. 09:00) or use a 30-minute bucket.
- Add `ORDER BY TIMESTAMP` for strict time order across the two symbols.
- A parameterized version of this query (symbol and bucket as OTQ parameters) is in [44_sql_in_otq_features.md](44_sql_in_otq_features.md).

### Gotchas
- Rows come per symbol and are then merged, so the output is not in strict time order across symbols. Add `ORDER BY TIMESTAMP` if that matters.

---

## Gotchas (all four)
- Always give a time zone in `start_time`/`end_time`. Without one, the time is read as the local machine time.
- `tickdb_query -readable_time true` prints times in the machine's local time zone unless you pass `-timezone`.
- The saved graph OTQs have the times (as Unix time in `[_meta]`) and the symbols (`SECURITY` lines) fixed. The `TYPE = SQL` version is easier to change.
- `-s`/`-e` on the `tickdb_query` command line override the stored times for both versions, including the `start_time`/`end_time` written in the SQL.
