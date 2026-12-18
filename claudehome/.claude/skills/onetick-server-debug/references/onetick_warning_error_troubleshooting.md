# OneTick KB — Troubleshooting Articles (Compiled)



This file is being built up incrementally, one batch of articles at a time. Each entry below has the article title, source link, author, and a paraphrased summary of the problem and solution (not verbatim text from the page).

---

## 1. Database locator has a gap

Occurs when a query's date range isn't fully covered by the locator's configured intervals for a database. Fix: verify the queried interval falls inside the locator's defined ranges, correct the locator's date ranges on the tick server if needed, and — on older builds before BUILD_20181023143748 — watch for mismatches between a client-side/proxy locator's broader intervals and a narrower remote tick server locator, which can trigger this error even when data itself is fine.

## 2. [To be Reviewed] Failed to map file view for ... with error Cannot allocate memory.

A system-level (not OneTick-specific) memory-mapping limitation, usually seen in the tick server log. Suggested checks: review OS limits via `ulimit -a`, and raise `vm.max_map_count` (view current value via `sysctl vm.max_map_count`) to allow more mapped memory regions. On the OneTick side, increasing the locator's `PERF.SHMEM_DATA_SEGMENT_SIZE_MB` (default 16MB) reduces the number of memory segments created, though it requires larger contiguous memory blocks to be available. Memory fragmentation can also be a cause — stopping the memory loader, clearing the shmem directory, and restarting can serve as a temporary workaround while the root cause is investigated. See also the "Linux settings recommendations for OneTick" article.

## 3. Error in send: Broken pipe

Indicates a client disconnected from a server process (raw data server or tick server), possibly triggered by a memory loader/rawdb CEP adapter restart, or a query using `READ_FROM_RAW`. Generally expected behavior rather than a bug: if seen in the raw data server log, check for a loader/adapter restart; if seen in the tick server log, it commonly just reflects a GUI client disconnecting; it can also result from a network interruption between client and server.

## 4. Field DELETED_TIME must exist in the ticks that need to be inserted, updated, or deleted

Raised when trying to modify or correct (insert/update/delete) ticks in a database whose time series lacks the required `TICK_STATUS` and `DELETED_TIME` fields. Fix: these fields need to be present from the initial load — add `DELETED_TIME = 0` and `TICK_STATUS = 0` in the normalization config for the first load. For an already-loaded accelerator database missing these fields, a workaround is to split the locator into date segments around the gap and reload just the missing days. Points to the OneTick docs sections on modifications and corrections in `datamodeling.html` for more detail.

## 5. OTQ execution from the client through ODBC

Error "Query contains more than one graph" occurs when running an .otq file through ODBC (e.g. from SSIS) without naming a specific query, and the file contains more than one. Fix: reference the specific query as `otq_filename::query_name`. For multi-stage queries (where later stages call earlier ones internally), only the final stage's query name needs to be specified in the ODBC client call. Points to OneTick's `sql.html` docs and a related KB article on SQL-invoked queries.

## 6. Modification access is denied to database

Raised when a `WRITE_TO_ONETICK_DB`-based OTQ runs but the executing user lacks write access to the target database. Fix: grant write access for that user/database in the tick server's access control file (located/created via the `ACCESS_CONTROL_FILE` config parameter), following the format described in the `WRITE_TO_ONETICK_DB` EP documentation. After updating access control, apply the change by running `refresh_access_control.exe` or restarting the tick server. Note this applies broadly to DB/INSERT_RAW, DB/UPDATE, DB/DELETE, DB/RENAME_FIELDS, WRITE_TO_RAW, WRITE_TO_ONETICK_DB, and SQL DELETE/INSERT/UPDATE statements. References the OneTick Installation & Administration Guide's Access Control File section and `refresh_utils.html`.

## 7. Cannot obtain the list of valid symbol dates, connection to the server is unencrypted

Occurs when a query targets a database whose locator entry requires encryption (`ENCRYPT="true"`) but the client connection is unencrypted. Fix: either remove `ENCRYPT="true"` from that database's locator entry or set it to `"false"`. Encryption is otherwise enabled globally via the `ENCRYPTION_TYPE` parameter in the main config, which loads the corresponding encryption module for all databases flagged as encrypted. See OneTick's `Encryption.html` docs for setup details.

## 8. Database id differs from the rest of the files in the archive

Archive files each carry an ID, and a query complains if the files within an archive don't all share the same ID — normally a sign the archive is incomplete (a missing, corrupted, or mismatched-version index or data_unassigned file). Common causes: copying an archive mid-query, or copying/removing only some of an archive's files instead of the full set. Fix: reload the affected date's database from raw data, or copy over the complete, matching archive files.

## 9. Data can't be loaded/write into Onetick database (state keys or missing mandatory fields issue)

Happens when a tick descriptor is missing one of the mandatory PRL fields (price, size, deleted_time/update_time, buy_sell_flag, tick_status, record_type), or when a non-PRL tick descriptor unexpectedly includes state/status keys it shouldn't have. Fix depends on load path: for a native loader, fix the custom collector code; for the RT loader, fix the normalization config; for `WRITE_TO_ONETICK_DB` EP or `otq_query_loader_daily.exe. General field-requirement reference: OneTick's `datamodeling.html`.

## 10. Loader reported decompression error

Seen as a "buffer error in a compressed stream" from the memory loader — usually means the raw data file is corrupted, or a raw file was swapped out and no longer matches the loader's saved recovery state. Corruption can result from a collector being killed/crashing, disk space running out, or a host reboot; the `validate_raw_data.exe` tool (in `one_tick/bin`) can confirm whether raw data is actually corrupted. A quick workaround for corrupted data is running the memory loader with `-handle_corrupted_data`. Either way (corruption fixed, or raw data replaced), the recommended recovery is a fresh start: stop the memory loader, delete the shmem directory, then restart it. Points to the `-handle_corrupted_data` option docs in `rtloaders.html` and `native_loaders.html`.

## 11. Can not have query with empty GlobalQueryId

Typically surfaces when a client-side Data Query Application (built on the OneTick API) shares one API class instance across multiple threads for concurrent queries — the API is thread-safe overall, but a single Connection instance shouldn't be used concurrently from several threads; each thread needs its own OneTick objects (the exception being `omd::OneTickLib`, which is created once and kept alive until all threads are done). Fix is to redesign the application so each thread owns its own instances. Separately, on older builds this error was also seen from a client/server version mismatch (e.g. client compiled against 1.13 connecting to a 1.17 server) — resolved by upgrading and recompiling the client to match. References the Thread-safety section of the OneTick Developer's Guide.

## 12. Resource temporarily unavailable (error 11)

`pthread_create` fails with "Resource temporarily unavailable" when the system can't spin up another thread — either genuine memory pressure, or a Linux/Unix thread-count limit has been hit. Fix: confirm available memory first; if that's not the issue, check and raise the relevant OS limits — the per-user `RLIMIT_NPROC` soft/hard limits (viewable via `ulimit`), the kernel-wide `threads-max`, `pid_max`, or a cgroup PIDs-controller cap. The article walks through checking and adjusting each of these both temporarily (`ulimit`, `sysctl -w`) and permanently (`/etc/security/limits.conf`, `/etc/sysctl.conf`).


## 13. Error loading shared library "openssl"

A load error for `openssl_encryption.dll` most often comes down to a syntax mistake in `one_tick_config.txt` — typically a "smart" curly double-quote character used around `openssl` in the `ENCRYPTION_TYPE="openssl"` setting instead of a plain straight quote. A separate, unrelated cause was a conflict between OpenSSL libraries and Python 3.7+, fixed as of the `initial_20201013120000` weekly build. Also worth checking that the OneTick `bin` directory is present in `PATH` (or `LD_LIBRARY_PATH` on Linux). Fix: correct the quote character, verify the PATH/LD_LIBRARY_PATH setting, and update the build if the Python/OpenSSL conflict applies.

## 14. Error in OB_SNAPSHOT: initial order book state was not found

`OB_SNAPSHOT*` EPs need to reconstruct book state as of query start time by looking backward for a prior snapshot; this error means no usable state was found within the lookback window set by `BOOKS.MAX_INITIALIZATION_DAYS` (default: 1 day). Fix: if a usable snapshot exists further back, increase `BOOKS.MAX_INITIALIZATION_DAYS`; if no prior data exists and an empty starting book is expected/acceptable, set `FETCH_INITIAL_BOOK_IN_LOADER=CARRY_ALL_BOOKS`. If book state genuinely isn't available at all, that points to an upstream issue — either the collector/data vendor (for native collectors) or the normalization config (for RT collectors) — that needs separate investigation.

## 15. Unexpected end of websocket connection

Client-side symptom of the websocket connection to a web server closing abnormally, generally due to the connection being interrupted — e.g. the web server was restarted. Fix/next step: check whether the restart was a scheduled event or investigate for a network interruption as the cause.

## 16. time value doesn't match the specification

Raised by the ASCII loader when the time format specified in the format description file doesn't match the actual timestamp value in the corresponding ascii data column, causing that line's timestamp extraction to fail. Possible causes: the time format spec itself is wrong, the wrong column is designated via `time_index`, the input file has lines that legitimately don't match the data structure (e.g. certain TAQ ascii files) and should be skipped, or the time value contains hidden/non-printing characters. Fix depends on cause: correct the format spec (a high volume of these errors usually points here), fix the `time_index` column reference, use `ignore_line_with_prefix` to skip known non-data lines rather than treating them as errors, or strip hidden characters from the value. See the ASCII loader docs' format description file section for more, including `ignore_line_with_prefix`.

## 17. Error in SSL_write : error on underlying socket: Broken pipe

On older proxy tick server builds (pre-BUILD_20190730120000), this can actually indicate an authentication failure — the user isn't authorized against the tick server — surfacing misleadingly as a broken-pipe socket error. A specific bug fix (2019-06-07) addressed sporadic broken-pipe exceptions from authenticated queries through a proxy tick server. Fix: confirm the user is present in the authentication users file (usernames are case-sensitive there), and/or upgrade the proxy tick server build.

## 18. Ambiguous use of TIMESTAMP in the logical expression

Happens in OneTick SQL when a query uses the `TIMESTAMP` pseudo-field to bound the time range (`timestamp >= time`, `timestamp < time`), but the input tick schema also has an actual field literally named `TIMESTAMP` — creating a naming collision the parser can't resolve. Fix options: use `start_time`/`end_time` conditions instead of the `timestamp >= / <` pseudo-field syntax; or eliminate the conflicting field, e.g. by setting `PREFIX_FOR_OUTPUT_TICKS` on EPs that introduce a `TIMESTAMP` field (such as `JOIN_WITH_QUERY`), or using `RENAME_FIELDS` to rename it. See the OneTick SQL docs' "specifying times" section.

## 19. Archive appears to be corrupted

An "invalid index into compression state" error means the tick server considers the archive corrupted — usually from an issue during the original load, or the archive being altered after loading (e.g. during a transfer). Fix: re-acquire the archive. Check loader logs around the original load for the underlying cause, then reload. If the archive was downloaded, compare its size/checksum against the source — a mismatch means re-download (or escalate to the vendor if the source itself looks bad); if it was copied locally, using `rsync` with atomic replace-on-completion avoids partial-copy corruption.

## 20. Location of the license file is not specified or license file disables local queries

Two distinct causes produce this "local queries are disabled" error: (1) the main OneTick config is simply missing the license-related parameters, or (2) query and data sit on the same collector box, but that collector's license was generated without the "local query" feature enabled. Fix for (1): add `ONE_TICK_LICENSE_FILE` and `LICENSE_REPOSITORY_DIR` (the latter for the tick server) to the main config. Fix for (2): request a license with local-query enabled. To diagnose which case applies, check whether those two parameters are set, and inspect the license itself with `license_viewer.exe` against the license file — if it lists other features but no `QUERY` feature, local queries aren't licensed.



## 21. rt_loader_daily error - bad type for typed field, fid: &lt;n&gt;, type: unknown (16), value size: 8

Seen with a custom collector when a field written as `uint64` in the raw data (e.g. an order ID field) is referenced in the normconfig as `uint` (e.g. `field[k] order_id uint = ( get 20002 )`). Root cause: as of the article's writing, `uint64` isn't a supported normalization type. Workaround: change the field's type in raw data collection from `uint64` to `int64`. Full `uint64` support added in recent builds.

## 22. In SQL processor: field [] was not found in the tick descriptor.

A few distinct scenarios trigger this: the field genuinely isn't in the tick descriptor; an outer join/merge (`JOIN`, `JOIN_BY_TIME`, `JOIN_WITH_QUERY`, `MERGE`) propagates ticks even when only one side has a match, leaving some output ticks without all joined columns; or a query parameter meant to be a string literal wasn't quoted/escaped properly and got parsed as a field name instead. Fix: confirm the field exists via `SHOW_TICK_DESCRIPTOR`; if it's a join/merge column-consistency issue, use `TABLE` EP to enforce consistent output columns with default values for missing ones; if it's a quoting issue, either quote the parameter value properly (escaping quotes when passed via API/CLI) or quote the parameter reference itself when building the query.

## 23. In PRICE_NOT_KEY mode: PRL message arrived with empty price for symbol

Shows up in the loader log when `PRICE_NOT_KEY` is set (in normalization or the locator) but a PRL message comes in with no price. Fix: pair `PRICE_NOT_KEY` with an explicit "uninitialized" value for the PRICE field — either via the field's `UNINITIALIZED_VALUE` property in normalization (the recommended place to configure this, rather than the locator), or via the `UNINITIALIZED_PRICE` locator parameter. If any numeric value could legitimately be a real price, `NaN`/`nan` is a common choice for the uninitialized value (e.g. setting `UNINITIALIZED_VALUE` to `"NaN"` on the PRICE field). See the datamodeling docs' `PRICE_NOT_KEY` section for details.

## 24. The number of column titles does not match the number of columns.

Occurs with `CSV_FILE_LISTING` or `CSV_FILE_QUERY` EPs. Usually caused by a mismatch between the `FIELD_DELIMITERS` parameter and the file's actual delimiter — the default is `", "` (comma followed by space), but many CSVs use just a comma, so the trailing space in the default gets misread as an extra column separator. Fix: set `FIELD_DELIMITERS` to match the file's real delimiter.

## 25. Multiple outputs for the same symbol and node name are produced

Comes from `onetick.query.run()` / `run_numpy()` when a query produces more than one result for the same symbol/node combination — the default output structure (a symbol/result map) can't represent that. Fix: pass `output_structure=otq.OutputStructure.symbol_result_list` so results are returned as a list instead, which supports multiple entries per symbol/node.


## 27. Memory loader error: Version of serialization format

A serialization-format version mismatch (e.g. "required version: 2, supported versions: 3") appears after a OneTick upgrade when the memory loader wasn't cleanly restarted. You can confirm this diagnosis by rolling back to the previous version and starting the loader without a clean start — the error should disappear, confirming it's a stale-state issue rather than something else. Fix: after any OneTick update, perform a clean restart of memory loaders (`rt_memory_loader`) — stop the loader, delete the shmem folder, then restart it.

## 28. Failed to find RAW_DB with ID RAW_DB_NAME in database DB_NAME

Means the raw DB ID the client is looking for isn't present in the local or remote (RDS-side) locator. Normally the raw DB ID must match between client and RDS host, unless overridden via the locator's `db_name_on_server` (different DB ID on the server side) or `remote_rawdb` (different raw DB ID on the server side) properties. Fix: correct the raw DB name in the relevant locator, or use `db_name_on_server`/`remote_rawdb` if the names genuinely can't be made to match. This is a common FT (fault-tolerance) misconfiguration — worth checking the loader's primary/backup raw location settings, the locator on both primary and backup RDS, and that remote RDS locations are specified correctly (note PRIMARY/BACKUP are the default raw source labels in loaders). See `rawdata.html` docs for `db_name_on_server`/`remote_rawdb` usage.

## 29. It is not, currently, supported to have a query with apply-times-daily flag set, while one of the involved databases has multiple locations, with at least one remote location among them.

An unsupported combination: `apply_times_daily` is set on a query, and one of the databases involved spans multiple locations where at least one location is remote. Workarounds: restructure the query to avoid needing `apply_times_daily` (e.g. splitting into separate per-day queries at the script level), or change the database's location configuration if that's feasible.

## 30. Failed to load compression module OMD_LIBARCHIVE

Seen from client apps (`tickdb_query.exe`, Python API) running a query with `CSV_FILE_LISTING` against a local file — the error prints just before results (which still return correctly), traced to a bug from BUILD_20190927120000. Also seen more generally when running ASCII/other loaders on some Windows 10 builds. Fix: upgrade to BUILD_20191219120000 or later, which contains the fix. If it persists after upgrading, and `OMD_LIBARCHIVE.dll` is confirmed present in the `one_tick/bin` folder, installing/updating the Microsoft Visual C++ 2017 Redistributable (x64) resolves it.

## 31. Maximum expected number of decimal fraction digits in field SIZE is [], however size [] has more fractional digits

Triggered by a fractional `SIZE` field exceeding the allowed number of decimal digits — either at load time, if it exceeds the locator's `BOOKS.SIZE_MAX_FRACTIONAL_DIGITS` (default 0), or at query time, if it exceeds an `OB_*` EP's `SIZE_MAX_FRACTIONAL_DIGITS` parameter. The error message itself was made clearer starting with build BUILD_update2_20210528120000. Fix: raise the relevant parameter — `BOOKS.SIZE_MAX_FRACTIONAL_DIGITS` in the locator if it happened during loading, or the book EP's `SIZE_MAX_FRACTIONAL_DIGITS` if it happened in a query.

## 32. CEP query issued for database X, but RUNNING_QUERY_SERVER_ADDRESS is not configured for that database

For CEP support, a database must either be hosted on a tick server listed under `<CEP_TICK_SERVERS>` in the client locator, or have `RUNNING_QUERY_SERVER_ADDRESS` explicitly set in its database definition. Fix: add one of those. See the CEP Guide's Configuration section for setup details.

## 33. No archives are configured for [database] for [date]

Seen when loading raw data via ASCII or RT daily loaders, when the date being loaded falls outside the time range configured for that database in the locator. Fix: extend the locator's time range for the archive database definition to cover the needed date. See the OneTick Installation & Administration Guide's Configuration section.

## 34. Decompression error: failed to allocate sufficient memory for internal decompression routines

Usually appears in the tick server log alongside the "Failed to map file view... Cannot allocate memory" error, and is considered a downstream symptom of that same underlying memory-mapping issue. Fix: follow the resolution steps in article #2 above ("[To be Reviewed] Failed to map file view for ... with error Cannot allocate memory") — system memory-limit tuning (`ulimit`, `vm.max_map_count`), increasing `PERF.SHMEM_DATA_SEGMENT_SIZE_MB`, or addressing memory fragmentation via a memory loader restart.

## 35. File RfaOMMSubscriber.cpp line 94: Error decoding data dictionary

Thrown by `rfa_omm_collector_realtime.exe` when it can't open the data dictionary file — usually a stale path. Notably, the feed config folder was renamed from `.../one_tick/config/feed/reuters` to `.../one_tick/config/feed/refinitiv` in recent OneTick versions, so a path still pointing at the old `reuters` folder will fail. Fix: verify/update the data dictionary path to the current `refinitiv` folder location.

## 36. KEEP_INITIAL_SCHEMA EP parameter must be set to 'true' or/and DEFAULT_TICK parameter must be specified when COMPUTE is used inside COMPUTE EP and when the input schema changes

Triggered when an aggregation EP (e.g. `LAST_TICK`, `FIRST_TICK`) nested inside a `COMPUTE` EP hits a schema change, without either `DEFAULT_TICK` defined or `KEEP_INITIAL_SCHEMA=true` set on that inner EP. Note: the error message itself was misleading (didn't name the actual inner EP involved) — a fix for that message was implemented and available in fresh build. Fix: set `KEEP_INITIAL_SCHEMA=true` and/or define `DEFAULT_TICK` on the EP nested inside `COMPUTE`.

## 37. File OneTickRequestGroupHelper.cpp line 29880: Error in OneTickRequestGroupHelper::CrossServerQueryLocalBoundary::connect_remote_source : attempt to connect more remote sources than the number of existing

Occurs with a specific combination against virtual DBs: ticks are joined from merged data, the query start time falls in the memory DB lifetime range but is from the previous GMT day, both memory and historical DBs are remote, and the memory DB for one of them isn't available for that previous day. Root cause was a known bug, fixed in build 1_21_20210628075113 / weekly build initial_20210715120000. Fix: upgrade to a build at or after that fix. If upgrading isn't possible: set the `PREFER_ARCHIVE` locator variable (and ensure the prior day's archive data loaded successfully) so queries prefer archive over real-time memory data when the two overlap; or, if the exact start time doesn't matter, move the query start time outside the memory DB's lifetime range. See locator variable docs for `PREFER_ARCHIVE` and `MEMORY_DATA_MAX_LIFE_HOURS`.

## 38. OneTick type is not mapped

An ODBC driver error meaning it's encountered a data type it doesn't yet support/map. Fix: upgrade to a more recent build — specific enhancements that addressed missing type mappings include support for `TYPE_DECIMAL128` and 64-bit unsigned integers in the OneTick ODBC driver.

## 39. Build number of &lt;&gt; is &lt;&gt;, while version of libonetick is &lt;&gt;

A build-version mismatch between custom code (UDEPs, UDFs, or client apps) and the currently loaded `libonetick`. Fix: recompile custom C++ code after every OneTick upgrade, and make sure out-of-the-box UDFs are run/imported from the same build currently in use. See the OneTick Developer's Guide's "Building Library" section.

## 40. Loader for database located in &lt;archive_location&gt; for the date &lt;date&gt; is already running. Only one instance of the loader for a given database and date can be running at one time

Thrown by the daily loader (and by `WRITE_TO_ONETICK_DB` EP) when it detects another loader instance already running for the same database/date, enforced via a `<date>.lock` file in `<archive_location>/locks`. A known edge case: if the archive location's disk gets unmounted mid-load, the lock file can be left in a stuck state even after the loader process is killed, so the next run reports "already running" even though nothing actually is. Fix: ensure only one loader instance runs per DB/date; if it's a stuck lock, delete/rename the `<date>.lock` file before restarting the loader. For `WRITE_TO_ONETICK_DB`, concurrent writes are supported only in append mode (`APPEND_MODE=true`, for adding new symbols/tick types), with queries on the same tick server, and the tick server log should be checked for actual success/failure since client-side error/warning propagation is disabled in that mode. See the `WRITE_TO_ONETICK_DB` EP guide for details.

## 41. Realtime db has not updated for last &lt;&gt; seconds, historical portion of requested continuous query can not be executed

In CEP queries that stitch historical and real-time data, historical ticks come from the memory database during the stitching phase. If the memory DB's latest tick timestamp hasn't advanced for a configurable period (default 300s), the CEP query gives up with this error. Fix: if a setup legitimately has long stretches without memory DB updates, raise `CEP.MEMDB_MAX_INACTIVITY_INTERVAL_SEC` (configurable since build BUILD_initial_20200820120000). The article cautions against setting this too high — a longer timeout delays detecting a genuinely stalled memdb, and in merges of an active DB with a stalled one, ticks from the active side can pile up waiting; the stitching phase also uses a mutex across time series that can slow other queries sharing the same CEP adapter. See the config variables doc for this setting and the CEP Guide's stitching section.

## 42. Too many open files

An OS-level error meaning the process has hit its open-file-handle limit (covers both disk files and sockets). Check the limit with `ulimit -n` and what's open with `lsof -p PID` or `ls -l /proc/PID/fd`. Since BUILD_20130612213500, `PERF.SHMEM_UNMAP_DELAY_SEC` (default 5s) keeps memory-mapped DB files open briefly after last access to speed up repeated queries against real-time/accelerator DBs — which contributes to handle usage. Fix options: raise the open-file limit (`ulimit -n`, or edit `/etc/security/limits.conf` for a persistent change), or lower `PERF.SHMEM_UNMAP_DELAY_SEC` (including to 0) in `one_tick_config.txt`, at some performance cost. Separately, versions before BUILD_20140326084307 had a specific bug where `CSV_FILE_QUERY` in a transformer query held one file handle per symbol, causing this error — fixed.

## 43. missing image for symbol

Every RT data stream must begin with an IMAGE message (generated at initial subscription, or restored from a snapshot file if the collector's been running continuously). If a symbol's raw data doesn't start with an image, the RT loader exits fatally. Root cause is most often a missing snapshot for that day — snapshots are normally regenerated daily (via a process usually kicked off by `db_updater`) so loaders don't have to replay months of history. Fix: rebuild the missing snapshot(s) using `rt_snapshot_creator.exe`, starting from the date the snapshot went missing (or the collector was restarted — indicated by raw file names not starting at 000000 time) and moving forward through all subsequent days. As a last resort for feeds known to genuinely misbehave, `-ignore_missing_images` makes the loader skip pre-image messages instead of failing (reporting the count skipped) — but this masks real configuration problems and shouldn't be used unless the feed behavior is confirmed. For custom collectors, verify the collector code actually emits an image message at start; if the feed itself is at fault, escalate to the data vendor. See the RT loaders docs' snapshot maintenance section.

## 44. Error while loading shared libraries: libonetick.so: wrong ELF class: ELFCLASS64

Indicates a 32-bit/64-bit mismatch, most commonly seen with OneTick's RFA tools — Reuters only provides 32-bit RFA Market Data libraries, so OneTick's RFA tooling is 32-bit only, and mixing 32-bit and 64-bit `bin`/`lib`/`bin/rfa` packages from different OneTick builds triggers this. Fix: make sure `PATH` (Windows) / `LD_LIBRARY_PATH` (Linux) points to OneTick libraries from the same build and same bitness as the failing tool — for RFA tools specifically, ensure `LD_LIBRARY_PATH` includes the `bin`, `lib`, and `bin/rfa` directories from that same matching build.

## 45. Exception was thrown: ERROR: vector::_M_range_check

Recorded in the tick server log when querying a previous day's data from a parquet-format archive to compute an average daily volume and write results back — traced to a bug in symbol comparison handling during query/append-load processing: parquet database queries could throw a vector index-check exception). Fixed in build 1_21_20210628075113. Fix: upgrade to that build or later. See `docs/parquet_archives` and the `READ_FROM_PARQUET` EP guide for more on parquet archives.

## 46. Data fetching call took # msecs, message was retrieved

Slow-disk-read warnings in the RDS log, which can cascade: if disk reads take too long, the memory loader's default 20-second wait for data expires, the connection closes with a `CONNECTION_ERROR`, and on reconnection the mount can take a while to find its correct read position again. Root cause is typically disk I/O slowness and should be escalated to host/infra admins. Mitigations: raise `RAW_DATA_LOADER.MAX_RDS_HEARTBEAT_WAIT_SEC` above the default 20s (e.g. to 60) so the loader tolerates slower disk response before disconnecting; enable the collector-side locator parameter `COLLECTOR_TIMESTAMP_INDEXING=true` to speed up mount-position recovery after reconnects; and if raw files sit on a shared disk that gets locked by other processes, consider moving them to local disk. See the config variables and locator variables docs for these parameters.

## 47. Configuration parameter SOCKET.TCP_KEEPALIVE_RETRY_COUNT is not supported on Windows

`SOCKET.TCP_KEEPALIVE_RETRY_COUNT` (max keep-alive retry attempts on tick server/RDS socket connections) isn't available on Windows, because Windows Vista and later fix the keep-alive probe count at 10 with no way to change it at the OS level. As a consequence, the related `SOCKET.TCP_KEEPALIVE_RETRY_INTERVAL_SEC` setting also has no effect on Windows. This became a hard error starting in April 2020; older OneTick versions wouldn't have raised it. No workaround beyond not setting this parameter on Windows hosts.

## 48. Failed to set process affinity mask: Invalid argument

Happens when the system tries to run OneTick on a CPU core not permitted by the license's affinity restrictions, or by the `PERF.AFFINITY_MASK` config variable — commonly seen alongside a `taskset`-related warning on Linux when a requested core falls outside what the license allows. Diagnosis: run `license_viewer.exe` against the license file and check for `CPU's allowed`, `MAX_CORES`, `AFFINITY_MASK`, and `START_CORE`/`END_CORE` entries (note: if both `AFFINITY_MASK` and `START/END_CORE` are present, the range values are ignored in favor of the mask). `PERF.AFFINITY_MASK` in the main config can further restrict which cores OneTick uses, but only within what the license already allows — it can't loosen the license's own restriction. Fix: ensure the process only targets license-permitted cores; if more cores are genuinely needed, contact Support to have the license updated. See the config variables doc's `PERF.AFFINITY_MASK` entry.

## 49. Version of &lt;&gt; state file doesn't match currently supported version, version &lt;&gt; is currently supported

Specific to `logged_error_loader.exe`'s state-tracking file (named `logged_error_loader.<dbname>.<datadate>.state` in `SERVER_LOG_DIR`), which the loader uses on restart to resume parsing logs from where it left off. This error means that state file's version doesn't match what the current loader build expects — can happen e.g. if the database was deleted while the loader was stopped. Fix: move or rename the current state file, and also move or rename the raw data files the loader had created for that date, then restart the loader so it performs a clean load. See the `logged_error_loader` docs' Recovery section.

## 50. Attempt to append a tick with timestamp not higher than an already existing timestamp for symbol

Comes up when loading in append mode (`-append` flag) or via `bulk_insert` over the REST API: a tick whose timestamp isn't higher than the archive's current highest timestamp for that symbol gets silently rejected rather than submitted. To actually insert/modify ticks with lower timestamps, the locator needs `PRIMARY_KEY` set to the fields that uniquely identify a record, and the time series needs the special `DELETED_TIME` (msectime) and `TICK_STATUS` (int) fields to support modification. Note: `TIMESTAMP` must always be part of `PRIMARY_KEY`, and must be listed first. See the locator variables docs for `PRIMARY_KEY`.

## 51. Unexpected data &lt;&gt; type received

An older client app doesn't recognize a data type sent by a newer tick server — e.g. `TYPE_DECIMAL128` was added in BUILD_20190530120000, so pre-upgrade clients error out on fields of that type. Fix: upgrade the client build to a version that supports whatever data types the tick server/loader build is using. Data types are enumerated in `OneTickDataType.h` under the client library include path.

## 52. Version error: the server received graph query with concurrency information version 0. This server build supports version 1 only

A specific client/server compatibility break: client build `rel_1_20_20201125024528` isn't compatible with newer server builds (bug, fixed in later releases). Fix: preferably use a client build with that fix. If upgrading the client isn't feasible, either upgrade the server to a build that includes the compatibility fix, or add `COMPATIBILITY.SUPPORT_TS_CLIENT_REL_1_20_20201125024528=true` to the server's main configuration file.

## 53. Script function doesn't exist

A query using `PER_TICK_SCRIPT` EP breaks after calling `EVAL_PER_TICK_SCRIPT_FUNC()` — often working on the very first run but failing afterward, and working fine if `PER_TICK_SCRIPT` is disabled. This was a known bug starting in build 20210406, fixed in build 1_21_20211216133015 (bug  `EVAL_PER_TICK_SCRIPT_FUNC` fails after the first run). Fix: upgrade to that build or newer. See the `PER_TICK_SCRIPT` EP guide and the `EVAL_PER_TICK_SCRIPT_FUNC` builtin function docs.

## 54. Connection string is used. Username/password will be ignored

A harmless warning seen when initializing an ODBC connection to the tick server: it means the tick server used credentials embedded in the connection string rather than a separately-sent login/password. No action needed — this warning can be safely excluded via a log monitor exclude pattern. See the ODBC setup docs' section on using a connection string instead of a DSN.

## 55. OS reboot is more recent than last successful memloader start

Detects that the host was rebooted since the memory loader last started successfully — a scenario that risks corrupting memory-mapped files. Fix: perform a clean restart of the memory loader — stop it, remove the shmem directory, then start it again.

## 56. Error while loading shared libraries: libonetick.so: cannot open shared object file: No such file or directory

Seen when running `get_host_info.exe`; typically means either a permissions issue reading the library files, an incorrect library path, or (rarely) the library files genuinely missing from the package. Fix: verify read permissions on the libs, confirm the path provided is correct, and confirm the libraries are actually included in the package — then correct whichever is wrong.

## 57. ImportError: &lt;/path/to/lib&gt;: version `&lt;lib_x.xx&gt;' not found

Occurs running a OneTick build newer than BUILD_20211020120000 on RHEL/CentOS 6 — the executable needs a newer GLIBC than that OS provides. Since RHEL/CentOS 6 reached end-of-life in 2020, recent builds no longer support it. Fix: upgrade to a modern, officially supported RHEL/CentOS version rather than trying to backport newer libraries onto the old OS.

## 58. CEP - Slow consumer. Number of queued bytes(&lt;&gt;, blocks:&lt;&gt;) exceeded limit:&lt;&gt;

Happens on high-volume CEP queries: each query's output ticks queue up (per-query) before being sent to the client over a socket, and the default queue cap is 100MB — exceeding it produces this error. Fix: increase the CEP adapter's `output_queue_limit` option. See the CEP Guide's common adapter options section.

## 59. User OneTick does not have permission to make configuration changes in this tick server

Straightforward permissions error: the user lacks rights to make config changes or issue refresh requests against the tick server. Access is governed by the access control file, pointed to via `ACCESS_CONTROL_FILE` in the main config (omitting it behaves like an empty file, i.e. no one has access). Access can be granted universally (`ALLOW_REMOTE_CONTROL=yes` in the main config — not recommended for production) or per-user by allowing the `CONFIG_CHANGE` operation for specific roles in the access control file. Fix: grant the appropriate universal or per-user access rights. See the Installation & Administration Guide's Access Control File section and the refresh_utils docs' access control section.

## 60. Instant recovery: initialization failed due to the broken state from the last run, falling back to separate-db recovery mode (position-based recovery is not available in Native FT mode)

Instant recovery (Native FT's default recovery mode) fails when the prior memory loader run didn't shut down cleanly — e.g. it was killed, crashed, or was upgraded to a build with an incompatible instant-recovery state format. Instant recovery depends on a valid state file plus a proper termination signal to the loader. On UNIX, stop OneTick components via `stop_onetick_daemon.pl <start-script-name>`, which sends SIGTERM then SIGKILL after a default 5-second wait (overridable via the `ONE_TICK_KILL_WAIT_TIME` env variable in that script); on Windows, use the Windows Service Manager to stop components individually. See the native loaders docs' recovery section and the Installation & Administration Guide's "Stopping component" section.

## 61. Error in Order Book (OB) EPs: "State key change detected while GROUP_BY option is set"

Triggered when `OB_SNAPSHOT`/`OB_SNAPSHOT_WIDE`/`OB_SNAPSHOT_FLAT` EPs receive ticks whose state key fields differ subtly in the tick descriptor — e.g. the same field being `string[5]` in one tick and `string[10]` in another. Diagnosis: use `SHOW_TICK_DESCRIPTOR` to pinpoint exactly where the incoming ticks diverge. Two ways to fix it: adjust the normalization process so it doesn't produce ticks with inconsistent descriptors in the first place (more work, but cleaner for queries), or insert a `TABLE` EP before the OB EP to force a consistent tick descriptor across all incoming ticks, converting any conflicting state key field types to match.


## 62. Unexpected end of encrypted data

Similar in nature to the plain "Error in send: Broken pipe" article, but for encrypted connections — indicates the client disconnected from the tick server unexpectedly, possibly due to the tick server being restarted (e.g. by an OOM killer) or failing for another reason such as an authentication config problem. Fix: investigate the underlying reason for the disconnection; likely causes overlap with those in the "Error in send: Broken pipe" article.

## 63. Recovery position &lt;position_number&gt; wasn't reached

Happens when raw files were modified/moved after the memory loader stopped, but shmem wasn't cleared — so on restart, the loader tries to recover from its old state and looks for a raw file that no longer exists at the expected path, before falling back to loading from a newer file. Fix: whenever a collector restarts or raw files are modified, perform a clean memory loader restart — stop it, delete the shmem folder, then start it — rather than restarting in place. See the RT loaders and native loaders docs' recovery sections.

## 64. Query ids longer than 255 characters are not currently supported in queries

A query id is `filename.otq::query_name`, and this error means it's exceeded 255 characters — either genuinely (fix: shorten the otq filename and/or query name), or, if no query id is actually that long and the error appears randomly, it may indicate memory corruption elsewhere (e.g. from C++ API misuse like sharing the same object across threads unsafely), which needs a proper investigation/code review rather than a quick fix.

## 65. "Insufficient number of bytes read" with an archive on NFS

A read-error message with several distinct causes: (1) archives migrated to cold storage like AWS Glacier while still appearing as regular files — confirmable via `md5sum` returning an I/O error; (2) transient network issues against an S3-backed archive causing repeated failed reads — mitigated by raising `AMAZON_S3.UNSUCCESSFUL_REQUEST_RETRIES_COUNT` (available since build initial_20200420120000) so the system retries more before giving up; (3) an NFS-specific race where a loader reloading/appending an existing date's archive removes the old archive directory even while a query is still reading it — something local filesystems normally prevent, but NFS may not. For case 3, fix by setting `ARCHIVE_DIR_IS_SYMLINK=yes` (avoids in-place directory replacement) together with `DB_ARCHIVE_REPLACED_COPY_LIFETIME_HHMMSS` set to a suitable delay, so old archive copies aren't deleted until in-flight queries have had time to finish. See the locator variables docs for both settings.



## 66. Exception thrown ERROR: JSON parser error: Invalid value

A malformed JSON message published to a Kafka collector's topic, with normalization enabled (`-convert_msgs_to_ticks true`, the default), causes the collector to error and restart — and since it resumes from the same read position, this can loop indefinitely on the same bad message. There's no built-in option to skip bad data mid-stream; the collector expects pre-validated input. Fix: either ensure only well-formed messages are published (validate upstream), or disable `-convert_msgs_to_ticks` so normalization happens later as a separate step applied only to validated data — which also protects against data loss from normalization issues. See the Kafka Native Collector docs for the `-convert_msgs_to_ticks` option.

## 67. Database auto-discovery failed

Means none of the servers listed in the locator's `TICK_SERVERS` section could be reached — typically because those servers are down. Fix: check the tick server logs to understand why it went down, confirm the server host/port is reachable from the client or proxy (e.g. via `telnet HOSTNAME PORT`), and restart the tick server.

## 68. INFO: error code = 393229

Appears in mbpipe collector logs when a field definition file lists more than one Bloomberg field mapped to a single field, but the incoming message doesn't contain any of them. Despite looking like an error, this is just a debug-level log message and not an actual problem to fix.

## 69. User [] does not have permission to use [] event processor or function

Raised when a user lacks the necessary permission for a specific EP or function, per the tick server's access control settings. Fix: edit the access control file to grant that user (or their role) permission for the relevant EP, then apply the change by restarting the tick server or running `refresh_access_control.exe`. Example structure: define a role, assign the user to it, then allow that role for the specific EP ID in the `<event_processors>` section. See the access control docs for the full schema.

## 70. Error occurred while detecting OneTick distribution bin/python directory location

Two common triggers: (1) the `bin/python` folder was moved out of its default distribution location, so it's no longer where OneTick expects it; or (2) a custom C# client app copies `csomd.dll` into its own project/NuGet package, and Python-related config parameters (`UDEP_PY`, `UDEP_PY_DIR`, `UDF_PY`, etc.) are present in `one_tick_config.txt` even though the app doesn't need Python — required modules are located relative to wherever the linked `libonetick` file sits, and a copied DLL breaks that assumption. Fix for case 1: move the `bin/python` folder and its contents back to the default distribution path. Fix for case 2: create a separate copy of `one_tick_config.txt` with Python-related parameters removed, and point that C# app's `ONE_TICK_CONFIG` environment variable at the new config (multiple configs can coexist on one box for different apps this way). The article notes that copying OneTick distribution components out of the install location is generally discouraged. See the C# API docs' project-setup and issues sections.

## 71. Exception was thrown: ERROR: In WRITE_TO_ONETICK_DB: DATE was specified as a string, a number in the format YYYYMMDD was expected: DB_DATE

`WRITE_TO_ONETICK_DB`'s `DATE` parameter has specific rules: it should be left unset when writing into an accelerator or memory database, but must be set (to the archive's date) when writing into an archive database — and it must resolve to a constant value/expression in `YYYYMMDD` numeric format, not a string. The article gives three patterns for deriving it correctly: from the query's start/end time via an expression like `expr(ATOL(TIME_FORMAT("%Y%m%d",_START_TIME,_TIMEZONE)))`; from a query parameter (e.g. `$DB_DATE`, passed in as `YYYYMMDD`); or computed in an earlier query stage and passed through as a symbol parameter (e.g. `expr(_SYMBOL_PARAM.DB_DATE)`) for use in a later stage.

## 72. ERROR: SSL handshake failed: error:1416F086:SSL routines:tls_process_server_certificate:certificate verify failed: broker certificate could not be verified

Covers two related `WRITE_TO_KAFKA` EP `CONNECTION_PROPERTIES` issues: (1) the properties must be comma-separated with no extra whitespace/newlines between them — a line break or stray character after a comma causes the next property to be misparsed as an invalid config key; and (2) when `ssl.ca.location` is set, a broker-certificate verification failure can occur — since SSL verification itself is handled by the underlying SSL library rather than OneTick, this usually means the CA path is misconfigured or the relevant root CA isn't installed/trusted. Fix: format `CONNECTION_PROPERTIES` as a single clean comma-separated string, and if `ssl.ca.location` is causing verification failures, either correct it or, if publishing works without it, omit the setting entirely.

## 73. Access denied to database

Governed by the tick server's access control setup, which has three tiers: databases not listed anywhere default to read-allowed/write-denied for everyone (controlled overall by `ALLOW_PUBLIC_DB_ACCESS`, default YES); databases explicitly listed at the database level deny anything not explicitly permitted (and CEP access specifically must be explicitly granted here, since it's not bundled with read access at this tier); role-level entries default to read permitted if unspecified. Access types include `read_access`, `write_access`, `cep_access`, `memdb_access`, and `destroy_access`, settable at both database and role level. An `OTHER_DBS` entry can be used to configure access for any database not otherwise listed, following the same rules as listed databases. Fix: adjust the relevant access control entry (or `ALLOW_PUBLIC_DB_ACCESS`) for the affected database/role. See the Installation & Administration Guide's Access Control File section for the full rule set.

## 74. ERROR: In transformer query: input timestamps are out of order for input time series. Some EPs in this transformer query require the timestamps of input ticks to be in the chronological order

Occurs when a transformer query includes an order-dependent EP (`MERGE`, `JOIN_BY_TIME`, `OB_SNAPSHOT`, `INSERT_TICK`, etc.) but input ticks aren't strictly chronological. Root causes: alternative timestamps arriving late/out of order, an earlier EP in the transformer (e.g. `ORDER_BY`) reordering ticks before a downstream order-sensitive EP, or normalization merging multiple mounts into one symbol with overlapping/inconsistent timestamps. Four possible fixes depending on the cause: (1) tune `ALTERNATIVE_TIMESTAMP_MAX_DELAY` and `ALTERNATIVE_TIMESTAMP_MAX_OUT_OF_ORDER_INTERVAL` locator variables to sort ticks within a delay window before they reach the loader (at the cost of added latency); (2) set `OTQ_FILTER_OUT_OF_ORDER_TICK_HANDLING` (available from build 1_25+) to `WARN_AND_SKIP_TO_AVOID_EXCEPTION` or `ADJUST_TIMESTAMP_TO_AVOID_EXCEPTION` so the transformer skips/adjusts problem ticks instead of failing; (3) insert a `PRESORT` EP before the order-dependent EP within the transformer query itself; or (4) fix the normalization logic responsible for merging mounts so the resulting stream is properly time-ordered before it reaches the transformer. See the linked docs on handling out-of-order ticks in loaders, alternative timestamp support, and the relevant locator variables.

## 75. Errors: Cannot allocate memory

A more detailed treatment of the same class of issue as article #2 (shmem segment allocation failures). Three possible root causes: hitting the Linux `vm.max_map_count` limit (default 65530) on memory-mapped regions; hitting the locked-memory limit (`ulimit -l`); or memory fragmentation preventing a contiguous allocation even when total free RAM looks sufficient. Fixes: raise `vm.max_map_count` (check with `sysctl vm.max_map_count`, set temporarily with `sysctl -w`, and permanently via `/etc/sysctl.conf` + `sysctl -p`); check and raise `ulimit -l` if needed; increase the locator's `PERF.SHMEM_DATA_SEGMENT_SIZE_MB` (default 16MB) to reduce the number of mmap segments needed (requires a clean memory loader restart, and needs larger contiguous memory blocks to be available); or, for fragmentation, do a clean memory loader restart (stop, delete shmem, start) or a host reboot.

## 76. ERROR: raw memory data reader invoked on a different type of raw data

Happens when the loader/RDS reads raw data whose actual storage type (memory vs. file) doesn't match the `access_method` configured in the locator. Several ways this can arise: a raw db directory holding both memory and file raw data for the same mount/day; switching `access_method` without cleaning up old raw files of the previous type (often surfacing during recovery); collector and RDS locators configured with mismatched `access_method` values; or the memory loader recovering state from a prior GMT day (per `MEMORY_DATA_MAX_LIFE_HOURS`) whose raw data type differs from the current setting. Memory raw data always has an associated `size.<filename>` file; file raw data never does — `rt_text_dump.exe` (with `-filename` for file type, or `-dbname`/`-mount`/`-datadate` for memory type) can confirm which type is actually present. Fixes: convert raw data to the needed type using `adjustdump.exe` or `raw_replayer.exe` (in either direction between memory and file); archive old memory raw data to file format via `archive_raw_memory.exe` and move it out of the active directory; make sure collector and RDS locators agree on `access_method`; and after any such change, do a clean memory loader restart (stop, delete shmem, start). See the raw data maintenance docs, `adjustdump` docs, and raw processing utils docs for the tools involved.

## 77. failed to locate the file 'global.xml'

Logged by Apache Tomcat when Web Dashboard opens a `.dash` file saved by a different OneTickDashboard build than the Web Dashboard's own version. Harmless — it doesn't actually break anything and can be safely ignored. If preferred, it can be cleared by opening the dash file with the OneTickDashboard version matching the Web Dashboard, saving it, and re-uploading.

## 78. Attempt to create connection object while omd::OneTickLib object is not created

Seen in custom Data Query applications built on the OneTick API when a connection object is created before the API itself is initialized. Fix: instantiate `omd::OneTickLib` first — and keep that single instance alive for the whole application, only destroying it after all threads are done using the OneTick API. See the OneTick Developer's Guide's initialization section.



## 79. File OtqParser.cpp line 555: [file name].otq : File was not found

An older-build bug where `GROUP_BY` EP incorrectly reports a file-not-found error when the called query contains `JOIN_WITH_QUERY` (bug, fixed in BUILD_20200820120000). Fix: upgrade the OneTick server build, since the query executes server-side. If the `GROUP_BY` query is referenced via `THIS:`, also ensure `TICK_SERVER_OTQ_CACHE_DIR` is configured in the server's main config — it specifies the directory used to upload client queries to the tick server. See the config variables doc for `TICK_SERVER_OTQ_CACHE_DIR`.

## 80. Event processor &lt;&gt; specifies invalid propagation order &lt;&gt;

An older-build bug where a nested query containing a commented-out node could trigger this propagation-order exception (bug, fixed in weekly build initial_20201013120000). Fix: either remove the commented-out EP from the nested query and rerun, or upgrade to that build (available via OneTick's omddist FTP) or later.

## 81. Native FT: mount [mount name]: tick received from data source (input id 1) has out-of-order timestamp

Native FT loaders don't tolerate out-of-order timestamps in raw data — this error is expected in that case, even though the same data would load fine without FT enabled. One specific known cause: a bug in the bpipe collector (introduced in BUILD_20190530120000, fixed in BUILD_update5_20210223120000, bug — the collector could submit an out-of-order cancellation) affecting both daily and memory loaders. Fix: correct the out-of-order data at the source; if it's the bpipe collector bug, upgrade to BUILD_update5_20210223120000 or later.

## 82. File GraphClientSideFileCache.cpp line 107: Error when opening /tmp/[filename.otq] on server: No such file or directory.

The directory set via `TICK_SERVER_OTQ_CACHE_DIR` (often `/tmp`) had its cached query file wiped out — either by the OS or a user — so the tick server can't find it anymore. Immediate fix: restart the tick server, which re-caches what's needed. Better long-term fix: point `TICK_SERVER_OTQ_CACHE_DIR` at a directory outside the OS temp path that isn't subject to periodic cleanup. See the config variables doc for `TICK_SERVER_OTQ_CACHE_DIR`.

## 83. Submitted tick timestamp [timestamp] is more than three days outside of current day boundaries and will be skipped

A tick whose timestamp falls outside the loaded day's boundaries produces a warning; if it's three or more days outside, it escalates to an error and the tick is skipped entirely. Common causes: the date passed to the loader doesn't match what's actually in the raw file, the raw file spans a wider time range than the archive's duration, or the timestamp was altered during normalization. Day boundaries are set via the locator's `DAY_BOUNDARY_TZ` and `DAY_BOUNDARY_OFFSET_HHMMSS` (which should match the vendor's stated "cut time" for the daily file — e.g. `DAY_BOUNDARY_TZ=EST5EDT` / `DAY_BOUNDARY_OFFSET_HHMMSS=-060000` for an 18:00 NY-time cutoff); `TICK_SEARCH_MAX_DAY_BOUNDARY_OFFSET_SEC` is also relevant for archives holding more than 24 hours per day. Fix: verify the date/raw file pairing is correct, check for timestamp overrides in normalization, consider a longer archive duration (monthly/yearly/continuous) if a small number of out-of-range ticks is expected, or set `disable_out_of_archive_boundary_error_message` in the format description to suppress the message when out-of-boundary ticks are known and acceptable.

## 84. Error opening file /19100101.tmp/index: No such file or directory

Usually caused by more than one reference data loading process running against the same reference database simultaneously. Fix: ensure only one instance of the reference data loader runs per reference database at a time, and check no other external process is moving/removing files that OneTick created.

## 85. getTZDir : Cannot determine Zoneinfo database path or getLocalTZ : Cannot determine local timezone.

Covers two related timezone-detection errors. First, a Zoneinfo-path error, usually from files having been moved out of the OneTick distribution — fix by restoring the missing files or reinstalling. Second, a local-timezone detection failure, which can stem from the same distribution-integrity issue, a missing/corrupted `tzres.dll`, or a misconfigured `WINDOWS_TZ_MAPPING_FILE` parameter — fix by reinstalling/restoring files, setting `LOCAL_TIMEZONE` in the main config (or the `TZ` environment variable), and/or correcting `WINDOWS_TZ_MAPPING_FILE` to point at `<ONE_TICK_INSTALL>/one_market_data/one_tick/config/windows_tz_mapping.dat`. 

## 86. libtcc1.a not found/ Too many open files

When `JOIN_WITH_QUERY` passes tick-dependent parameters into an inner query using `PER_TICK_SCRIPT`, the default PTS compiler (tcc) recompiles code per tick — which can exceed the code cache size (`PERF.PER_TICK_SCRIPT.CODE_CACHE_MAX_ENTRIES`, default 1000) and cascade into a "too many open files" error. The tcc compiler issue itself was fixed in builds from 2020-04-06 onward. Fix: upgrade OneTick. Workarounds if upgrading isn't immediate: set `PER_TICK_SCRIPT.TMP_SCRIPT_COMPILATION_DIR` to a writable temp path and switch `PER_TICK_SCRIPT.DEFAULT_COMPILER` to `clang` or `gcc`; and/or raise `PERF.PER_TICK_SCRIPT.CODE_CACHE_MAX_ENTRIES` to address the open-files symptom specifically.

## 87. Cannot stat file or directory "some/local/path/to/REF_DATA/1/delta": No such file or directory

A reference data loader bug tied to the `SUPPORT_DELTAS` locator parameter (ref_db with SUPPORT_DELTAS could throw this error sporadically), fixed in a subsequent tick server build. Fix: upgrade the tick server to a version containing the fix. See the locator variables docs for `SUPPORT_DELTAS`.

## 88. Cannot obtain EP list. ERROR: File openssl_encryption.cpp line 274: SSL library error in SSL_connect: sslv3

A client/server SSL compatibility break when encryption is enabled: an older client build fails to connect to a newer tick server (e.g. a BUILD_update2_20191112120000 client against a Feb 2020 server build). Fixed starting BUILD_update4_20200420120000. Fix: upgrade the client to that build or newer.

## 89. A given field has different types in the tick descriptors (Python API / R API)

Comes up running a query via Python or R API when a field appears with different data types across tick descriptors, which isn't allowed. One common cause: `TABLE` EP auto-assigning a type without an explicit definition, which can end up differing from the type actually defined in the DB's tick descriptor. Fix: use `SHOW_TICK_DESCRIPTOR` to identify which fields have inconsistent types, then use `TABLE` EP to explicitly pin down the correct type for that field.

## 90. OneTick database for [date] has version number [version number]. The highest version supported by this build is

A database loaded by a newer OneTick version than what the current tick server build supports. Fix options: upgrade the tick server to match (or exceed) the loader's version; or, as a workaround, reload the archive with the `ARCHIVE_DB_VERSION` locator property, which lets a newer-version loader write archives at an older version; alternatively, revert the loader itself to the older version and reload. The article notes a recommended overall upgrade order for OneTick components: client applications, then tick server, then loaders, then collectors. See the locator variables docs for `ARCHIVE_DB_VERSION`.

## 91. Query exceeds per-query limit

OneTick can cap how much memory a single query is allowed to consume, to protect the tick server from runaway queries. This can be set globally via `PERF.MAX_ALLOCATION_PER_QUERY` in `one_tick_config.txt` (e.g. capping at 25MB), or per-role in the access control file's `<resources>` section (allowing different limits for different roles, e.g. Admin vs. Guest). The article cautions against loosening this on production tick servers, though it's reasonable to raise it for dev/test purposes. Fix: either raise the relevant memory limit, or review and optimize the query so it doesn't need as much memory. See the Installation & Administration Guide's Access Control File section for the resource-limit syntax.

## 92. Unsupported version of mmap database

Logged by the memory loader when the memory-mapped database's version isn't supported by the current loader — commonly from a OneTick build upgrade leaving behind a memory-mapped DB from the prior version, or from corruption. Fix: fresh start the memory loader — stop it, delete the shmem directory, then start it — especially after any build upgrade.

## 93. Multiple tick descriptors were submitted for a security

Within a single archive day, a symbol can only have one tick schema; if a later tick descriptor arrives with a schema that can't be cast into the first one seen (e.g. an incompatible type change on the same field, like string vs. integer), this error results. Builds after 2021-07-17 improved the accompanying warning to actually show the schema differences — noting fields dropped, fields cast to a different type, or fields that were reordered. Normal (compatible) schema changes mid-day get auto-cast rather than erroring, governed by the locator's `ARCHIVE_SCHEMA_CHANGE_DIRECTION` parameter: `NEW_TO_OLD` (default) fixes the first descriptor seen and casts everything after it to match, while `OLD_TO_NEW` re-casts previously loaded ticks to match each new descriptor as it arrives. Fix: apply tick descriptor changes at the start of the day, before the loader runs, to avoid incompatible mid-day schema changes. See the locator variables docs for `ARCHIVE_SCHEMA_CHANGE_DIRECTION` and the database structure docs for background.

## 94. EMRS Setup for Securities with Special EID4

For bonds and similar securities lacking valid EIDs, an entitlements-check failure results because EMRS depends on non-zero EID values, and these instruments only carry `FEED_EID4` (third-party pricing entitlements) rather than the usual exchange-pricing EID. Since BPS users are entitled by default for `FEED_EID4`, sending it for checking causes an unnecessary failure. Fix: configure tick-type-to-data-level mapping (via `TICK_TYPE_TO_DATA_LEVEL_MAP_FILE`) so bonds map to level 4/`FEED_EID4`, enable `ALLOW_NON_BPS_USER` for non-BPS users, and if the client lacks reference-data entitlement causing FEED_EID checks to fail, request Bloomberg lift that restriction (reference data usage here is minimal). An `EIDS_TO_ALLOW` option was also added to the EMRS adapter (from build initial_20200712120000) to specify EIDs that should bypass EMRS server checking entirely. See the Entitlements docs' EMRS Entitlement Module section.

## 95. Error when looking for a directory that holds external corrections both for archives and for a memory database

Produced by the memory loader when the database's archive location isn't configured to cover the date the loader is running for (i.e. the archive location's end time is earlier than the loader's run date). Fix: extend the archive location's end time in the locator to cover the current/future run dates. The article includes an example locator snippet showing an `end_time` set for a database, illustrating that a loader run past that end date triggers the error while a run before it doesn't.

## 96. User logged in under username

Logged when the username supplied for tick server authorization/logging doesn't match the OS account actually running the client application. Handling is configured via `AUTH.USERNAME_OVERRIDE_HANDLING`: `LOG` (default, just logs it), `THROW_EXCEPTION` (stops the query), or `ALLOW` (no logging/action) — and specific users can be permitted to override via `AUTH.USERS_ALLOWED_TO_CHANGE_USERNAME`. If username override is intentional, an exclude pattern can suppress it from log monitor notifications without disabling logging entirely. Note: the underlying `-username` argument / `connect()` API method for overriding the username is explicitly called out as obsolete and a security risk — the article recommends password-based authentication via `set_username_for_authentication()` and `set_password()` instead. See the config variables docs for `AUTH.USERNAME_OVERRIDE_HANDLING` and the log monitor docs for exclusion patterns.

## 97. It is not, currently, supported for a partitioned database to have multiple partitions with both remote and local components. Problem occurred while processing partitioned db symbol _SYMBOL_NAME.

A virtual database's underlying component databases having partitions that mix remote (`access_method="socket"`) and local (`access_method="file"`) locations isn't supported when a query spans a time range across those partitions. Fix: create separate virtual database time-interval entries per underlying physical DB location interval, rather than one entry spanning mixed-access partitions.

## 98. max read size for archive was exceeded

A hardcoded read-size limit (200,000,000) bug present only in builds from BUILD_initial_20200130120000 up to (not including) 20200712_update2 — releases 1.19 and 1.20 don't have it. Distinct from the separate access-control error about a user exceeding their `ARCHIVE_BYTES_READ` resource quota, which is a different, intentional limit. Fix: upgrade to a build outside that affected range.


## 99. RFA exception severity:Error class:IncorrectAPIUsage type:InvalidUsageException status: (state:1 code:1 text:Data decoding failed in DataBuffer::getTime(); Reason: RSSL_RET_INCOMPLETE_DATA

A version mismatch between the RFA API and OneTick's RFA OMM collector binaries — commonly, RFA8's high-resolution timestamps sent by TREP aren't understood by older RFA versions on the collector side. Fix: align RFA API versions on both TREP and OneTick sides; check the RFA OMM collector's documentation for the supported/compatible version list.

## 100. Data locations were not configured for database X

Means the database isn't configured on the tick server or raw data server side. Fix: add the missing database definition on the server. For setups where the loader/tick-server and RDS sides use different names for what's logically the same database (e.g. `PERF_STATS_REMOTE` on the loader side vs `PERF_STATS` on RDS), the client-side locator's `db_name_on_server` property on the mount location can reconcile the naming difference instead of requiring identical names everywhere. See the raw data configuration docs for more examples.

## 101. Error in inDL(x, as.logical(local), as.logical(now), ...) : unable to load shared object 'C:/one_market_data/one_tick/bin/R_OneTickQuery.dll':LoadLibrary failure: The specified module could not be found.

Occurs trying to `dyn.load()` `R_OneTickQuery.dll` into R — usually because the OneTick `bin` directory isn't in the `PATH` environment variable. Fix: add `<ONETICK_INSTALL_DIR>/one_market_data/one_tick/bin` to `PATH`. See the R OneTick query docs' usage section.

## 102. "Insufficient number of bytes read" error when reading from S3

Network issues against an S3-backed archive can produce timeouts and read errors after repeated failed attempts. Fix: raise `AMAZON_S3.UNSUCCESSFUL_REQUEST_RETRIES_COUNT` in the main config to a larger value so the system keeps retrying instead of failing after the first attempt (available since build initial_20200420120000).

## 103. The OTQ file version supported by this release is 1.0 but the file opened has version 2.0

Appears when opening a QueryDesigner-saved otq file (version 2.0) in OneTickDisplay, which only fully supports version 1.0 — certain per-query properties like start/end expressions, apply-times-daily, or CEP flags may not carry over correctly. Recommendation: run QueryDesigner-created queries from QueryDesigner itself to guarantee properties are applied as intended; if OneTickDisplay must be used, double-check the query properties manually since some QueryDesigner-specific settings aren't supported there.

## 104. Thread [thread ID]:User [username] has consumed [value] units of resource MEMORY in thread [thread ID]. Maximum allowed units for that user is [value]

A user's historical query exceeded the memory allowance set via `PERF.MAX_ALLOCATION_PER_QUERY` and/or the access control file's `per_query_limit`/`per_user_limit` for the MEMORY resource, aborting the query. Fixes: raise the relevant limit (carefully, tested in a dev environment first), or optimize the query itself — e.g. using symbol batching (setting a finite batch size instead of the default unbounded 0) so fewer symbols are processed simultaneously, since querying many symbols at once speeds things up in general but can spike per-symbol memory usage if too many run concurrently. See the Query Performance Tuning EP guide, the Installation & Administration Guide's Resources section, and the config variables doc for `PERF.MAX_ALLOCATION_PER_QUERY`.

## 105. Some symbols do not have database specified while no database is configured to be a default database.

A symbol referenced without a database name prefix falls back to whatever default DB is configured; if no default DB is set in the locator, this error results. Also seen with `TRY_CATCH` EP and no default DB configured — fixed in builds from BUILD_initial_20201013120000 onward. Fix: either ensure symbols include their DB name explicitly, or mark one DB definition with `IS_DEFAULT="true"` in the locator so unqualified symbols resolve there.

## 106. HTTP Status 408 - Request Timeout

Seen in Web Dashboard when a login form is left open longer than the session timeout — per the servlet container's authentication handling, the original request context is preserved for a successful login redirect, but once the session times out, that redirect fails with a 408. Fix: increase `<session-timeout>` in Tomcat's `web.xml` (default 30 minutes); the article notes setting it to `-1` (never expire) works but isn't recommended since it removes the incentive/mechanism for users to log out, adding server load.

## 107. Neither ENCRYPTION.SERVER_CERTIFICATE_FILE (for server) nor ENCRYPTION.TRUSTED_CERTIFICATES_FILE (for client) configuration parameters are set, and ALLOW_NO_CERTIFICATE configuration parameter is not set.

Since BUILD_20190530120000, authentication must be protected by encryption, and encryption without certificates is only allowed if `ALLOW_NO_CERTIFICATE` is explicitly set to true on both sides — this error means neither a proper certificate setup nor that override is configured. Fix: either configure certificates properly (`ENCRYPTION.SERVER_CERTIFICATE_FILE` on the server, kept private, paired with `ENCRYPTION.TRUSTED_CERTIFICATES_FILE` on the client, which can be shared), or set `ENCRYPTION_TYPE="openssl"` and `ALLOW_NO_CERTIFICATE=true` on both client and server if certificates aren't being used. See the Encryption docs for setup details, and KB-449 for an example OT cloud configuration.

## 108. SSL library error in SSL_accept : no shared cipher

A client SSL handshake failure paired with a server-side "no shared cipher" error, usually from either a large client/server version gap with encryption enabled (e.g. a 2018-era client against a 2020-era server), or an incorrect/missing certificate configuration (`ENCRYPTION.SERVER_CERTIFICATE_FILE` on the server, `ENCRYPTION.TRUSTED_CERTIFICATES_FILE` on the client — with `ALLOW_NO_CERTIFICATE=true` needed on both sides as the only alternative). Fix: upgrade the client build, and/or correct the certificate-related config parameters. Note that since BUILD_20190530120000, encryption is mandatory wherever authentication is enabled. See the Encryption docs for details.

## 109. Symbol names retrieved from the database are not sorted

Occurs querying an archive whose symbols file is missing, often because the database was created by an old loader that needs updating via `symbols_file_creator.exe`. Fix: confirm the symbols file is actually missing from the archive directory; if the data was copied from elsewhere, check whether the symbols file exists at the source and copy it over; if it's genuinely unavailable, reload the data from the raw source.

## 110. Invalid eval expression syntax: multiple opening parenthesis found

Happens when an otq filename containing parentheses (e.g. `demo (1).otq`) is referenced inside `eval()` without quoting. Fix: wrap the filename in single or double quotes when passing it into the eval expression.

## 111. ImportError: .../one_market_data/one_tick/bin/_pyomd_27m.so: undefined symbol: PyUnicodeUCS2_Decode

Seen running Python 2.7 examples against OneTick builds older than BUILD_20180621192250. Root cause: Linux Python 2.x needs to be built with `--enable-unicode=ucs2` for this to work, and a related bug (undefined symbol error from Python versions built for 2-byte unicode) was fixed starting with that build. Fix: upgrade to BUILD_20180621192250 or newer. See the Python API docs for background.

## 112. Date &lt;YYYYMMDD&gt;, passed to archive loader, in not valid date for archive_durarion configured for database &lt;DB NAME&gt; for that date

The daily loader, when running for multi-day archives, expects `-datadate` to follow specific conventions based on the archive's duration: `<YYYY>0101` for a yearly archive, `<YYYYMM>01` for a monthly archive, or the start date of the covered range for a continuous archive. This error means the date passed doesn't match those conventions. Fix: pass a date matching the correct convention for the configured `archive_duration`. See the multiday archives docs for details.

## 113. Error renaming directory A to B. Reason: Permission denied

The loader stages data in a `.tmp` folder and then renames it to the final archive folder for that date; this error is thrown if that rename fails. Sometimes caused by active queries holding the archive open — mitigated by enabling `ARCHIVE_DIR_IS_SYMLINK=yes` in the locator, which uses a symbolic-link swap instead of a direct rename. If that then produces a "required privilege is not held by the client" error creating the symlink, the loader's running user needs full control permission over the parent directory (on Windows: Properties → Security → grant Full Control). See the locator variables docs for `ARCHIVE_DIR_IS_SYMLINK`.


