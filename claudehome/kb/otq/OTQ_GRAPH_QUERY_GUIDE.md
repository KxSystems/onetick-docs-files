# Building OTQ Graph Queries: A Practical Guide

OneTick queries are commonly authored and saved as **`.otq` files** — plain-text files, in an INI-style format, that describe a *graph* of Event Processors (EPs) wired together to read, filter, join, aggregate, and write tick data. This guide explains the `.otq` file format itself, how to run a query file against a OneTick server, and walks through the most common query patterns you're likely to need, each illustrated with a real, working example.

It is aimed at engineers who need to hand-author or modify `.otq` files directly (rather than only using the graphical Query Designer), and who will run them via the `tickdb_query.exe` command-line tool.

---

## 1. OTQ File Format Reference

### 1.1 Overall shape

An `.otq` file is plain text, organized into `[Section]` blocks, each holding `key = value` lines. Every file needs at least one query section (commonly named `[Graph_1]`, but any name works — it becomes the query's name inside the file) and a mandatory `[_meta]` section describing the query's default time range and timezone.

```ini
[Graph_1]
COMMENT = Free-text description of what this query does
CPU_NUMBER = 1
DB_HINT_FOR_PROCESSING_HOST =
NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE
one_to_many_symbol_mapping = 0
ROOT = WHERE_CLAUSE(WHERE="(BID_PRICE>0) AND (ASK_PRICE>0)")
ROOT_EP_PARAMETERS_FLAG = -2
ROOT_TICK_TYPE = QTE
ROOT_X = 1151
ROOT_Y = 454
SECURITY = US_COMP::AAPL 0
SHOW_TEMPLATE =
TYPE = GRAPH

[_meta]
app_version = QueryDesigner Build timestamp: 20260420120000
ApplyTimesDaily = 0
end = 20260514000000000
execute_based_on_query_structure = 1
file_version = 1.0
RunningQuery = 0
start = 20260513000000000
SYMBOL_DATE =
TZ = America/New_York
USER_NAME = your.username
```

### 1.2 Key fields, node by node

- **`ROOT = EP_NAME` / `ROOT = EP_NAME(PARAM="value",PARAM2=val2,...)`** — the first-declared node of the graph. For a single-node query, this is also the query's output. For multi-node graphs, additional nodes are declared as `NODE_n = EP_NAME(...)`, where `n` is an arbitrary integer tag (not necessarily sequential).

- **Wiring nodes together — `*_SOURCE`.** Each downstream node declares its upstream input(s) with `NODE_n_SOURCE =  <upstream_node_name>` (note: two spaces after `=` is the conventional form). Multiple upstreams for a multi-input EP are space-separated on one line:
  ```ini
  ROOT_SOURCE =  NODE_6 NODE_8
  ```

- **Selecting a named output branch — `NODE_NAME..PIN_NAME`.** Some EPs (the `Type: Filter` family — `WHERE_CLAUSE`, `CORRECT_TICK_FILTER`, etc.) produce two branches: `..IF` (ticks that matched) and `..ELSE` (ticks that didn't). Reference a specific branch by appending it to the node name in a `*_SOURCE` line:
  ```ini
  NODE_2 = WHERE_CLAUSE(WHERE="(BID_PRICE>0) AND (ASK_PRICE>0)")
  ROOT = LAST_TICK(NUM_TICKS=10)
  ROOT_SOURCE =  NODE_2..IF
  ```
  Single-output EPs (`PASSTHROUGH`, `MERGE`, aggregations, etc.) need no `..PIN` suffix.

- **Naming a node's output — `NODE_n_NAME`.** Required whenever a downstream EP (typically a `JOIN`-family EP) needs to refer to its inputs by name rather than by position:
  ```ini
  NODE_1 = PASSTHROUGH
  NODE_1_NAME = TRD
  NODE_2 = PASSTHROUGH
  NODE_2_NAME = QTE
  ROOT = JOIN(JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP", JOIN_TYPE=INNER)
  ROOT_SOURCE =  NODE_1 NODE_2
  ```

- **`NODE_n_TICK_TYPE` / `ROOT_TICK_TYPE`** — format `[DB_NAME::]TICK_TYPE`. Multiple tick types on one node are concatenated with `+` (e.g. `TRD+QTE`).

- **`NODE_n_X` / `NODE_n_Y`** — GUI canvas coordinates only; cosmetic, safe to omit or set arbitrarily when hand-authoring.

- **`NODE_n_COMMENT` / `NODE_n_SHOW_COMMENT`** — free-text documentation per node; no functional effect.

- **`TYPE = GRAPH`** (the default, node/wire based) vs. **`TYPE = SQL`** (see 1.5) vs. **`TYPE = CHAIN`** (see 1.6).

### 1.3 Symbols: `SECURITY` vs. `ROOT_BIND_SECURITY`

This is the single most important distinction to get right when a query needs to read from more than one symbol.

- **`SECURITY = <DB>::<SYMBOL> <date_or_0>`** — an **unbound** symbol. Repeatable, one line per symbol. The *entire query graph is cloned once per symbol* and each copy runs independently, in parallel. Use this for "run the same query separately against each of N symbols" (e.g. a per-symbol moving-average crossover scan).

  ```ini
  SECURITY = US_COMP::AAPL 0
  SECURITY = US_COMP::MSFT 0
  SECURITY = US_COMP::NVDA 0
  ```

- **`ROOT_BIND_SECURITY = <DB>::<SYMBOL> <date_or_0>`** — a **bound** symbol, attached directly to one node (typically `MERGE`, `PRESORT`, or `OB_SNAPSHOT`). Repeatable, one line per symbol. Unlike an unbound `SECURITY`, all bound symbols feed **one shared instance** of that node — this is how you combine multiple symbols into a single merged stream or a single consolidated order book, instead of running N independent copies of the query.

  ```ini
  ROOT = MERGE
  ROOT_BIND_SECURITY = DEMO_L1::A 0
  ROOT_BIND_SECURITY = DEMO_L1::AA 0
  ROOT_TICK_TYPE = QTE
  ```

  **Rule of thumb:** if you want *one combined output* across several symbols (merge, consolidated book), bind them to the node with `ROOT_BIND_SECURITY`. If you want the *same query to run independently, once per symbol* (a per-symbol scan), list them as plain `SECURITY` lines instead.

  The trailing token after the symbol name is a symbol-date/offset field — almost universally `0` (meaning "use the query's own `SYMBOL_DATE`").

- **Special/wildcard forms:**
  - `SECURITY = DEMO_L1:: 0` — database name with no symbol. Valid for EPs whose `Input: None` and which derive the database purely from the database part of the security (e.g. `FIND_DB_SYMBOLS`, `SHOW_DB_LIST`).
  - `SECURITY = LOCAL:: 0` — the virtual `LOCAL` pseudo-database, used for server-level/administrative EPs like `SHOW_DB_LIST` that don't touch any real database.

### 1.4 `[_meta]` section

| Field | Meaning |
|---|---|
| `start` / `end` | Query time range, `YYYYMMDDHHMMSSmmm` (year, month, day, hour, minute, second, millisecond), interpreted in the query's `TZ`. This is the standard, GUI-round-tripped encoding — use it for new files. |
| `TZ` | Timezone — either an IANA name (`America/New_York`) or a POSIX-style name (`EST5EDT`, `GMT`). Both are valid. |
| `SYMBOL_DATE` | Overrides the symbol date when non-empty (`YYYYMMDD`). Leave blank to use the query's own start date. |
| `file_version` | Always `1.0`. |
| `USER_NAME` | Free text; informational only. |
| `ApplyTimesDaily`, `execute_based_on_query_structure`, `RunningQuery`, `CPU_NUMBER`, `DB_HINT_FOR_PROCESSING_HOST`, `NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT`, `one_to_many_symbol_mapping` | Boilerplate — safe to copy verbatim from an existing file into a new one with the same defaults shown in the example above. |

### 1.5 An alternative to graph wiring: `TYPE = SQL`

Instead of `ROOT`/`NODE_n` graph nodes, a section can use OneTick's SQL front-end:

```ini
[Query]
...
SQL = SELECT\
    TRD.TIMESTAMP,\
    TRD.PRICE AS TRADE_PRICE,\
    QTE.BID_PRICE,\
    QTE.ASK_PRICE\
FROM\
    DEMO_L1..TRD AS TRD,\
    DEMO_L1..QTE AS QTE\
WHERE\
    TRD.SYMBOL_NAME = 'A'\
    AND QTE.SYMBOL_NAME = 'AA'\
    AND start_time = '2003-12-01 9:30 EST5EDT'\
    AND end_time = '2003-12-01 16:00 EST5EDT'\
    AND SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 0) = TRUE
TYPE = SQL
```

Line continuations use a trailing backslash `\`. This is a legitimate, first-class alternative to a graph — reach for it when a query is more naturally expressed as a join/filter over named tables than as an EP pipeline.

### 1.6 A third form for simple pipelines: `TYPE = CHAIN`

For a purely linear pipeline (no branching, no named inputs), a `TYPE = CHAIN` section expresses the whole thing as one comma-separated `QUERY =` value instead of `ROOT`/`NODE_n` wiring:

```ini
[CorpActionsAdjustedPrice]
SECURITY = <DB>::<SYMBOL> 0
TICK_TYPE = TRD
TYPE = CHAIN
QUERY = CORP_ACTIONS(ADJUST_RULE=PRICE,FIELDS="PRICE",APPLY_SPLIT=true,APPLY_CASH_DIVIDEND=true)
QUERY_ALIAS = CorpActionsAdjustedPrice
QUERY_ENTRY_FLAG = 1
```

Each comma-separated stage in `QUERY` feeds the next positionally. Note the bare `TICK_TYPE =` key here (not `ROOT_TICK_TYPE`) — `CHAIN` and `SQL` sections use the un-prefixed key names since there's no `ROOT` node to prefix.

---

## 2. Running a Query

Queries are executed against a OneTick server using the `tickdb_query.exe` command-line tool.

### 2.1 Basic invocation

```bash
tickdb_query.exe -context DEFAULT -otq_file "path\to\your_query.otq" -readable_time true -separator ","
```

| Flag | Purpose |
|---|---|
| `-context <CTX>` | The OneTick context to run against (e.g. `DEFAULT`, `PROD`, `UAT`). Determines which server/database locator the query resolves against. |
| `-otq_file <path>` | Path to the `.otq` file to execute. |
| `-readable_time true` | Renders timestamps as human-readable strings instead of raw epoch values. |
| `-separator ","` | Output field separator for the CSV-style result. |
| `-s <time>` | Optional — overrides the query's `[_meta] start` time (e.g. `2025-01-03 19:55:00`, or `Now()`). |
| `-e <time>` | Optional — overrides the query's `[_meta] end` time (e.g. `2025-01-03 20:00:00`, or `Now()+6000`). |
| `-otq_params name1=value1,name2=value2` | Optional — supplies values for any `$NAME`-style query parameters declared with `PARAMETER = NAME value` inside the file (see §3.7). |

Output is written to stdout as delimited text, one row per tick, with a header row of field names. A non-zero exit code with no output generally indicates an error (bad symbol, missing database, malformed `.otq` syntax, etc.) — check stderr for the message.

### 2.2 Example

```bash
tickdb_query.exe -context DEFAULT -otq_file "DEMO_L1_MERGE_BIND_A_AA_QTE.otq" -readable_time true -separator ","
```

produces CSV output such as:

```
TIMESTAMP,ASK_PRICE,BID_PRICE,ASK_SIZE,BID_SIZE,MODE,MMID,EXCHANGE,TICKER,SYMBOL_NAME,TICK_TYPE
20031201093000.000,33.030000,32.930000,900,2300,10,    ,N,AA,DEMO_L1::AA,QTE
20031201093001.000,113.120000,0.010000,100,100,12,BRUT,T,A,DEMO_L1::A,QTE
...
```

---

## 3. Common Query Patterns

### 3.1 Single-symbol read

The simplest possible query: read one symbol's ticks and return the last N of them.

```ini
[Graph_1]
ROOT = LAST_TICK(NUM_TICKS=20)
ROOT_TICK_TYPE = QTE
SECURITY = US_COMP::AAPL 0
TYPE = GRAPH
```

Use this pattern as a starting point for schema/data spot-checks, or feed a filter/aggregation node in front of `LAST_TICK` for "the last N ticks matching some condition."

### 3.2 Multi-symbol merge — bound vs. unbound

To combine ticks from several symbols into a single timestamp-ordered stream, use `MERGE` with symbols **bound** to it via `ROOT_BIND_SECURITY`:

```ini
[Graph_1]
ROOT = MERGE
ROOT_BIND_SECURITY = DEMO_L1::A 0
ROOT_BIND_SECURITY = DEMO_L1::AA 0
ROOT_TICK_TYPE = QTE
TYPE = GRAPH
```

`MERGE` appends `SYMBOL_NAME` (and, if `IDENTIFY_INPUT_TS` is left at its default `TRUE`) `TICK_TYPE` fields to each output tick, so you can tell which symbol each merged row came from. Running this against DEMO_L1's `A` and `AA` symbols for tick type `QTE` produces one interleaved, timestamp-sorted stream of both symbols' quotes.

If instead you want the query to run **independently, once per symbol** (no merging — e.g. per-symbol analytics), list the symbols as plain `SECURITY` lines instead of binding them:

```ini
SECURITY = US_COMP::AAPL 0
SECURITY = US_COMP::MSFT 0
```

Each symbol then gets its own independent copy of the graph (and its own independent `PER_TICK_SCRIPT` state, if any).

**Multistage variant** — when the symbol list itself needs to be *computed* rather than hard-coded (e.g. "every symbol in `DEMO_L1` matching `%B`"), use a two-stage query: a `FIND_DB_SYMBOLS` stage to produce the list, then `eval(THIS::StageName)` to feed it into the `MERGE`'s bind list:

```ini
[FDB]
ROOT = FIND_DB_SYMBOLS(PATTERN="%B")
ROOT_TICK_TYPE = TRD
SECURITY = DEMO_L1:: 0

[BOUND]
ROOT = MERGE
ROOT_BIND_SECURITY = eval(THIS::FDB) 0
ROOT_TICK_TYPE = QTE
```

Every stage but the last must emit a `SYMBOL_NAME` field (or a single field, whatever its name, treated as one) — `FIND_DB_SYMBOLS`'s output is exactly that.

### 3.3 Filtering — `WHERE_CLAUSE`

`WHERE_CLAUSE` is a `Type: Filter` EP: it splits its input into two named branches, `..IF` (ticks that matched the condition) and `..ELSE` (ticks that didn't). You must always pick one explicitly when wiring a downstream node.

**Keep only the matches, then take the last few:**
```ini
NODE_2 = WHERE_CLAUSE(WHERE="(BID_PRICE>0) AND (ASK_PRICE>0) AND ((BID_PRICE>=ASK_PRICE) OR (ASK_PRICE>1.05*BID_PRICE))")
NODE_2_TICK_TYPE = QTE
ROOT = LAST_TICK(NUM_TICKS=20)
ROOT_SOURCE =  NODE_2..IF
SECURITY = US_COMP::AAPL 0
```
This finds "strange" quotes (crossed or unusually wide) and returns the most recent 20.

**Keep only the non-matches (an "everything except" archive):**
```ini
NODE_1 = WHERE_CLAUSE(WHERE="SIZE>1000")
NODE_1_SOURCE =  NODE_3
NODE_3 = PASSTHROUGH
NODE_3_TICK_TYPE = TRD
ROOT = WRITE_TO_ONETICK_DB(DATABASE=MYDB,DATE=20031201)
ROOT_SOURCE =  NODE_1..ELSE
SECURITY = DEMO_L1::AA 0
```
This writes only the trades that did **not** exceed size 1000 into a separate database — a "small trades only" archive.

### 3.4 Trade/quote joins

There are several ways to attach quote information to trades, depending on exactly what "matching" should mean.

**Exact-timestamp join** (only trades with a same-nanosecond quote survive):
```ini
NODE_1 = PASSTHROUGH
NODE_1_NAME = TRD
NODE_1_TICK_TYPE = TRD
NODE_2 = PASSTHROUGH
NODE_2_NAME = QTE
NODE_2_TICK_TYPE = QTE
ROOT = JOIN(JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP",JOIN_TYPE=INNER,LEFT_SOURCE=TRD)
ROOT_SOURCE =  NODE_1 NODE_2
SECURITY = DEMO_L1::AA 0
```
`JOIN` requires both inputs to have node names (`TRD`/`QTE` here). Plain `TIMESTAMP` equality (like `SAMETIME_AS_EXISTING`) is a documented, optimized "time restriction" — `JOIN` indexes on it instead of holding both full streams in memory. Switch `JOIN_TYPE` to `LEFT_OUTER` to keep every trade and see empty quote fields where no exact match exists (useful for measuring match coverage).

**Prevailing ("as-of") quote join** — attach each trade to the most recent quote at or before it, the far more common real-world need:
```ini
NODE_1 = PASSTHROUGH
NODE_1_NAME = TRD
NODE_1_TICK_TYPE = TRD
NODE_2 = PASSTHROUGH
NODE_2_NAME = QTE
NODE_2_TICK_TYPE = QTE
ROOT = TRD_QUOTE_JOIN(QUOTE_DELAY=0,GO_BACK_TO_FIRST_QUOTE=3600)
ROOT_SOURCE =  NODE_1 NODE_2
```
`TRD_QUOTE_JOIN` is purpose-built for this: `GO_BACK_TO_FIRST_QUOTE` (seconds) controls how far back to search for a quote preceding the very first trade in the window.

**Prefer-exact-else-prevailing** — a hybrid pattern for cases where you want an exact-nanosecond match when one exists, but a graceful fallback to the prevailing quote otherwise:
```ini
NODE_3 = JOIN(JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP",JOIN_TYPE=INNER,LEFT_SOURCE=TRD)
NODE_3_SOURCE =  NODE_1 NODE_2
NODE_4 = ADD_FIELD(FIELD=MATCH_TYPE,VALUE="\"EXACT\"")
NODE_4_NAME = EXACT
NODE_4_SOURCE =  NODE_3

NODE_5 = TRD_QUOTE_JOIN(GO_BACK_TO_FIRST_QUOTE=3600)
NODE_5_SOURCE =  NODE_1 NODE_2
NODE_6 = ADD_FIELD(FIELD=MATCH_TYPE,VALUE="\"PREVAILING\"")
NODE_6_NAME = PREVAILING
NODE_6_SOURCE =  NODE_5

ROOT = COALESCE(PRIORITY_ORDER="EXACT,PREVAILING")
ROOT_SOURCE =  NODE_4 NODE_6
```
`COALESCE` picks, per output timestamp, the row from the highest-priority branch that has one — here, the exact-match branch wins whenever it produced a row for that trade, otherwise the prevailing-quote branch fills in. A `MATCH_TYPE` field on the output records which branch supplied each row.

### 3.5 Aggregation and time buckets (VWAP, TWAP, moving averages)

**Simple time-bucketed VWAP / time-weighted average:**
```ini
NODE_1 = PASSTHROUGH
NODE_1_TICK_TYPE = TRD
NODE_2 = COMPUTE(COMPUTE="VWAP,TW_AVERAGE",BUCKET_INTERVAL=60,BUCKET_INTERVAL_UNITS=SECONDS)
NODE_2_SOURCE =  NODE_1
NODE_3 = RENAME_FIELDS(RENAME_FIELDS="VWAP.VALUE=VWAP,TW_AVERAGE.VALUE=TW_AVERAGE")
NODE_3_SOURCE =  NODE_2
ROOT = PASSTHROUGH
ROOT_SOURCE =  NODE_3
SECURITY = DEMO_L1::AAPL 0
```
`COMPUTE`'s sub-aggregations (`VWAP`, `TW_AVERAGE`, etc.) each emit their result under a `.VALUE` attribute by default — `RENAME_FIELDS` flattens that into a plain column name.

**Volume-based (flexible) buckets** — close a bucket once cumulative traded size crosses a threshold, rather than on a fixed time interval — combine a small `PER_TICK_SCRIPT` "crossing detector" with `BUCKET_INTERVAL_UNITS=FLEXIBLE`:
```ini
NODE_10 = PER_TICK_SCRIPT(SCRIPT="static long LOCAL::CUM_SUM = 0;\
long LOCAL::PREV_SUM = 0;\
long BEND = 0;\
LOCAL::PREV_SUM = LOCAL::CUM_SUM;\
LOCAL::CUM_SUM += SIZE;\
if (LOCAL::CUM_SUM / 4000 > LOCAL::PREV_SUM / 4000)\
{\
    BEND = 1;\
    LOCAL::CUM_SUM=0;\
}")
NODE_11 = COMPUTE(COMPUTE="VWAP,TW_AVERAGE",BUCKET_INTERVAL_UNITS=FLEXIBLE,BUCKET_END_CRITERIA="BEND=1",BOUNDARY_TICK_BUCKET=PREVIOUS)
NODE_11_SOURCE =  NODE_10
```
`BOUNDARY_TICK_BUCKET=PREVIOUS` ensures the tick that triggers the crossing is included in the bucket it closes, rather than starting the next one.

**True trailing-N-day simple moving average** (not an EMA approximation) — chain a daily reducer into sliding-window `AVERAGE` nodes:
```ini
NODE_2 = AVERAGE(BUCKET_INTERVAL=1,BUCKET_INTERVAL_UNITS=DAYS,INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=DAILY_AVG_SIZE)
NODE_2_SOURCE =  NODE_1

NODE_3 = AVERAGE(BUCKET_INTERVAL=15,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=true,ALL_FIELDS_FOR_SLIDING=true,INPUT_FIELD_NAME=DAILY_AVG_SIZE,OUTPUT_FIELD_NAME=MA_15)
NODE_3_SOURCE =  NODE_2

NODE_4 = AVERAGE(BUCKET_INTERVAL=200,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=true,ALL_FIELDS_FOR_SLIDING=true,INPUT_FIELD_NAME=DAILY_AVG_SIZE,OUTPUT_FIELD_NAME=MA_200)
NODE_4_SOURCE =  NODE_3
```
`BUCKET_INTERVAL_UNITS=TICKS` combined with `IS_RUNNING_AGGR=true` makes each bucket a genuine sliding window over the last N *upstream ticks* (here, N daily bars) — a real trailing SMA with no hand-rolled script. `ALL_FIELDS_FOR_SLIDING=true` keeps upstream fields (like `DAILY_AVG_SIZE`) on the output tick so a further node can chain off it. A small `PER_TICK_SCRIPT` can then compare `MA_15` and `MA_200` against their own previous state to flag a golden/death cross:
```ini
ROOT = PER_TICK_SCRIPT(SCRIPT="static long LOCAL::PREV_STATE = 0;\
long CUR_STATE = 0;\
long CROSS_SIGNAL = 0;\
if (MA_15 > MA_200) { CUR_STATE = 1; }\
else if (MA_15 < MA_200) { CUR_STATE = -1; }\
if (LOCAL::PREV_STATE <= 0 && CUR_STATE == 1) { CROSS_SIGNAL = 1; }\
else if (LOCAL::PREV_STATE >= 0 && CUR_STATE == -1) { CROSS_SIGNAL = -1; }\
LOCAL::PREV_STATE = CUR_STATE;")
ROOT_SOURCE =  NODE_4
```
Note the language enforces C89-style declarations: **every variable declaration must precede any executable statement** in a `PER_TICK_SCRIPT` block.

### 3.6 Consolidated order book across symbols

Binding two (or more) symbols directly to an `OB_SNAPSHOT` node merges their book levels into a single consolidated book, rather than producing two separate snapshots:
```ini
PARAMETER = BUCKET_INTERVAL 3600
PARAMETER = LEVEL 2
PARAMETER = DB TRAIN_A_PRL_TRD
PARAMETER = SN1 ACC
PARAMETER = SN2 BLV
ROOT = OB_SNAPSHOT(BUCKET_INTERVAL="$BUCKET_INTERVAL",MAX_LEVELS="$LEVEL",SHOW_ONLY_CHANGES=false)
ROOT_BIND_SECURITY = $DB::$SN1 0
ROOT_BIND_SECURITY = $DB::$SN2 0
ROOT_TICK_TYPE = PRL
```
This example also shows the `PARAMETER = NAME value` / `$NAME` substitution mechanism — declare a parameter once, reference it with a leading `$` anywhere an EP parameter or symbol string is expected. This makes a query easy to re-target (different database, symbols, or bucket size) without editing the graph itself. Combine `OB_SNAPSHOT` with `JOIN_WITH_AGGREGATED_WINDOW` (see the `AGGREGATION_SOURCE`/`PASS_SOURCE` pattern in §3.4's node-naming discussion) if you need book-derived aggregates joined back onto a raw trade/quote stream.

### 3.7 Corporate-actions adjustment

Apply split/dividend adjustments to a price series with the `CORP_ACTIONS` EP, most simply expressed as a `TYPE = CHAIN` section:
```ini
[CorpActionsAdjustedPrice]
SECURITY = <DB>::<SYMBOL> 0
TICK_TYPE = TRD
TYPE = CHAIN
QUERY = CORP_ACTIONS(ADJUST_RULE=PRICE,FIELDS="PRICE",APPLY_SPLIT=true,APPLY_CASH_DIVIDEND=true,APPLY_STOCK_DIVIDEND=true,APPLY_SPINOFF=false)
QUERY_ALIAS = CorpActionsAdjustedPrice
QUERY_ENTRY_FLAG = 1
```
Requires a reference-data location to be configured in the OneTick server's configuration; `ADJUSTMENT_DATE` (default: the query's own end date) controls which corporate actions have "already happened" as of that point.

### 3.8 Symbol and schema discovery

**List every symbol in a database matching a pattern** (useful both standalone and as the stage-1 leg of a multistage query, §3.2):
```ini
ROOT = FIND_DB_SYMBOLS(PATTERN="%")
ROOT_TICK_TYPE = ANY
SECURITY = DEMO_L1:: 0
```
`%`/`_` act as SQL-style wildcards; `PATTERN="%"` (the default) lists everything.

**Inspect a symbol's field schema:**
```ini
ROOT = SHOW_TICK_DESCRIPTOR
ROOT_TICK_TYPE = DAY
SECURITY = NASDAQ_IDX::COMP 0
```
Returns the field names/types for the given symbol and tick type — the fastest way to confirm exact field names (e.g. `PRICE` vs `TRADE_PRICE`, `SIZE` vs `VOLUME`) before writing a query against unfamiliar data.

### 3.9 SQL-style queries as an alternative to graph EPs

For anything expressible as a join/filter/select over named tables, OneTick's SQL front-end (§1.5) can be a faster way to prototype than wiring individual EP nodes — especially for ad hoc trade/quote joins:
```sql
SELECT
    TRD.TIMESTAMP, TRD.PRICE AS TRADE_PRICE, TRD.SIZE AS TRADE_SIZE,
    QTE.BID_PRICE, QTE.ASK_PRICE
FROM
    DEMO_L1..TRD AS TRD, DEMO_L1..QTE AS QTE
WHERE
    TRD.SYMBOL_NAME = 'A' AND QTE.SYMBOL_NAME = 'AA'
    AND start_time = '2003-12-01 9:30 EST5EDT' AND end_time = '2003-12-01 16:00 EST5EDT'
    AND SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 0) = TRUE
```
wrapped in a `TYPE = SQL` section as shown in §1.5. Move to an explicit graph (`JOIN`/`TRD_QUOTE_JOIN`, §3.4) once the query needs branching, per-node state, or finer control over join semantics than SQL's `WHERE`-clause time functions provide.

---

## 4. Common Event Processors at a Glance

The full OneTick EP catalog spans ~280 processors across categories (Aggregation, Filter, Join, Union, Transformer, OutputAdapter, and more). The ones you'll reach for most often:

| EP | Category | Purpose |
|---|---|---|
| `PASSTHROUGH` | Transformer | Plain tick-type reader; optionally narrows to specific `FIELDS`. |
| `WHERE_CLAUSE` | Filter | Splits input into `..IF`/`..ELSE` branches by a boolean expression. |
| `MERGE` | Union | Combines multiple input streams into one timestamp-ordered stream. |
| `LAST_TICK` | Aggregation | Returns the last N ticks (optionally per bucket). |
| `AVERAGE` / `SUM` | Aggregation | Simple aggregations over a time or tick-count bucket; support sliding windows via `IS_RUNNING_AGGR`. |
| `COMPUTE` | Aggregation | Runs a list of named sub-aggregations (e.g. `VWAP,TW_AVERAGE,HIGH,LOW`) in one node. |
| `JOIN` | Join | General-purpose join on an arbitrary boolean `JOIN_CRITERIA`; optimized for timestamp-equality and `SAMETIME_AS_EXISTING` conditions. |
| `TRD_QUOTE_JOIN` | Join | Purpose-built "attach the prevailing quote to each trade" join. |
| `JOIN_WITH_AGGREGATED_WINDOW` | Aggregation | Joins a pass-through stream with the result of an aggregation window computed alongside it. |
| `COALESCE` | Union | Merges several named branches, picking the highest-priority branch's row for a given timestamp. |
| `OB_SNAPSHOT` / `OB_SNAPSHOT_FLAT` | Aggregation | Periodic order-book snapshots (per-level or flattened). |
| `FIND_DB_SYMBOLS` | Other | Lists symbols in a database matching a pattern; the standard stage-1 EP for multistage queries. |
| `SHOW_DB_LIST` | Other | Lists databases available on the server. |
| `SHOW_TICK_DESCRIPTOR` | Filter | Returns field-level schema for a symbol/tick type. |
| `ADD_FIELD` | Transformer | Adds a computed or literal field. |
| `RENAME_FIELDS` | Transformer | Renames output fields (e.g. flattening `AGG.VALUE` to a plain name). |
| `CORP_ACTIONS` | Transformer | Applies split/dividend/spinoff price or size adjustments. |
| `PER_TICK_SCRIPT` | Transformer | Inline scripting for per-tick logic and persistent state (`LOCAL::` variables). |
| `WRITE_TO_ONETICK_DB` | OutputAdapter | Writes the resulting stream into a OneTick database. |

For the complete catalog, consult your OneTick installation's EP guide (`ep_guide/EP/*.htm`), which documents every parameter for all ~280 processors.

---

## 5. Troubleshooting / Gotchas

- **Wrong field names.** Databases vary in what they call price/size fields (`PRICE` vs `TRADE_PRICE`, `SIZE` vs `VOLUME`). Run `SHOW_TICK_DESCRIPTOR` (§3.8) against the symbol first to confirm actual field names before writing filters or aggregations against them.

- **`SECURITY` vs `ROOT_BIND_SECURITY` confusion.** Using plain `SECURITY` lines when you actually wanted a single merged/consolidated output (or vice versa) is the most common structural mistake — see the rule of thumb in §3.2. If a `MERGE` or `OB_SNAPSHOT` query only ever returns one symbol's data even though you listed several, check whether those symbols were bound (`ROOT_BIND_SECURITY`) or accidentally left as unbound `SECURITY` lines feeding separate, unmerged copies of the graph.

- **Filter EPs always need a branch selector.** Any `Type: Filter` EP (`WHERE_CLAUSE`, `CORRECT_TICK_FILTER`) has no default/unnamed output — a downstream `*_SOURCE` referencing it must specify `..IF` or `..ELSE` explicitly, or the query will fail to wire.

- **`JOIN`/`TRD_QUOTE_JOIN` require node names.** Forgetting `NODE_n_NAME = TRD` / `NODE_n_NAME = QTE` on the join's inputs is a common cause of join failures — both `JOIN` and `TRD_QUOTE_JOIN` require every input branch to be named (the quote branch specifically must be named `QTE` for `TRD_QUOTE_JOIN`).

- **Exact-timestamp joins can be surprising.** `SAMETIME_AS_EXISTING` and plain `TIMESTAMP` equality both resolve ties using the underlying tick-arrival sequence, which can occasionally pick an earlier "as-of" quote rather than one that is genuinely same-timestamp. If exact-nanosecond matching matters, prefer `JOIN_CRITERIA="A.TIMESTAMP = B.TIMESTAMP"` with `JOIN_TYPE=INNER` over relying solely on `SAMETIME_AS_EXISTING`, or use the prefer-exact-else-prevailing `COALESCE` pattern in §3.4 if you need graceful fallback.

- **Timezone and time-format consistency.** Keep `[_meta] TZ` consistent with the timezone assumptions baked into any literal timestamps inside `WHERE`/`SQL` clauses. The standard `start`/`end` encoding is `YYYYMMDDHHMMSSmmm` in the query's own `TZ` — don't mix this with epoch-based or other ad hoc time formats when hand-editing a file.

- **Timestamp ordering matters for some EPs.** Certain transformer/aggregation EPs (e.g. `UPDATE_TIMESTAMP`) require strictly time-ordered input and will error (`"this EP requires time-ordered series of ticks"`) if fed an out-of-order stream — make sure any upstream `MERGE`/`JOIN` has actually produced a sorted stream before such a node.

- **`PER_TICK_SCRIPT` requires declarations before code.** The script language enforces C89-style ordering: every variable declaration must appear before any executable statement, or the query will fail to parse.

- **`COMPUTE` with a changing input schema.** If `COMPUTE`'s upstream schema can change mid-stream, set `KEEP_INITIAL_SCHEMA=true` and/or supply `DEFAULT_TICK`, or the query may error out.

- **File-not-found / path issues.** `tickdb_query.exe` needs the exact path to the `.otq` file (absolute paths avoid ambiguity); a missing or misspelled path produces a clear "file not found" error rather than a silent failure.

---

## 6. Quick Reference Checklist for Building a New OTQ File

1. **Decide the query shape:** a single linear pipeline → `TYPE = CHAIN`; something expressible as SELECT/WHERE/JOIN over named tables → `TYPE = SQL`; anything with branching, named multi-input joins, or per-node state → `TYPE = GRAPH`.
2. **Decide symbol binding:** one combined output across symbols → bind them with `ROOT_BIND_SECURITY` on the merging/aggregating node; independent per-symbol runs → list them as plain `SECURITY` lines.
3. **Pick the tick type(s)** you need (`TRD`, `QTE`, `PRL`, etc.) and set `ROOT_TICK_TYPE` / `NODE_n_TICK_TYPE` accordingly; use `TYPE1+TYPE2` if a node needs to read more than one.
4. **Wire the graph:** declare `ROOT`/`NODE_n` EPs, connect them with `*_SOURCE`, name any inputs a `JOIN`-family EP needs (`NODE_n_NAME`), and pick `..IF`/`..ELSE` explicitly wherever sourcing from a filter EP.
5. **Set the time window and timezone** in `[_meta]` (`start`, `end`, `TZ`), matching the data's actual coverage — verify with `SHOW_TICK_DESCRIPTOR`/`FIND_DB_SYMBOLS` first if unsure.
6. **Confirm field names** against the real schema (`SHOW_TICK_DESCRIPTOR`) before writing `WHERE`/aggregation expressions against them.
7. **Test small first:** point `LAST_TICK` or a narrow time window at your graph before running it over a full day/range, to catch wiring mistakes cheaply.
8. **Run it:** `tickdb_query.exe -context <CTX> -otq_file <path> -readable_time true -separator ","`, adding `-s`/`-e` to override the time window or `-otq_params` to supply any `$NAME` parameters, without needing to edit the file itself.
