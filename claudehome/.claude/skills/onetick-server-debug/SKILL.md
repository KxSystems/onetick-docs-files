---
name: onetick-server-debug
description: OneTick server/runtime triage - crashes, hangs, CEP, memdb and DB writes/corrections, tick-server logs, one_tick_config, onetick.query Python API. Use for crash repros, customer server issues, or runtime/config errors.
---

# OneTick server / runtime triage

Order: this file → `references/onetick_warning_error_troubleshooting.md` → official docs.

## Safety
- Never run crash/hang repros (deep nesting, huge PERCENTILE, memdb kills) on CLOUD2/CLOUDDEV/REM_LTS. Local `DEFAULT` only.
- `ERR_00701911EOI0W Error in recv` → retry once before debugging.

## Crash triage
- CEP crash (rel_1_25_20250728, customer NY5ONETICK01:42001): stack `PerQueueTimeSeriesTickDispatcher::process_descriptor_internal` <- `PerDbSubscriber::process_tick` <- `CEPInputHelper::submit_processed_tick` on an ACTIV rawdb_rt dispatcher thread, 3 s after 13:00:00 UTC (08:00 ET), when ~630 `.CAC` series sent *first* ticks (new descriptors) to series 8 `segment-collector-PROD.otq::MarketDataClassifiedUSActiv` CEP queries had subscribed RT-only, while others did `query mod:subscribe`. Same frames 2026-10-27 12:00:03 UTC. Tip: line up the crash second with `allocated source` and `query mod:` bursts (2026-11-13).
- `onetick.query` (BUILD_rel_20260924_update1, Windows): creating/destroying `OneTickLib` more than once per process → heap corruption (0xC0000374, exit -1073740940) on the 2nd `del lib` when all hold: `max_concurrency` > 1, `PERF.ENABLE_TICK_BLOCK_SUPPORT`/`ENABLE_PARTIAL_TICK_BLOCK_PROCESSING=true`, varstring read. Not catchable in Python. Workaround: one `OneTickLib` per process. Any of conc=1 / tick blocks off / `string[N]` also avoids it. On Windows, give config paths with a drive letter and forward slashes (`C:/...`) (2026-11-11).
- OT entitlements (2026-12-01): per-symbol-per-tick-type works with one role per pair (ROLE_SYMBOL_MAP `trd_goog|^GOOG$|` + ROLE_TICK_TYPES_MAP `trd_goog|allow|TRD`), several roles per user via ACL (omit USERNAME_ROLE_MAP); a request passes only if one role allows both symbol and tick type. Only enforced through a tick server (`tick_server.exe -port N`, client socket locator, `tickdb_query -username u` to impersonate). Setup errors: needs `SERVER_LOG_DIR` (ERR_01573535ILICW); LOG_FILE_BASENAME is relative to it; `<VERSION_INFO VERSION="1">` and `</VERSION_INFO>` on separate lines (ERR_03787286EIDWL). Denied = per-symbol error 1010 "Failed entitlements check".
- Raw replay -> memdb -> CEP (2026-12-01, TSX_L): WRITE_TO_RAW one mount from MERGE(IDENTIFY_INPUT_TS,STABILIZE_SCHEMA) of SHOW_HIDDEN_TICKS(PRL_FULL)+PASSTHROUGH(TRD); bind symbols on the MERGE (SHOW_HIDDEN_TICKS rejects bound lists, ERR_00372032ECTRD). Replaying into a DB needs DB attr `COLLECTOR_ALLOW_INSTREAM_TICK_DESCRIPTORS="yes"` (ERR_022637120ETTO). CEP with a past start needs `native_memory_loader -dbname X` + MEMORY_DB_DIR (ERR_02911174RELWS) and must go through a tick server (run CEP via a remote context pointing at the local tick server). rawdb feed on PRL data needs `force_book_inserter_checking="true"` (ERR_09110152RWIBL); TSX EXCH_TIME is empty -> `primary_stitch_field="timestamp"` (ERR_07075381HNYMW). When the replayer exits, the CEP query dies ~5 s later with ERR_00000707AAAAA "Max inactivity interval 5000 exceeded for all mounts" (expected end, not a data gap). The fast-replayed pre-open data piles up on one second, so MSG_RATE fires there (38 extra HIGH); otherwise the alerts matched the historical run closely (2026-12-02).
- Symbol-name problems don't crash the server (user confirmed): dead end for crash repros.

## memdb / DB writes
- Only ONE query may write a db's memdb at a time (`ERR_00672562IOFSO ... used by different queries`). `ALLOW_CONCURRENT_WRITE=true` needs `APPEND_MODE=true` (`ERR_02754227IARUR`).
- Symbol names: rpr/./PIPE|SLASH//WILD%_*? fine; 400+ chars (WARN_NAMHWI), control chars/TAB/UTF-8 (WARN_NAYEAW), trailing spaces (WARN_NAMNSB) NOT loaded, a server WARNING per symbol; ' SP x ' fails client-side (ERR_05341187SWDHA); 'A::B::x' parsed by SQL as DB A/B (ERR_01367563SWNFW). 200k symbols + parallel LIKE readers for 20 min: no crash.
- shmem removal (local Windows): a CEP WRITE_TO_ONETICK_DB run THROUGH the server owns the memdb and closes it gracefully. Run the writer IN-PROCESS (DEFAULT) to act as a separate loader. Once the server has it mapped, Windows refuses to delete corrections_0/data_unassigned_0/index_0/shmem_0 (busy) but shmem.lock and sucessful_start_timestamp delete; the next writer runs, readers keep the old frozen count (stale memdb). No crash. Scripts: `scripts/run_shmem_reset.sh`, `run_restart_cycles.sh` (2026-11-05).
- Corrections with locator PRIMARY_KEY (+ ALLOW_CORRECTIONS_TO_MEMDB) via WRITE_TO_ONETICK_DB: same key values + other fields changed replaces ticks (memdb: no DATE; archive: DATE + APPEND_MODE=true). Ticks must carry `DELETED_TIME msectime` and `TICK_STATUS int`, else `ERR_08942323FEHDW`. A symbol first loaded without them gets a 2nd descriptor (rows double) → use fresh symbols. Each memdb correction pass gets slower (~15 s → ~2.5 min for 43,200 ticks after 20 passes). `DB/SHOW_TICK_TYPES(SHOW_SCHEMA=true)` shows one schema per tick type for the DB (varstring shown as string[8]); use SHOW_TICK_DESCRIPTOR on a PASSTHROUGH for real types. Monthly archive dirs hold the same mmap files as a memdb (2026-11-12).

## Logs and config
- Tick server log: `<OMD_ROOT>\log\tick_server.<port>.<HOST>.<YYYYMMDD>.log` (UTC). Entries start `^[0-9]{14} LEVEL: Thread N` (ELK multiline start). INFO logs each query's GRAPH XML; many-symbol queries make ~5.7 MB lines → drop/truncate GRAPH lines before shipping.
- `${VAR}` in one_tick_config.txt → `ERR_00683086EIRBT ... substitution of variable X` unless `ONE_TICK_CONFIG.ALLOW_ENV_VARS=yes` is at the top.

## onetick.query (Python) on this machine
- `No module named 'onetick.query'` → PYTHONPATH (`<one_tick>\bin;<one_tick>\bin\python`) not set, so pip `site-packages\onetick` (query_webapi only) is picked.
- `python3` is 3.14 without numpy (`numpy._core.multiarray failed to import`); use Python311\python.exe.
- Set `PYTHONFAULTHANDLER=1`, else a native crash prints nothing; check `echo %ERRORLEVEL%`.
- Reference: `references/onetick_python_reference.md`.
- RT raw test data without a collector (2026-12-09): write one-line text (`message type RECORD_UPDATE size 0;symbol name X timestamp_sec N timestamp_usec 0;1	"v";2	"v";`, header + TICK_DESCRIPTORS_END first, size/offset are recomputed) and run `rt_text2raw -dbname DB -mount mount1 -filename f.txt -replace_date YYYYMMDD`; each call makes a new raw file (= collector restart). Data on RECORD_IMAGE messages was not loaded as PRL ticks; start each file with an empty image and use `type PRL = ( exists 1 )`. rt_memory_loader `-threading_model queued:N -symbol_transformed_during_loading true` forces separate-db recovery (WARN_072044818NRER).
- Time simulation for repro packs (2026-12-09, docs/time_simulation.html): file `method=offset` / `start=<epoch sec>` + env `OMD_SIMULATE_TIME=<file>` (Windows: nothing else; Linux also LD_PRELOAD gettimeofday_simulate.so). Each process starts at `start` (prints "Engaging 'offset' time simulator"), so memory loaders load that day's raw data whatever the real date.
