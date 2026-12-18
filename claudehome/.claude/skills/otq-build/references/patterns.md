# Proven patterns (copy, then adapt)

Paths are relative to this skill folder. Runnable files are in `../examples/otq/`; most have a write-up
`../examples/NN_*.md` (index: `../examples/README.md`). Machine-only files: `../examples/local/`.
Generators: `../scripts/`. Run generators with the output folder set to `<WORK_DIR>` (from the environment file).

- **Probe schema first:** source → `FIRST_TICK(NUM_TICKS=3)` or `SHOW_TICK_DESCRIPTOR`, one minute of data.
- **List symbols:** `FIND_DB_SYMBOLS(PATTERN="%")`, `ROOT_TICK_TYPE = ANY`, `SECURITY = DB:: 0` (FIND_DB_SYMBOLS.otq, ex. 02)
- **List DBs:** (SHOW_DB_LIST.otq, ex. 01)
- **Last N ticks / filter + merge / write to DB:** ex. 03, 04, 05 (05 writes: test DB only)
- **OHLCV, VWAP/TWAP, constant-volume buckets:** ex. 06, 07, 08
- **Order book snapshot:** `OB_SNAPSHOT(BUCKET_INTERVAL=60,MAX_LEVELS=3,SHOW_FULL_DETAIL=true,SHOW_ONLY_CHANGES=true)` on PRL_FULL (CME_TOB_1MIN.otq, ex. 25)
- **Consolidated book, several symbols:** one `ROOT_BIND_SECURITY` per leg + `PARAMETER =` vars, no SHOW_FULL_DETAIL (OIL_CONSOLIDATED_BOOK_L2.otq, ex. 26)
- **Merge symbols into one stream:** `ROOT = MERGE` + `ROOT_BIND_SECURITY` lines (DEMO_L1_MERGE_BIND_A_AA.otq, ex. 09)
- **Disable a symbol line:** append ` No`.
- **Multistage / symbol list from stage 1:** eval or QUERY_SYMBOLS. Extra fields → `_SYMBOL_PARAM.X` (strings, so use ATOF) (TWO_STAGE_BOUND_UNBOUND_SYMBOLS.otq, ex. 10)
- **Daily stats for every tick type, tick types found automatically (multistage), 2026-12-04:** `<WS>/otqs/MULTISTAGE_2.otq::DailyAllTickTypes` (THAILAND copy `<WS>/otqs/MULTISTAGE_THAILAND.otq`). Output per day and tick type: NUM_TICKS, NUM_SYMBOLS, FIRST_TIME, LAST_TIME.
  - Stage 1 `FDB` = `FIND_DB_SYMBOLS(PATTERN="%",SHOW_TICK_TYPE=true)`, `SECURITY = $DB:: 0`: one row per (symbol, tick type) that exists.
  - Stage 2: source `COMPUTE` (daily NUM_TICKS, FIRST_TIME, LAST_TIME) with `NODE_1_TICK_TYPE = expr(_SYMBOL_PARAM.TICK_TYPE)` → `PRESORT` with `BIND_SECURITY = eval("THIS::FDB","DB=$DB") 0` → plain `MERGE` (already carries SYMBOL_NAME, TICK_TYPE) → `COMPUTE(GROUP_BY=TICK_TYPE, daily: SUM NUM_TICKS, NUM_TICKS NUM_SYMBOLS, LOW/HIGH with EXPECT_LARGE_INTS)` → `WHERE NUM_TICKS>0` → `ADD_FIELDS DATE` → typed `TABLE`.
  - Speed: `PRESORT(BATCH_SIZE=0,MAX_CONCURRENCY=1)` (one single-threaded batch) was ~1.6x faster than defaults; more threads were slower (`<WS>/otqs/MULTISTAGE_THAILAND_3.otq`, 2026-12-05).
  - Put the `expr(...)` on the **source node**, not on the PRESORT (`ERR_040351610IEDE`). Unbound (`SECURITY = eval(THIS::FDB) 0`) gives one result per symbol+tick type instead of totals.
  - Check against `DB_INFO::<DB>` tick type `COMPLETENESS` (SYMBOL_COUNT, LOWEST/HIGHEST_TIMESTAMP). Avoid `SHOW_TICK_TYPE=true` on large option DBs (memory).
- **Trade↔quote join:** exact time ex. 12, prevailing quote ex. 13, SQL as-of ex. 11
- **MA crossover, next-bar direction:** ex. 20, 21, 22
- **Huge trades + impact with forward mids + day average:** lookahead join last (HUGE_TRADE_IMPACT.otq, ex. 23, 24; generator `scripts/make_huge_impact_otq.py`)
- **Window stats on a book (JWAW):** ex. 27
- **Cancelled orders vs trade price:** ex. 28 (generator `scripts/make_cancel_impact_otq.py`)
- **CEP simulation:** (CEP_SIM_EXAMPLE.otq, HUGE_TRADES_CEP_SIM.otq, ex. 29, 30; generator `scripts/make_huge_cep_sim_otq.py`)
- **SQL inside .otq / SQL vs graph:** `TYPE = SQL` section (SQL_*.otq, ex. 40–44; more in skill `onetick-sql-odbc/examples/`)
- **Dashboards:** build with `scripts/build_*_dash.py` from a shipped example; run `<OT_INSTALL_DIR>/bin/OneTickDashboard.exe -context CTX -f file.dash`
- **Debug a graph:** point `ROOT_SOURCE` at an earlier node, or insert a PASSTHROUGH.
- **Order lifecycle / phantom liquidity (spoofing screen):** PRL_FULL → OB_SUMMARY running book + JOIN_BY_TIME, trades via JWAW (cumulative) → running `COMPUTE(GROUP_BY="ORIGINAL_ORDER_ID",IS_RUNNING_AGGR=true)` → filter at the cancel → look-ahead JWAW last (PHANTOM_LIQUIDITY.otq, ex. 31, generator `scripts/make_phantom_liquidity_otq.py`). Merge cancel-and-re-add bursts into "walls" with a PER_TICK_SCRIPT holding per-side static LOCAL:: state (last time/price/size, wall id): see NODE_31 WALL in Warnings. SQL version: PHANTOM_LIQUIDITY_SQL.otq (ex. 32; OTQ_FILES over ::Episodes, walls via LAG + running SUM windows partitioned by symbol and side).
- **Deep-nesting crash repro (local server only):** `local/DeepNest_Repro.otq::CrashAt165`.
- **More working queries (92 .otq/.dash built in these sessions):** `<WS>/otqs/` (e.g. MULTISTAGE*, HUGE_TRADE_IMPACT_STUDY, CancelImpact, ForBessel_* dashboards, MAG7 crossovers, OB_*_CHECK).
