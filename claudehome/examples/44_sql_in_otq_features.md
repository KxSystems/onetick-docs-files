# SQL inside an OTQ: parameters, default times, window functions, CASE and calling other OTQs

Five `TYPE = SQL` queries in one OTQ file, each showing one feature of OneTick SQL when it is stored in an `.otq`. All run on the training database `TRAIN_A_PRL_TRD`, 2018-02-01.

Common file: [otq/SQL_FEATURES.otq](otq/SQL_FEATURES.otq) (sections `ParamVwap`, `MetaTimes`, `LagLead`, `CaseHaving`, `CallOtq`). Its `[_meta]` section has start 09:30 and end 10:00, time zone EST5EDT.

The last two columns of each `tickdb_query` output row are the symbol and the query name.

How a `TYPE = SQL` section looks in the file (long SQL lines continue with a trailing `\`):
```ini
[ParamVwap]
COMMENT = ...
PARAMETER = SYM MSFT
PARAMETER = BUCKET 1h
SQL = SELECT vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) VWAP, SUM(SIZE) VOLUME\
FROM TRAIN_A_PRL_TRD.TRD\
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = '$SYM'\
GROUP BY time_bucket($BUCKET)
TYPE = SQL
```

---

## 1. OTQ parameters inside the SQL

**What it does:** Hourly VWAP and volume for one symbol, with the symbol and the bucket size passed in as OTQ parameters.
**Data:** `TRAIN_A_PRL_TRD::$SYM` (default MSFT), tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `PARAMETER = NAME default` lines, `$NAME` in the SQL text, `time_bucket($BUCKET)`, `vwap()`
**File:** [otq/SQL_FEATURES.otq](otq/SQL_FEATURES.otq) (`ParamVwap`)

### Query
```sql
SELECT vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) VWAP, SUM(SIZE) VOLUME
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = '$SYM'
GROUP BY time_bucket($BUCKET)
```

### How it works
1. The section declares `PARAMETER = SYM MSFT` and `PARAMETER = BUCKET 1h` (name, then default value).
2. Before the SQL is translated, `$SYM` and `$BUCKET` are replaced by their values. Put quotes around `$SYM` in the SQL, because the value is inserted as plain text.
3. Pass other values with `-otq_params` on the command line, or from a dashboard or another query.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_FEATURES.otq::ParamVwap" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_FEATURES.otq::ParamVwap" -otq_params "SYM=ORCL,BUCKET=30m" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Parameterize the dates too, e.g. `start_time = '$DAY 09:30 EST5EDT'` with `PARAMETER = DAY 2018-02-01` (same text substitution; not shown in the file).
- Add `SYMBOL_NAME` to the select list and use `SYMBOL_NAME IN ($SYMS)` with a quoted list as the value to run several symbols.

---

## 2. No times in the SQL: the query times are used

**What it does:** Counts MSFT trades and returns the first and last price, without any `start_time`/`end_time` in the SQL.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, time range from `[_meta]` (09:30–10:00 EST5EDT) or from `-s`/`-e`.
**Key EPs / SQL features:** SQL without time conditions, `first()`, `last()`, `COUNT(*)`
**File:** [otq/SQL_FEATURES.otq](otq/SQL_FEATURES.otq) (`MetaTimes`)

### Query
```sql
SELECT COUNT(*) TRADES, first(PRICE) FIRST_PX, last(PRICE) LAST_PX
FROM TRAIN_A_PRL_TRD.TRD
WHERE SYMBOL_NAME = 'MSFT'
```

### How it works
1. When the SQL has no time condition, the query start and end times are used: the `[_meta]` `start`/`end`, or `-s`/`-e` if given.
2. This keeps the SQL reusable: the caller chooses the range.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_FEATURES.otq::MetaTimes" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_FEATURES.otq::MetaTimes" -s 20180201100000 -e 20180201103000 -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Use this style for SQL that a dashboard or scheduler runs over different ranges.
- Drop the symbol condition too and pass symbols from the caller when you call it through `OTQ_FILES` (see section 5).

---

## 3. Window functions: LAG, LEAD, ROW_NUMBER

**What it does:** For each ORCL trade in one minute, shows the previous and next trade price and a row number.
**Data:** `TRAIN_A_PRL_TRD::ORCL`, tick type `TRD`, 2018-02-01 10:00–10:01 EST5EDT.
**Key EPs / SQL features:** `LAG(PRICE) OVER (ORDER BY TIMESTAMP)`, `LEAD(...)`, `ROW_NUMBER()`
**File:** [otq/SQL_FEATURES.otq](otq/SQL_FEATURES.otq) (`LagLead`)

### Query
```sql
SELECT TIMESTAMP, PRICE, LAG(PRICE) OVER (ORDER BY TIMESTAMP) PREV_PX, LEAD(PRICE) OVER (ORDER BY TIMESTAMP) NEXT_PX,
       ROW_NUMBER() OVER (ORDER BY TIMESTAMP) RN
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 10:00 EST5EDT' AND end_time = '2018-02-01 10:01 EST5EDT' AND SYMBOL_NAME = 'ORCL'
```

### How it works
1. Window functions need `ORDER BY` inside `OVER (...)`; here it is the tick time.
2. `LAG`/`LEAD` read the previous/next row. Where there is none, the value is `nan` (OneTick has no NULL).
3. `LAG`, `LEAD`, `ROW_NUMBER` and `RANK` take no frame clause.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_FEATURES.otq::LagLead" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Price change per trade: `PRICE - LAG(PRICE) OVER (ORDER BY TIMESTAMP) CHG`.
- Several symbols: add `PARTITION BY SYMBOL_NAME` inside `OVER (...)` and select `SYMBOL_NAME`, so rows of different symbols are not mixed.
- Two rows back: `LAG(PRICE, 2) OVER (ORDER BY TIMESTAMP)`.

### Gotchas
- Inside a `TYPE = SQL` section, do not use `-- comments` in the SQL text. The `\` continuations join the lines, so the comment swallows the rest of the query. Put notes in `COMMENT` instead.

---

## 4. CASE in GROUP BY, with HAVING

**What it does:** Splits MSFT trades into block trades (`SIZE >= 1000`) and normal trades and returns count and volume per class, keeping only classes with more than 10 trades.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `CASE WHEN ... END` in the select list and `GROUP BY`, `HAVING`
**File:** [otq/SQL_FEATURES.otq](otq/SQL_FEATURES.otq) (`CaseHaving`)

### Query
```sql
SELECT CASE WHEN SIZE >= 1000 THEN 'BLOCK' ELSE 'NORMAL' END KIND, COUNT(*) TRADES, SUM(SIZE) VOLUME
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = 'MSFT'
GROUP BY CASE WHEN SIZE >= 1000 THEN 'BLOCK' ELSE 'NORMAL' END
HAVING COUNT(*) > 10
```

### How it works
1. The `CASE` expression is repeated in `GROUP BY`; the groups are its values.
2. `HAVING` filters the groups after aggregation.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_FEATURES.otq::CaseHaving" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- More classes: add `WHEN SIZE >= 500 THEN 'MEDIUM'` before the `ELSE`.
- Add `time_bucket(1h)` to the `GROUP BY` for the block-trade share per hour.

---

## 5. Selecting from another OTQ (`OTQ_FILES`)

**What it does:** Uses the saved graph query from [41_sql_vs_graph_group_by_and_top_n.md](41_sql_vs_graph_group_by_and_top_n.md) (ten largest MSFT trades) as a SQL view and keeps the first 3 rows.
**Data:** whatever the called OTQ reads (`TRAIN_A_PRL_TRD::MSFT`, `TRD`); the time range comes from this query (`[_meta]` 09:30–10:00 EST5EDT).
**Key EPs / SQL features:** `FROM OTQ_FILES."file.otq::QueryName"`, `LIMIT`
**File:** [otq/SQL_FEATURES.otq](otq/SQL_FEATURES.otq) (`CallOtq`), calls [otq/SQL_TRAIN_5_TOP10_TRADES.otq](otq/SQL_TRAIN_5_TOP10_TRADES.otq)

### Query
```sql
SELECT * FROM OTQ_FILES."SQL_TRAIN_5_TOP10_TRADES.otq::SQL_Query" LIMIT 3
```

### How it works
1. An OTQ query is used like a view under the schema `OTQ_FILES`. Write the name as `"file.otq::QueryName"` in double quotes.
2. The outer query sets the time range: the inner query runs with this file's 09:30–10:00, not its own saved 09:30–16:00.
3. The outer query can also set symbols (`WHERE symbol_name = 'DB::SYM'`) and OTQ parameters (`param_assign('NAME','value') = 1`).
4. The called OTQ must have a single output node.

### Run it
Run it from the `otq` folder so the relative file name is found:
```
cd otq
tickdb_query -context <CONTEXT> -otq_file "SQL_FEATURES.otq::CallOtq" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Call it as a stored procedure instead: `EXEC OTQ_FILES."file.otq::Query" _START_TIME='2018-02-01 9:30 EST5EDT', SYM='MSFT'` (named parameters; positional ones go start, end, then OTQ parameters in order).
- Keep complex logic in a graph OTQ and expose it to SQL and ODBC clients through `OTQ_FILES`.

### Gotchas
- A relative OTQ name is looked up in the current directory and in the `OTQ_FILE_PATH` folders of the OneTick configuration. Run from another folder and you get `ERR_02566548AAAAA: ... File was not found`. Add the `otq` folder to `OTQ_FILE_PATH` or use an absolute path.

---

## Gotchas (all sections)
- A `TYPE = SQL` section needs `start` and `end` in `[_meta]`, even when the SQL has its own times. Without them `tickdb_query` fails with "Invalid time specification".
- `-s`/`-e` on the command line override the `start_time`/`end_time` written in the SQL.
- Give every time string a time zone. Without one it is read as local machine time.
