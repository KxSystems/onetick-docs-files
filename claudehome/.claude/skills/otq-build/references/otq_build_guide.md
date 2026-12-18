# Building `.otq` queries

This part is written by hand. Everything in it was either tested against a OneTick server (CLOUDDEV / CLOUD2 / local) or comes from the EP Guide, which is linked. Where something is only seen in files and not documented, it says so.

## 1. Mental model

A OneTick query is a **graph of event processors (EPs)**. Ticks flow from source nodes (which read one tick type of one symbol from a database) through transformers, filters and aggregations to the `ROOT` node, whose output is the query result.

- A graph runs **once per symbol** in `SECURITY` (unbound symbols). Each symbol gets its own copy of the graph, and the results are returned per symbol.
- Every tick has a `TIMESTAMP`. Ticks flow in time order. An aggregation emits a tick at the end of each bucket (or on every tick if `IS_RUNNING_AGGR=true`).
- The query interval (start/end + timezone) comes from `[_meta]`, from the caller (`-s`/`-e`, the dashboard, or the SQL `start_time`/`end_time` conditions).

## 2. Anatomy of a file

An `.otq` file is INI-style text. Each `[Section]` is one query. `[_meta]` holds file-level defaults. Minimal working example (verified on CLOUDDEV, 2026-10-21):

```ini
[Bars]                                   ; query name: run it as  file.otq::Bars
COMMENT = 1-minute closing mid for $SYMBOL
NODE_1 = PASSTHROUGH                     ; a source node: EP plus the tick type it reads
NODE_1_TICK_TYPE = NBBO
NODE_2 = WHERE_CLAUSE(WHERE="BID_SIZE > 0 AND ASK_SIZE > 0")
NODE_2_SOURCE =  NODE_1
NODE_3 = ADD_FIELDS(FIELDS="double MID=(BID_PRICE+ASK_PRICE)/2")
NODE_3_SOURCE =  NODE_2..IF              ; ..IF = ticks that passed the WHERE
ROOT = COMPUTE(COMPUTE="LAST(INPUT_FIELD_NAME=MID) MID",BUCKET_INTERVAL=$BUCKET,APPEND_OUTPUT_FIELD_NAME=false)
ROOT_SOURCE =  NODE_3
PARAMETER = SYMBOL US_COMP::NVDA         ; default values, overridable at run time
PARAMETER = BUCKET 60
SECURITY = $SYMBOL 0
TYPE = GRAPH

[_meta]
file_version = 1.0
start = 20261020093000000                ; YYYYMMDDhhmmssmmm in TZ below
end = 20261020160000000
TZ = EST5EDT
```

> The `;` comments above are only there to annotate this guide. Real `.otq` files written by OneTick do not contain them, so leave them out of files you save.

### Keys you will use

| Key | Meaning |
|---|---|
| `NODE_n = EP(PARAM=value,...)` | A node. EP parameters are written `NAME=value`, separated by commas. Values that contain commas, spaces or parentheses go in double quotes. A double quote inside a quoted value is written `\"`. |
| `NODE_n_SOURCE = NODE_a NODE_b` | Input(s) of the node, separated by spaces. `NODE_a..IF` / `NODE_a..ELSE` picks a filter's output branch. |
| `NODE_n_TICK_TYPE = TRD` | Makes the node a source reading that tick type (can be `DB::TT`). |
| `NODE_n_NAME = TRD` | Names the node, which JOIN-type EPs and `PRIORITY_ORDER` refer to (for example `JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP"`, `LEFT_SOURCE=TRD`). |
| `NODE_n_COMMENT`, `NODE_n_SHOW_COMMENT` | A comment on the node in the GUI. Write comments for humans and for the next model to read. |
| `NODE_n_X/_Y`, `NODE_n_EP_PARAMETERS_FLAG` | GUI layout and editor state. Optional when writing by hand. |
| `ROOT`, `ROOT_SOURCE` | The output node. |
| `SECURITY = DB::SYM 0` | A symbol to run for (repeat the line for more symbols). `$SYMBOL` takes the value from a parameter. |
| `PARAMETER = NAME default` | A query parameter, referenced as `$NAME` anywhere in the section. |
| `TYPE = GRAPH` / `SQL` / `CHAIN` | The kind of section. `TYPE = SQL` replaces the nodes with one `SQL = ...` key (see the SQL part). |
| `NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE` | Standard in files saved by the GUI. Keep it. |
| `[_meta] start / end / TZ` | The default interval. The caller can override it. |

A value continues onto the next line when the line ends in `\` (used for long `COMMENT` and `SQL` values).

## 3. Common building blocks

| Need | EP(s) | Note |
|---|---|---|
| Read data | source node with `_TICK_TYPE` (often `PASSTHROUGH`) | Discover a schema first (section 6). |
| Filter ticks | `WHERE_CLAUSE(WHERE="...")` | The next node reads `NODE..IF` (passed) or `NODE..ELSE` (failed). |
| New fields | `ADD_FIELD(FIELD=..,VALUE=..)`, `ADD_FIELDS(FIELDS="type NAME=expr,...")` | |
| Keep or drop fields | `PASSTHROUGH(FIELDS="A,B",DROP_FIELDS=false)` | |
| Bars / statistics | `COMPUTE(COMPUTE="AGG(...) LABEL,...",BUCKET_INTERVAL=n)`, or a single aggregation EP | `BUCKET_INTERVAL=0` gives one bucket for the whole interval. |
| Trade with prevailing quote | `TRD_QUOTE_JOIN`, `JOIN_BY_TIME`, SQL `SAMETIME_AS_EXISTING` | |
| Exact-time join | `JOIN(JOIN_CRITERIA="A.TIMESTAMP = B.TIMESTAMP",JOIN_TYPE=INNER,LEFT_SOURCE=A)` | |
| Combine streams | `MERGE`, `COALESCE(PRIORITY_ORDER="A,B")` | |
| Order book | `OB_SNAPSHOT`, `OB_SNAPSHOT_FLAT(MAX_LEVELS=n)` on `PRL`/`PRL_FULL` tick types | |
| Row state | `PER_TICK_SCRIPT`, `DECLARE_STATE_VARIABLES`, `STATE::name` | |
| Last or first N ticks | `LAST_TICK(NUM_TICKS=n)`, `FIRST_TICK(NUM_TICKS=n)` | |
| Discovery | `SHOW_DB_LIST`, `FIND_DB_SYMBOLS`, `SHOW_TICK_DESCRIPTOR` | |
| Write to a database | `WRITE_TO_ONETICK_DB` | |

Expressions (`WHERE`, `VALUE`, `ADD_FIELDS`) use the logical-expression language and the built-in functions (`CASE`, `SIGN`, `ABS`, `NAN()`, `TIME_FORMAT`, ...). `FIELD[-1]` is the previous tick's value and `FIELD[1]` the next tick's value. See the **Logical expressions** and **Built-in functions** reference pages in Part 4.

## 4. Multiple queries, stages and symbols

- **Several sections, one file:** run any one of them as `file.otq::Section`. One section can call another in the same file with `THIS::Section` (for example in `NESTED_OTQ` or `eval(...)`).
- **Two-stage (symbol list, then data):** the first stage returns `SYMBOL_NAME` values and the second stage runs for each of them. Worked example: `2stagequeryboundsymbols.otq` (Part 3).
- **Bound symbols** (`MERGE` of several symbols inside one graph) versus **unbound** (one graph copy per `SECURITY`): `DEMO_L1_MERGE_BIND_A_AA*.otq`, and *Bound_Unbound_Symbols* in Part 4.

## 5. Pitfalls (each one was hit and verified)

1. **COMPUTE renames its outputs to `<label>.VALUE`.** Add `APPEND_OUTPUT_FIELD_NAME=false` (COMPUTE and the other multi-aggregation EPs), or later nodes fail with `Field MID was not found in the tick descriptor`.
2. **`ADD_FIELDS` cannot use a field it defines itself.** `FIELDS="double A=..., double B=A*2"` fails (`field A was not found`). Put B in a second node, or repeat the expression.
3. **`FIELD[-1]` on the first tick is 0 or empty, not NaN.** Guard it: `CASE(X[-1] > 0, true, X - X[-1], 0.0)`. The same applies to `X[-5]` near the start.
4. **`FIELD[n]` with n > 0 looks into the future.** That's fine for evaluation labels but leaks the answer in a predictor. Keep such fields out of anything "live".
5. **Integer division:** `BID_SIZE/ASK_SIZE` on integers truncates. Multiply by `1.0`.
6. **A string type detected automatically is 64 bytes.** Declare `string[8] NAME=...` or use `DECLARE_STRING_SIZE`.
7. **In US_COMP, `QTE` holds one quote per exchange.** Use the `NBBO` tick type for the consolidated top of book (it also has `BID_SIZE_TOTAL`, `ASK_SIZE_TOTAL` and `BID/ASK_EXCHANGE`).
8. **`tickdb_query -readable_time` prints times in the machine's local timezone.** `omdsql -readable_time -display_tz EST5EDT` prints New York time.
9. **Expressions nested very deeply crash the parser** (an access violation past roughly 160 nested calls, repro in `DeepNest_Repro.otq`). Flatten long `CASE` chains.
10. **There is no `SQL` EP.** `ROOT = SQL(QUERY="...")` (in `VERIFY_DEMO_L1_AA.otq`) is not documented. Use a `TYPE = SQL` section instead.
11. **A file without `[Section]` headers is not an `.otq`.** `MAG7_MA_15_200_CROSSOVER.otq` and `sametime_as_existing_diag.otq` are notes saved under the wrong extension and will not load.
12. **A `JOIN_WITH_AGGREGATED_WINDOW` with a large negative `PASS_SOURCE_DELAY_MSEC` holds its output back.** For example, -86400000 is used to join each trade with the whole day's average. Any later node that joins that output to another live stream (NBBO) then reads that stream at the wrong moment, and every quote-based field is silently wrong. Do the quote joins first and the look-ahead join last (`HUGE_TRADE_IMPACT.otq`, `tools/make_huge_impact_otq.py`).
13. **Remote contexts drop connections now and then** (`ERR_00701911EOI0W: Error in recv`). Retry once before you start debugging the query.

## 6. Workflow that works

1. **Probe the schema:** run a source node with `FIRST_TICK(NUM_TICKS=3)` (or `SHOW_TICK_DESCRIPTOR`) for one minute of data. That shows the real field names and types.
2. **Build one node at a time.** To bisect an error, point `ROOT_SOURCE` at an earlier node, or copy the section and set `ROOT = PASSTHROUGH` with `ROOT_SOURCE = NODE_k`.
3. **Run it:**
   ```
   tickdb_query.exe -context CLOUDDEV -otq_file "NVDA_DIRECTION.otq::Signals" -readable_time true -separator ,
       [-s "2026-10-20 09:30:00" -e "2026-10-20 16:00:00"] [-otq_params SYMBOL=US_COMP::AAPL,BUCKET=300]
   ```
   The INFO lines and the `<GRAPH ...>` echo go to the same output. Filter them out with `grep -vE 'INFO|GRAPH|EndGraph'`.
4. **Write the COMMENTs last.** Say what each output field means, what looks ahead, and what the parameters do.
5. **Display it:** `OneTickDashboard.exe -context CLOUDDEV -f file.dash` (built by `tools/build_*_dash.py` from a shipped example dashboard).
