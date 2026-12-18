# SQL basics: select, aggregate and join trades with quotes

Three short OneTick SQL queries on NVDA, stored as `TYPE = SQL` sections in one OTQ file: a plain select, an aggregation over an interval, and an as-of join of each trade with the prevailing NBBO.

Common file: [otq/SQL_NVDA_EXAMPLES.otq](otq/SQL_NVDA_EXAMPLES.otq) (sections `TradesFirst10`, `TradeStats`, `TradeWithNbbo`)

---

## 1. First trades of the session

**What it does:** Returns the first 10 NVDA trades after the open.
**Data:** `US_COMP::NVDA`, tick type `TRD`, 2026-10-20 09:30–09:31 EST5EDT.
**Key EPs / SQL features:** `SELECT ... FROM DB.TICK_TYPE`, `symbol_name` / `start_time` / `end_time` conditions, `LIMIT`
**File:** [otq/SQL_NVDA_EXAMPLES.otq](otq/SQL_NVDA_EXAMPLES.otq) (`TradesFirst10`)

### Query
```sql
SELECT TIMESTAMP, PRICE, SIZE, EXCHANGE
FROM US_COMP.TRD
WHERE symbol_name = 'NVDA'
  AND start_time = '2026-10-20 09:30:00 EST5EDT'
  AND end_time = '2026-10-20 09:31:00 EST5EDT'
LIMIT 10
```

### How it works
1. The table is `DB.TICK_TYPE`: database `US_COMP`, tick type `TRD`.
2. `symbol_name`, `start_time` and `end_time` are not columns. They tell OneTick which symbol and which time range to read. Always give a time zone in the time strings.
3. `TIMESTAMP` is the implicit tick time column. `LIMIT 10` stops after 10 rows.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_NVDA_EXAMPLES.otq::TradesFirst10" -timezone EST5EDT -readable_time true -separator ,
```
In the SQL shell, paste the statement and end it with a line `go`:
```
omdsql -context <CONTEXT> -readable_time true -display_tz EST5EDT
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Another symbol or day: change `symbol_name` and the two time strings.
- Several symbols: `symbol_name IN ('NVDA','AMD')`.
- Only large trades: add `AND SIZE >= 1000`.

---

## 2. Trade statistics over an interval

**What it does:** Counts NVDA trades in the first 30 minutes and returns the average, low and high price and the total volume.
**Data:** `US_COMP::NVDA`, tick type `TRD`, 2026-10-20 09:30–10:00 EST5EDT.
**Key EPs / SQL features:** `COUNT(*)`, `AVG`, `MIN`, `MAX`, `SUM` without `GROUP BY` (one row for the whole interval); compiles to [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md)
**File:** [otq/SQL_NVDA_EXAMPLES.otq](otq/SQL_NVDA_EXAMPLES.otq) (`TradeStats`)

### Query
```sql
SELECT COUNT(*) AS N_TRADES, AVG(PRICE) AS AVG_PRICE, MIN(PRICE) AS LOW, MAX(PRICE) AS HIGH, SUM(SIZE) AS VOLUME
FROM US_COMP.TRD
WHERE symbol_name = 'NVDA'
  AND start_time = '2026-10-20 09:30:00 EST5EDT'
  AND end_time = '2026-10-20 10:00:00 EST5EDT'
```

### How it works
1. Without `GROUP BY`, all trades of the interval go into one bucket, so the query returns one row.
2. Every aggregate needs an alias (`AS N_TRADES`, ...).

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_NVDA_EXAMPLES.otq::TradeStats" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- One row per 5 minutes: add `GROUP BY time_bucket(5m)`.
- Add a VWAP: `vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) AS VWAP`.
- Other OneTick aggregations also work, e.g. `STDDEV(PRICE)`, `FIRST(PRICE)`, `LAST(PRICE)`.

---

## 3. Each trade with the prevailing NBBO (as-of join)

**What it does:** Joins each NVDA trade to the national best bid and offer that was in effect when the trade happened.
**Data:** `US_COMP::NVDA`, tick types `TRD` and `NBBO`, 2026-10-20 09:30:00–09:30:05 EST5EDT.
**Key EPs / SQL features:** two tables in `FROM`, `SAMETIME_AS_EXISTING(t.timestamp, q.timestamp, 0) = TRUE`, table aliases
**File:** [otq/SQL_NVDA_EXAMPLES.otq](otq/SQL_NVDA_EXAMPLES.otq) (`TradeWithNbbo`)

### Query
```sql
SELECT t.TIMESTAMP, t.PRICE, t.SIZE, q.BID_PRICE, q.ASK_PRICE
FROM US_COMP.TRD t, US_COMP.NBBO q
WHERE t.symbol_name = 'NVDA' AND q.symbol_name = 'NVDA'
  AND SAMETIME_AS_EXISTING(t.timestamp, q.timestamp, 0) = TRUE
  AND start_time = '2026-10-20 09:30:00 EST5EDT'
  AND end_time = '2026-10-20 09:30:05 EST5EDT'
LIMIT 10
```

### How it works
1. Each table gets its own alias (`t`, `q`) and its own `symbol_name` condition.
2. `SAMETIME_AS_EXISTING(t.timestamp, q.timestamp, 0) = TRUE` is OneTick's as-of join: for each trade, take the quote that was in effect at the trade time. The last argument is a time shift in milliseconds.
3. One `start_time`/`end_time` pair covers both tables. Output rows carry the timestamp of the left table (the trades).
4. Qualify every field with its alias when there is more than one table.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_NVDA_EXAMPLES.otq::TradeWithNbbo" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Keep trades that have no quote yet: `FROM US_COMP.TRD t LEFT JOIN US_COMP.NBBO q ON SAMETIME_AS_EXISTING(t.timestamp, q.timestamp, 0) = TRUE`.
- Shift the matching time with a non-zero last argument (milliseconds). Check the direction of the shift on a few rows of your own data.
- Add the mid price or spread as expressions in the select list, e.g. `(q.BID_PRICE + q.ASK_PRICE) / 2 AS MID`.

### Gotchas
- Join output columns are prefixed with the table alias (`T.PRICE`, `Q.BID_PRICE`).
- OneTick has no NULL. In a `LEFT JOIN`, unmatched numbers come back as NaN (doubles) or 0 (integers) and strings as empty. A `WHERE` condition on the right table turns the `LEFT JOIN` into an inner join.
- Keep the time range short when you try this out: the join reads every trade and quote in the range.

---

## Gotchas (all three)
- `tickdb_query -s`/`-e` override the `start_time`/`end_time` written in the SQL.
- A `TYPE = SQL` OTQ still needs `start` and `end` in its `[_meta]` section, even when the SQL has its own times. Without them `tickdb_query` fails with "Invalid time specification".
