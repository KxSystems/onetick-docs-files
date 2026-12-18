# SQL vs graph: GROUP BY on fields and top-N trades

Four more OneTick SQL statements next to the graph queries they compile to. The SQL versions are `TYPE = SQL` sections of one OTQ file. The graph versions were saved from the same SQL with `omdsql -save_prefix` (query name `SQL_Query`). Both versions return the same rows.

All four use the training database `TRAIN_A_PRL_TRD`, symbol MSFT, 2018-02-01 09:30–16:00 EST5EDT.

Common files:
- SQL versions: [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (sections `TradesByExchange`, `BuySellVolume`, `Top10Trades`, `PrlMsgsBySide`)
- Graph versions: one file per query, listed below.

Bars, VWAP and moving averages are in [40_sql_vs_graph_bars_and_vwap.md](40_sql_vs_graph_bars_and_vwap.md). The last two columns of each `tickdb_query` output row are the symbol and the output node name.

---

## 1. Trades and volume by exchange

**What it does:** Counts MSFT trades and sums their volume per `EXCHANGE`, with the average trade size.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `GROUP BY <field>`, `COUNT(*)`, `AVG`; graph: [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) (`GROUP_BY`) with [NUM_TICKS](../../../../kb/ep/ep_docs/NUM_TICKS.md), [SUM](../../../../kb/ep/ep_docs/SUM.md), [AVERAGE](../../../../kb/ep/ep_docs/AVERAGE.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [TABLE](../../../../kb/ep/ep_docs/TABLE.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`TradesByExchange`), [otq/SQL_TRAIN_3_TRADES_BY_EXCHANGE.otq](otq/SQL_TRAIN_3_TRADES_BY_EXCHANGE.otq) (`SQL_Query`)

### Query
```sql
SELECT EXCHANGE, COUNT(*) TRADES, SUM(SIZE) VOLUME, AVG(SIZE) AVG_SIZE
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = 'MSFT'
GROUP BY EXCHANGE
```
Graph version:
```
PASSTHROUGH(FIELDS="EXCHANGE,SIZE")         tick type TRAIN_A_PRL_TRD::TRD, symbol MSFT
  -> COMPUTE(NUM_TICKS; SUM of SIZE; AVERAGE of SIZE;  GROUP_BY=EXCHANGE)
  -> ADD_FIELDS(TRADES=expr1.VALUE, VOLUME=expr3.VALUE, AVG_SIZE=expr5.VALUE)
  -> TABLE(FIELDS="EXCHANGE,TRADES,VOLUME,AVG_SIZE")
```

### How it works
1. The SQL translator keeps only the fields the query needs (`PASSTHROUGH`).
2. `GROUP BY EXCHANGE` becomes `GROUP_BY=EXCHANGE` on `COMPUTE`. There is no time bucket, so the whole range is one bucket and each group gives one row stamped with the query end time.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::TradesByExchange" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_3_TRADES_BY_EXCHANGE.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Group by two fields: `GROUP BY EXCHANGE, BUY_SELL_FLAG` (see section 4).
- Add `HAVING COUNT(*) > 100` to drop small groups.
- Add `time_bucket(1h)` to the `GROUP BY` to get the split per hour.

### Gotchas
- In this training data `EXCHANGE` is empty for every trade, so there is a single group. On real consolidated data you get one row per exchange code.

---

## 2. Buy vs sell volume

**What it does:** Counts MSFT trades and volume per `BUY_SELL_FLAG`.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `GROUP BY <field>`; graph: [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) (`GROUP_BY`) with [NUM_TICKS](../../../../kb/ep/ep_docs/NUM_TICKS.md) and [SUM](../../../../kb/ep/ep_docs/SUM.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`BuySellVolume`), [otq/SQL_TRAIN_4_BUY_SELL_VOLUME.otq](otq/SQL_TRAIN_4_BUY_SELL_VOLUME.otq) (`SQL_Query`)

### Query
```sql
SELECT BUY_SELL_FLAG, COUNT(*) TRADES, SUM(SIZE) VOLUME
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = 'MSFT'
GROUP BY BUY_SELL_FLAG
```
Graph version:
```
PASSTHROUGH(FIELDS="BUY_SELL_FLAG,SIZE")    tick type TRAIN_A_PRL_TRD::TRD, symbol MSFT
  -> COMPUTE(NUM_TICKS; SUM of SIZE;  GROUP_BY=BUY_SELL_FLAG)
  -> ADD_FIELDS(TRADES=expr1.VALUE, VOLUME=expr3.VALUE)
  -> TABLE(FIELDS="BUY_SELL_FLAG,TRADES,VOLUME")
```

### How it works
1. Same pattern as section 1, grouped by `BUY_SELL_FLAG` instead of `EXCHANGE`.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::BuySellVolume" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_4_BUY_SELL_VOLUME.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Use a `CASE` expression in `GROUP BY` to build your own classes, e.g. block vs normal trades (see [44_sql_in_otq_features.md](44_sql_in_otq_features.md)).
- Add `time_bucket(30m)` to see the buy/sell split through the day.

### Gotchas
- `BUY_SELL_FLAG` is always 0 in this training `TRD` data, so there is a single group.

---

## 3. Ten largest trades

**What it does:** Lists the 10 largest MSFT trades of the session, largest first.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `TRD`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `ORDER BY ... DESC LIMIT n`; graph: [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [ORDER_BY](../../../../kb/ep/ep_docs/ORDER_BY.md), [LIMIT](../../../../kb/ep/ep_docs/LIMIT.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`Top10Trades`), [otq/SQL_TRAIN_5_TOP10_TRADES.otq](otq/SQL_TRAIN_5_TOP10_TRADES.otq) (`SQL_Query`)

### Query
```sql
SELECT TIMESTAMP, PRICE, SIZE, EXCHANGE, BUY_SELL_FLAG
FROM TRAIN_A_PRL_TRD.TRD
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = 'MSFT'
ORDER BY SIZE DESC LIMIT 10
```
Graph version:
```
PASSTHROUGH(FIELDS="PRICE,SIZE,EXCHANGE,BUY_SELL_FLAG")   tick type TRAIN_A_PRL_TRD::TRD, symbol MSFT
  -> ORDER_BY(ORDER_BY="SIZE DESC")
  -> LIMIT(TICK_LIMIT=10, APPLY_ACROSS_SYMBOLS=TRUE)
```

### How it works
1. `ORDER BY SIZE DESC` becomes the `ORDER_BY` EP, which sorts the ticks of the range.
2. `LIMIT 10` becomes `LIMIT` with `APPLY_ACROSS_SYMBOLS=TRUE`, so the 10 rows are counted over all symbols together.
3. Each row keeps the trade's own timestamp, so the output is in size order, not time order.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::Top10Trades" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_5_TOP10_TRADES.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Page through results with `LIMIT 5 OFFSET 7` (rows 8 to 12).
- Top trades across several symbols: `SYMBOL_NAME IN ('MSFT','ORCL')` and add `SYMBOL_NAME` to the select list.
- Sort on several fields: `ORDER BY SIZE DESC, PRICE ASC`.

---

## 4. Order book messages by side and record type

**What it does:** Counts MSFT order book messages (`PRL` tick type) and their average size per side and record type.
**Data:** `TRAIN_A_PRL_TRD::MSFT`, tick type `PRL`, 2018-02-01 09:30–16:00 EST5EDT.
**Key EPs / SQL features:** `GROUP BY` on two fields; graph: [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md) (`GROUP_BY="BUY_SELL_FLAG,RECORD_TYPE"`) with [NUM_TICKS](../../../../kb/ep/ep_docs/NUM_TICKS.md) and [AVERAGE](../../../../kb/ep/ep_docs/AVERAGE.md)
**File:** [otq/SQL_TRAIN_EXAMPLES.otq](otq/SQL_TRAIN_EXAMPLES.otq) (`PrlMsgsBySide`), [otq/SQL_TRAIN_7_PRL_MSGS_BY_SIDE.otq](otq/SQL_TRAIN_7_PRL_MSGS_BY_SIDE.otq) (`SQL_Query`)

### Query
```sql
SELECT BUY_SELL_FLAG, RECORD_TYPE, COUNT(*) MSGS, AVG(SIZE) AVG_SIZE
FROM TRAIN_A_PRL_TRD.PRL
WHERE start_time = '2018-02-01 09:30 EST5EDT' AND end_time = '2018-02-01 16:00 EST5EDT' AND SYMBOL_NAME = 'MSFT'
GROUP BY BUY_SELL_FLAG, RECORD_TYPE
```
Graph version:
```
PASSTHROUGH(FIELDS="BUY_SELL_FLAG,RECORD_TYPE,SIZE")   tick type TRAIN_A_PRL_TRD::PRL, symbol MSFT
  -> COMPUTE(NUM_TICKS; AVERAGE of SIZE;  GROUP_BY="BUY_SELL_FLAG,RECORD_TYPE")
  -> ADD_FIELDS(MSGS=expr1.VALUE, AVG_SIZE=expr3.VALUE)
  -> TABLE(FIELDS="BUY_SELL_FLAG,RECORD_TYPE,MSGS,AVG_SIZE")
```

### How it works
1. The table is now `TRAIN_A_PRL_TRD.PRL`, the order-level book messages of the same database.
2. Two `GROUP BY` fields become a comma-separated `GROUP_BY` list on `COMPUTE`.

### Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_EXAMPLES.otq::PrlMsgsBySide" -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/SQL_TRAIN_7_PRL_MSGS_BY_SIDE.otq::SQL_Query" -timezone EST5EDT -readable_time true -separator ,
```

### Sample output
_Run the query in your environment to produce sample output._

### Adapt it
- Add `time_bucket(5m)` to the `GROUP BY` to see message rates through the day.
- Group by `MMID` (also a `PRL` field) to count messages per market participant.
- For the actual book state (levels, sizes), use a graph with a book EP rather than SQL.
