---
name: otq-build
description: Build, edit, run or debug OneTick .otq graph queries (EPs, joins, order books, aggregations, tickdb_query). Use for any .otq work or OneTick query error. Holds the .otq gotchas.
metadata:
  version: "1.0.0"
---

> otq-build **1.0.0** (2026-11-19). Paths below are relative to this skill folder; `<WS>` = the workspace
> root that holds `kb/` and `docs/` (here: three levels up, `../../..`).

## 0. Environment and data first
- Read `<WS>/docs/environment.md` first: `<OT_INSTALL_DIR>`, `<WORK_DIR>`, contexts (which are shared), DBs, symbol formats.
  If it is missing, create it from `templates/environment.template.md`: ask for `<OT_INSTALL_DIR>` and context names, then
  discover DBs with `examples/otq/SHOW_DB_LIST.otq` and symbols with `FIND_DB_SYMBOLS.otq`; ask which contexts are shared.
- Before building on a DB you haven't used: probe one minute (source → `FIRST_TICK(NUM_TICKS=3)` or `SHOW_TICK_DESCRIPTOR`).

# Building / editing `.otq` queries

## Rules
- `.otq` = INI (`[Graph]` sections + `[_meta]`), never XML. Spec: `references/OTQ_FORMAT_NOTES.md` (826 lines, read by section).
- Build guide (pitfalls §5, workflow §6): `references/otq_build_guide.md`.
- EP params: `<WS>/kb/ep/ep_docs/<EP>.md`; does it exist: grep `<WS>/kb/ep/EP_CATALOG.md`. Don't guess, flag inferences.
- Recipes: `references/patterns.md` → worked examples `examples/README.md` (31 write-ups + runnable `examples/otq/`).
- Plain tick types (`TRD`, `NBBO`); `DB::TT` only when one symbol reads two DBs.
- Keep the user's QueryDesigner layout; never regenerate a file over their edits (write `<name>_2.otq`). Generate via `scripts/make_*.py`, output to `<WORK_DIR>`.
- **Generated layout (user's rule, 2026-11-25): keep each branch on one vertical line** (same X for all its nodes), branches ~1100 px apart, sources on the top row, row = depth of the node in the graph (~500 px per row), the same stage of parallel branches on the same row (e.g. every detector's alert-conversion nodes side by side), MERGE / ROOT centred at the bottom. Nodes are wide in QueryDesigner / OneTickDisplay: leave room. Implementation: `G.layout()` in `<WORK_DIR>/tools/make_tma_otq.py` (column per branch, depth rows, `stage=` for aligned rows).
- Lookahead JWAW (big negative `PASS_SOURCE_DELAY_MSEC`) goes **last**, after all quote joins.
- Never run crash/hang repros on a context the environment file marks as shared.
- Probe first: source → `FIRST_TICK(NUM_TICKS=3)` or `SHOW_TICK_DESCRIPTOR`, one minute of data.

## Running
- `tickdb_query -s/-e` wants `YYYYMMDDHHMMSS` (no dashes/spaces); `"YYYY-MM-DD HH:MM:SS"` → `Invalid start time` on this build. Add `-timezone <TZ>`, else `-readable_time` prints machine-local time. Safest: start/end in `[_meta]` (`YYYYMMDDHHMMSS000`, `TZ = America/New_York`).
- Console output sometimes splits one long CSV row over two lines; check row counts before trusting a parse.
- `ERR_00701911EOI0W Error in recv` → transient remote drop; retry once.

## Errors → fixes
- `Unrecognized parameter SHOW_FULL_DETAILS` → `SHOW_FULL_DETAIL` (no S).
- `ERR_00000707 Empty query list for chain query` → XML `.otq` used; use INI.
- `DB_LOCATOR not specified for context cloud2` → `CLOUD2` uppercase.
- `data locations not configured for database CME_FEED` on CLOUD2 → use `CME_GLOBEX`.
- `ERR_02124186 Attribute SOURCE must be present` → drop `SHOW_FULL_DETAIL=true` when OB_SNAPSHOT has multiple bound symbols.
- MERGE output split per symbol → `ROOT_BIND_SECURITY`, not `SECURITY`.
- `Field X was not found` after COMPUTE → `APPEND_OUTPUT_FIELD_NAME=false`.
- ADD_FIELDS can't reference a field defined in the same node → split into two nodes.
- No `SQL` EP → use a `TYPE = SQL` section (see skill `onetick-sql-odbc`). `HEAD` is not an EP either.
- FIRST/LAST on nsectime fields (EXCH_TIME) in COMPUTE → `ERR_00188864TEWHW`; add `EXPECT_LARGE_INTS=true` to that aggregation (2026-11-04).
- JOIN_WITH_AGGREGATED_WINDOW with `BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW` (AGGREGATION_SOURCE and PASS_SOURCE from the same WHERE branch) → `ERR_00000707AAAAA: map::at`. Leave the default, add 1 if the current tick must count (2026-11-04).

## Silent-wrong-result traps
- `X[-1]` on the first tick = 0/empty, not NaN. Guard it. `X[n]` with n>0 looks into the future; never in live predictors.
- Integer division truncates: multiply by `1.0`. Auto-detected strings are 64 bytes: declare `string[N]`.
- JWAW with `PASS_SOURCE_DELAY_MSEC=-86400000` before a quote join → all forward mids wrong. Lookahead join last (2026-10-21).
- CME OB_SNAPSHOT modify = two rows with the same ORDER_ID (SIZE=0 at old level + new level). Not a data error.
- JOIN_BY_TIME drops the fields of a source whose first tick arrives after the leader's first tick (later `Attribute CUM_VOL was not found`). For "value so far" from another stream use JOIN_WITH_AGGREGATED_WINDOW(BUCKET_INTERVAL=0) (2026-11-04).
- OB_SUMMARY(IS_RUNNING_AGGR=true,BUCKET_INTERVAL=0) on NASDAQ::PRL_FULL + JOIN_BY_TIME(EACH_FOR_LEADER_WITH_LATEST) gives the book *after* each event (a cancel is already removed from BID_SIZE) (2026-11-04).
- JWAW repetition count (BUCKET_INTERVAL=600) gave 1 for ticks in the SAME millisecond as earlier ones; window seems ms-granular and excludes same-ms ticks (inferred). Count bursts with a PER_TICK_SCRIPT + static `LOCAL::` vars instead (2026-11-05).

## Nesting / params
- JOIN_WITH_QUERY: `OTQ_QUERY` and `OTQ_QUERY_PARAMS` are *expressions*, quote the literal: `OTQ_QUERY="'THIS::G2'"`, `OTQ_QUERY_PARAMS="'P1=$P1,P2=$P2'"`. Inner symbol defaults to outer `_SYMBOL_NAME`; `DEFAULT_TO_VALUES_FROM_QUERY=true` keeps the inner query's symbols. Param concat in a symbol: `${P1}_${P2}` (`$P1"_"$P2` keeps quotes, `$P1_$P2` reads param `P1_`). Verified in CHECKPAR.otq (2026-10-29).
- `NODE_k_NESTED_INPUT = IN` on a source node (QueryDesigner adds it) makes the node wait for outer input when nested. `NESTED_OTQ(OTQ_NAME="THIS::G")` returned nothing (no error) on CLOUDDEV; duplicating nodes via the generator worked (2026-11-04).
- Encrypted OTQs: internal `otq_encryptor.exe -otq_file in.otq -request_type encrypt [-licensed_entities "A, B"] -output_file_path out.otq` (also `decrypt`); not shipped to clients (QA test `D:\dev\qatests\tick\qatests\central\encrypted_otqs_test.pm`). tickdb_query runs them in-process and via server; server logs only `Encrypted otq files won't be logged`. Licensed entities must be in the license. Can't be saved by omdsql or nested (2026-11-13).

## Crashes / hangs (local server only)
- Expression nesting deeper than ~160 calls → access violation (`examples/local/DeepNest_Repro.otq::CrashAt165`).
- `PERCENTILE(NUMBER_OF_QUANTILES=100000000)` → hang.

## DB metadata (catalog work, 2026-11-16)
- DB EPs need the `DB/` prefix in `ROOT`: `DB/SHOW_TICK_TYPES()`, `DB/SHOW_LOADED_TIME_RANGES()`; plain `SHOW_TICK_TYPES` → `ERR_02795133EWWKE unknown tick processor`. Symbol = `<DB>:: 0`.
- Size a DB before listing symbols: `SHOW_ARCHIVE_STATS()` (TOTAL_SYMBOLS, TOTAL_TICKS, TOTAL_SIZE per archive day). Never `FIND_DB_SYMBOLS` over a long range or `SHOW_TICK_TYPE=true` on option DBs: millions of rows exhausted RAM.
- Query range outside a DB's locator → `ERR_09604316DSARE Database locator has a gap ... between X and Y`; clamp to SHOW_DB_LIST START_TIME/END_TIME or start at Y.
- Many `SECURITY = <DB>:: 0` lines batch DBs in one query (~7 s connect overhead saved), but one bad DB (no access, no locator) aborts the whole batch: split and retry.
- A one-day GMT window returns two archive days for non-GMT DBs; pick the row whose DATE is the wanted day.

## Memory (2026-11-17)
- `GROUP_BY(QUERY_NAME=...)` runs one graph instance per key: ~46 KB per key (40k quotes: 2.15 GB of 4.56 GB held). Do NOT replace it with ORDER_BY + PER_TICK_SCRIPT when a JOIN is downstream: ORDER_BY breaks time order -> `ERR_02667396JWEDE JOIN: this EP requires time-ordered series of ticks` (2026-11-19, corrects 2026-11-17). If the per-key string is only tested with INSTR, use FIRST_TICK(GROUP_BY="key,STATUS") -> bit per status -> SUM(GROUP_BY=key) -> BIT_AT. Recipe: skill `otq-optimize`, `scripts/optimize.py` step 1.
- Fewer fields into aggregations (GROUP_BY FIRST/LAST_TICK, HIGH, SUM) and JOINs = less memory: they store ticks, often all day. Put PASSTHROUGH/TABLE(only fields used later) right before them. Details: skill `otq-optimize` (2026-11-19).
- Keyed JOIN without a time condition keeps both inputs in memory for the whole query (JOIN doc).
- No `%` operator in expressions (`ERR_023723120W0TW`): use `MOD(a,b)`.
- Inserting a node before a JOIN input: give it the old source's `_NAME`; JOIN matches inputs by NAME, else `ERR_02293490IEWSO Indexes assigned to named sources must be continuous` (2026-11-19).
- SUM outputs double: `BIT_AT` on it -> `ERR_05257847FE1RN`; cast with ADD_FIELDS `long X=SUM_FIELD` first (2026-11-19).
- measure_perf: `-summary_file` is mandatory; per-EP memory columns need `withdll.exe -d:liballocation_interceptors.dll measure_perf.exe ...` (~50x slower: 140 s query -> ~2 h). Unbound branches (nested OTQ_QUERY) need a graph `SECURITY` else `ERR_06048542NNWTO`. Rank by `unreleased_memory` (own memory held); `peak_allocated_memory` is inherited along the chain (2026-11-19).
- JWAW does not replace whole-day keyed JOINs on aggregates: the aggregate is only final at bucket end, so a correct JWAW needs a lookahead delay that buffers the pass side anyway (fx_memopt2, 2026-11-19).
- Private test env for local data (config + locator + ACL + CSV loader): skill `otq-optimize`, `scripts/make_env.py`. ACL file: one tag per line (else `ERR_08301729LIWOA`); CSV_FILE_LISTING needs rows sorted by time and a typed header (`ccypair,double pips`) for numeric columns (2026-11-19).
- 2026-11-25: `COMPUTE` rejects `ALL_FIELDS_FOR_SLIDING` (`ERR_04640440UDWST`); its equivalent is `SHOW_ALL_FIELDS=true` (with `IS_RUNNING_AGGR=true`: one output per arriving tick, all input fields kept). `ALL_FIELDS_FOR_SLIDING` belongs to the single-aggregation EPs (SUM, NUM_TICKS, ...).
- 2026-11-25: JWAW with `AGGREGATION_SOURCE` = `PASS_SOURCE` → `ERR_09513288IGEWT`. For "window so far on the same stream" use running `COMPUTE(SHOW_ALL_FIELDS=true, BUCKET_INTERVAL=N)` instead: it also matches a grouped COMPUTE window exactly (a JWAW market window skips same-ms ticks, so broker/market shares came out > 1).
- 2026-11-25: Time-of-day window: use `TIME_FILTER(START_TIME=HHMMSSmmm,END_TIME=...,TIMEZONE=...)`, not `HOUR()*100+MINUTE()` in a WHERE.
- 2026-11-25: `MERGE(STABILIZE_SCHEMA=true)` of branches with different fields misaligns tickdb_query CSV output (field order differs per symbol, no new header) and changes the schema mid-stream (bad for CEP): give each branch the same fields/types (ADD_FIELDS + PASSTHROUGH), then plain MERGE.
- 2026-11-25: Per-group bucket result + the bucket total (same timestamp): `JOIN_BY_TIME(LEADING_SOURCES=<grouped>,SAME_TIMESTAMP_JOIN_POLICY=EACH_FOR_LEADER_WITH_FIRST)` worked (TSX closing auction broker share).

## Loading remote data into a local DB (2026-11-30)
- Copy CLOUD2 data into a local DB in one query: source → `ROOT = WRITE_TO_ONETICK_DB(DATABASE=..,DATE=YYYYMMDD,CONTEXT=DEFAULT,APPEND_MODE=true,PROPAGATE_TICKS=false,OUT_OF_RANGE_TICK_ACTION=EXCEPTION)` + `ROOT_PROCESS_LOCALLY = 1` (user's pattern), run `-context CLOUD2`. The sink runs on the client. Query one GMT day when the DB has the default GMT day boundary.
- `ERR_09197296IITEE Modification access is denied` → add the DB with `write_access="true"` to the ACCESS_CONTROL_FILE (acl.txt).
- `archive_format="parquet_partitioned"` on Windows → `ERR_08463444EICWR Error creating symbolic link ... A required privilege is not held` → set `ARCHIVE_DIR_IS_SYMLINK="false"` on the DB in the locator (loses cross-tick-type reload atomicity only).
- `tickdb_query -symbols` takes a FILE (one `DB::SYM` per line); overriding needs at least one `SECURITY` line in the graph (`ERR_07689116AIMWI`). Multi-symbol output order is not stable between DBs: sort before comparing.
- 2026-12-01: JWAW can't take order-book EPs: `AGGREGATION="OB_SNAPSHOT_FLAT(...)"` → `ERR_01231923ECWWC ... does not support COMPUTE`. Book at each trade: running `OB_SNAPSHOT_FLAT(IS_RUNNING_AGGR=true,BUCKET_INTERVAL=0)` + `JOIN_BY_TIME(LEADING_SOURCES=T)`, or POINT_IN_TIME on a running-book graph (fastest). Per-trade JOIN_WITH_QUERY rebuild (start=_START_TIME,end=TIMESTAMP) gives identical values but is O(n²): 4000 trades = 150 s vs 3.7 s. Set MAX_INITIALIZATION_DAYS=0 on nested book queries, else each also replays the previous day. tickdb_query log lines start with a date too: filter data with `^[0-9]{13},`.
- 2026-12-01: Never `2>&1 | grep -v INFO` on tickdb_query CSV output: a stderr log line can land mid-row and the filter removes the row's start (lost/garbled alert, e.g. v2 `155711.315`). Use `> out.csv 2> out.err`. Book context on alerts: reuse the running OB_SUMMARY node + `JOIN_BY_TIME(LEADING_SOURCES=ALERTS,SAME_TIMESTAMP_JOIN_POLICY=EACH_FOR_LEADER_WITH_LATEST)`; same alerts, +~5 s.
- 2026-12-04: `JOIN` with no `JOIN_TYPE` behaved as LEFT_OUTER (local test; the doc gives no default), and an unmatched left tick comes out **without** the right side's fields (schema changes per tick), so a later expression on `B.X` fails with `ERR_09507533IOIWI field B.X was not found`. Put `TABLE(FIELDS="B.X <type>,...",KEEP_INPUT_FIELDS=true)` after the JOIN to declare them. Typed `TABLE` fields also stop a missing first day from fixing the wrong type.
- 2026-12-04: `FIND_DB_SYMBOLS(SYMBOLS_TO_RETURN=WITH_TICKS_IN_QUERY_RANGE)` on a historical query → `ERR_08956773IOIWW` (CEP only). Use `TICK_TYPE=<TT>` and drop zero-tick symbols downstream (`NUM_TICKS > 0`).
- 2026-12-04: several tick types in one source = a `MERGE` node with `TICK_TYPE = A+B+C` (PASSTHROUGH rejects it: `ERR_00372032ECTRD`; `A,B` or `*` silently return 0 rows). `MERGE(IDENTIFY_INPUT_TS=true)` adds a `TICK_TYPE` field and works for an unbound symbol, but under bound symbols (PRESORT `_BIND_SECURITY`, any symbol) it fails with `ERR_02841203MREWW ... TICK_TYPE is already present` (corrected 2026-12-04: not a STAT field, STAT has none); with `IDENTIFY_INPUT_TS=false` there is no TICK_TYPE field at all. For all tick types use the multistage recipe below.
- 2026-12-04: a JOIN_WITH_QUERY sub-query that binds its own symbols (PRESORT/source `_BIND_SECURITY`, incl. `eval(...)`) returned 0 rows on CLOUDDEV while it works standalone; only `SYMBOL_NAME`-driven sub-queries returned data. Not needed for tick types: use the multistage recipe below.
- 2026-12-04: `COMPUTE(BUCKET_INTERVAL=1 day, GROUP_BY=DATE)` re-emits every earlier DATE group as an empty row in later buckets (SHOW_INTERVALS_WITHOUT_TICKS=false doesn't stop it). One bucket is already one day: drop GROUP_BY and add DATE after the COMPUTE. Per-day DB summary recipe: `<WS>/otqs/MULTISTAGE_2.otq::DailyAllTickTypes`.
- 2026-12-04: **Multistage tick types** (user's MULTISTAGE.otq): stage 1 `FIND_DB_SYMBOLS(SHOW_TICK_TYPE=true)` -> its TICK_TYPE column is a symbol parameter of stage 2, read with `TICK_TYPE = expr(_SYMBOL_PARAM.TICK_TYPE)`. Unbound (`SECURITY = eval(THIS::FDB) 0`) gives one result per symbol+tick type. For cross-symbol totals bind the list on a PRESORT but put the `expr(...)` tick type on the SOURCE node below it: on the PRESORT itself -> `ERR_040351610IEDE ... unresolved bound tick type ... references _SYMBOL_PARAM`. Recipe: `<WS>/otqs/MULTISTAGE_2.otq::DailyAllTickTypes` (THAILAND: matches DB_INFO COMPLETENESS).
- 2026-12-05: Bound PRESORT over many tiny series (multistage tick-type counts, 35k symbol x tick type on THAILAND): `PRESORT(BATCH_SIZE=0,MAX_CONCURRENCY=1)` = one single-threaded batch was fastest (1 day 22-27 s vs 38 s default; week 32 s vs 53 s; same rows). More threads or BATCH_SIZE 100-10000 were slower (35-49 s); graph CPU_NUMBER made no difference. Batching/concurrency for bound symbols is set on the PRESORT, not the graph (PRESORT doc). Recipe: `<WS>/otqs/MULTISTAGE_THAILAND_3.otq`.
