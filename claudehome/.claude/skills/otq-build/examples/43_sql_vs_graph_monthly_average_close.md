# SQL vs graph: monthly average close of an index

The same result written two ways: a OneTick SQL query and a one-node graph query. Both compute, for each calendar month, the average, minimum and maximum daily close of the Nasdaq Composite index and the number of trading days.

---

## 1. SQL version

**What it does:** Groups ten years of daily bars by year and month and returns the average, low and high close and the day count per month.
**Data:** `NASDAQ_IDX::COMP`, tick type `DAY` (daily bars with a `CLOSE` field), 2016-11-01 00:00 to 2026-11-05 23:59:59 America/New_York.
**Key EPs / SQL features:** `GROUP BY YEAR(TIMESTAMP, tz), MONTH(TIMESTAMP, tz)`, `AVG`, `MIN`, `MAX`, `COUNT(*)`; compiles to [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md) + [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) with `GROUP_BY`
**File:** [otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE.otq](otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE.otq) (`Query`)

### Query
```sql
SELECT YEAR(TIMESTAMP, 'America/New_York') AS YR, MONTH(TIMESTAMP, 'America/New_York') AS MON,
       AVG(CLOSE) AS AVG_CLOSE, MIN(CLOSE) AS MIN_CLOSE, MAX(CLOSE) AS MAX_CLOSE, COUNT(*) AS N_DAYS
FROM NASDAQ_IDX.DAY
WHERE symbol_name = 'COMP'
AND start_time = '2016-11-01 00:00:00 America/New_York'
AND end_time = '2026-11-05 23:59:59 America/New_York'
GROUP BY YEAR(TIMESTAMP, 'America/New_York'), MONTH(TIMESTAMP, 'America/New_York')
```

### How it works
1. `FROM NASDAQ_IDX.DAY` reads the daily bars of the index database; `symbol_name = 'COMP'` picks the Composite.
2. `YEAR(TIMESTAMP, tz)` and `MONTH(TIMESTAMP, tz)` are OneTick scalar functions. The time zone argument makes the month boundary follow New York time.
3. Grouping by year and month gives true calendar months, whatever the query start date is. The month is returned in the `YR` and `MON` columns.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE.otq::Query" -timezone America/New_York -readable_time true -separator ,
```

---

## 2. Graph version

**What it does:** Same numbers from a single `COMPUTE` node with one-month buckets.
**Data:** `NASDAQ_IDX::COMP`, tick type `DAY`, same range (stored in `[_meta]`, time zone America/New_York).
**Key EPs / SQL features:** [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) with [AVERAGE](../../../../kb/ep/ep_docs/AVERAGE.md), [LOW](../../../../kb/ep/ep_docs/LOW.md), [HIGH](../../../../kb/ep/ep_docs/HIGH.md), [NUM_TICKS](../../../../kb/ep/ep_docs/NUM_TICKS.md); `BUCKET_INTERVAL=1`, `BUCKET_INTERVAL_UNITS=MONTHS`, `BUCKET_TIME=BUCKET_START`, `APPEND_OUTPUT_FIELD_NAME=false`
**File:** [otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE_GRAPH.otq](otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE_GRAPH.otq) (`Graph_1`)

### Query
```
COMPUTE(AVERAGE(CLOSE) AVG_CLOSE, LOW(CLOSE) MIN_CLOSE, HIGH(CLOSE) MAX_CLOSE, NUM_TICKS() N_DAYS;
        BUCKET_INTERVAL=1, BUCKET_INTERVAL_UNITS=MONTHS, BUCKET_TIME=BUCKET_START,
        APPEND_OUTPUT_FIELD_NAME=false)
  tick type DAY, symbol NASDAQ_IDX::COMP
```

### How it works
1. The root node reads `DAY` ticks of `NASDAQ_IDX::COMP` directly; there is no separate source node.
2. `BUCKET_INTERVAL_UNITS=MONTHS` makes one bucket per month. Buckets start at the query start time plus whole months, in the query time zone.
3. `BUCKET_TIME=BUCKET_START` stamps each output row with the start of its month, so the month is read from `TIMESTAMP` instead of extra columns.
4. `APPEND_OUTPUT_FIELD_NAME=false` names the outputs `AVG_CLOSE`, `MIN_CLOSE`, ... instead of `AVG_CLOSE.VALUE`, so no `ADD_FIELDS` rename step is needed.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE_GRAPH.otq::Graph_1" -timezone America/New_York -readable_time true -separator ,
```
Another range (start on the 1st of a month):
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_NASDAQ_COMP_MONTHLY_AVG_CLOSE_GRAPH.otq::Graph_1" -s 20250101000000 -e 20260101000000 -timezone America/New_York -readable_time true -separator ,
```

---

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Another index or stock: change `symbol_name` (SQL) or the `SECURITY` line (graph), and the database if needed.
- Yearly averages: SQL `GROUP BY YEAR(TIMESTAMP, 'America/New_York')`; graph `BUCKET_INTERVAL=12` with `MONTHS`, starting the query on 1 January.
- Month open and close: add `FIRST(CLOSE)` and `LAST(CLOSE)` (graph: `FIRST` and `LAST` in the same `COMPUTE`).

## Gotchas
- SQL `time_bucket` has no month unit (only `ms s m h d w`). Group by `YEAR(...)` and `MONTH(...)` instead, as above.
- In the graph, month buckets are counted from the query start. Start the query on the first day of a month, at midnight in the query time zone, or the buckets will not match calendar months.
- The two versions label months differently: `YR`/`MON` columns in SQL, the bucket start in `TIMESTAMP` in the graph.
