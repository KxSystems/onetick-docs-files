---
name: otq-optimize
description: Reduce memory/time of an existing OneTick .otq (measure_perf per-EP memory, synthetic data, private test env, query_optimizer, rewrite patterns, equivalence check). Use when asked to optimize, profile or shrink a query.
---

# Optimizing an existing `.otq` (memory first, then time)

This skill is the measuring loop. If the `otq-build` skill is installed, load it too (build/edit rules, EP gotchas).
Paths below are relative to this skill folder. Setup and requirements: `README.md`.
Worked example: `references/example_*` (orders + fills in a private `TEST_DB`; steps below show its commands).
On a real production FX analytics query the same method gave 4.2 GB -> 2.1 GB and 143 s -> 62 s, identical output.

## Main rule: fewer fields into aggregations and joins = less memory
Aggregations with GROUP_BY (FIRST/LAST_TICK, HIGH, SUM...) and JOINs keep ticks in memory, often for the
whole query. Each stored tick costs memory for every field it carries. So put a PASSTHROUGH or TABLE with
only the fields used later right before each such node. Nothing else changes: same EPs, same parameters,
same output. If a field is wrongly dropped, the query fails with "field ... doesn't exist", it does not
silently change results; add the field back.
- Check every way a field is read: expressions, JOIN_CRITERIA, JOIN_KEYS, GROUP_BY, TABLE lists, and
  `INPUT_TICK.GET_*_VALUE("name")` calls in scripts. The last is easy to miss.
- A node inserted before a JOIN input must get the old source's `_NAME`, since JOIN matches inputs by name.
- Size of the gain depends on the data shape (rows per key, field widths): measure, don't promise.

## Ground rules
- Never edit the user's file. Write `<name>.memoptN.otq` next to it; keep their layout, paths, `[_meta]`.
  Edit in place with `scripts/otqpatch.py` (INI section editor); never regenerate the file.
- Replaced nodes stay with `NODE_k_COMMENTED_OUT = 1`; every new node gets `_COMMENT = memopt <date>: why`.
- Do the profiling and test-data loading locally, in-process, with a private config (`scripts/make_env.py`;
  `run.sh`/`perf.sh` always use it). Reading real data from a remote or shared context, such as one baseline
  run of the original query, is fine with the user's OK. Never load test data into, or run `measure_perf` or
  other memory/stress runs on, a shared server.
- Every change must give an IDENTICAL result on test data (`scripts/cmp.sh`). If a change alters a
  non-output intermediate (e.g. a string only tested with INSTR), say so to the user.
- Run heavy runs one at a time; a run with the memory interceptor on the full dataset can take hours and
  get killed for low system memory.

## Loop
1. **Read the graph compactly**: `python scripts/dag.py <otq> <Section> [width]` (one line per node:
   name, sources, EP). Note which fields reach the output and how each one is used.
2. **Private env + synthetic data** (when there is no local copy of the real data):
   - `python scripts/make_env.py <work_dir> <spec.json>`: locator + config (only the license lines are copied
     from the user's `ONE_TICK_CONFIG`; `DUMP_PERF_METRICS=ON`) + ACL + `load_data.otq`
     (CSV_FILE_LISTING -> ADD_FIELDS -> WRITE_TO_ONETICK_DB). Spec format: `references/example_tables.json`.
   - Generator (`references/example_gen_data.py` is a template): keep the real join keys consistent across
     tick types (parent ids, leg ids, names), realistic cardinalities and status sequences; take symbols from
     the query's bindings. Ask the user for field widths and counts; don't guess production values.
   - Load: `W=<work_dir> bash scripts/run.sh load_data.otq load_<TT> load_<TT>` per tick type.
   - Test copy: `python scripts/make_test.py <in.otq> <test.otq> <YYYYMMDD> [--tz GMT] [--replace OLD=NEW]
     [--security SECTION=DB::SYM]` (`[_meta]` on the test day, server paths -> local files, a symbol for
     graphs measure_perf can't run without one). Check it does not change the output.
3. **Baseline**: `W=<work_dir> bash scripts/run.sh test.otq Graph orig` -> rows, peak MB (FINAL Working Set
   Peak), elapsed. Fast, no per-EP info.
4. **Per-EP profile**: `W=<work_dir> bash scripts/perf.sh test.otq Graph before` (measure_perf under
   `withdll.exe -d:liballocation_interceptors.dll` on Windows; without it the memory columns are empty).
   `-summary_file` is mandatory. ~50x slower: 8-10 symbols or a small dataset suffice, the ranking is the same.
5. **Rank**: `python scripts/perf_rank.py perf_before.txt [perf_after.txt]`. Use `unreleased_memory`
   (memory the EP itself holds) and `max_accumulated_ticks_count`. `peak_allocated_memory` is inherited
   down a chain: it shows where memory flows, not who holds it.
6. **Rewrite the top holders** (patterns below), one step at a time (`references/example_optimize.py`
   has numbered steps so each can be tested alone: `PYTHONPATH=scripts python references/example_optimize.py
   in.otq out.otq 1`), re-run 3, compare with `bash scripts/cmp.sh orig.csv opt.csv`.
6b. **Check data dependence**: savings rarely scale like the rest of the query. Give the generator shape
   knobs (rows per key, updates per key, fan-out) and run small scenarios at the extremes. Express the result
   as "saves X KB per key; what remains scales with Y", so the user can plug in production counts. Extreme
   shapes also surface hidden edge cases (e.g. a 64-char string truncation that only shows with 20+ statuses per key).
7. **Time (optional)**: `query_optimizer.exe -otq_file in.otq -output_file_name out.otq -context DEFAULT`
   fuses chains of simple EPs (ADD_FIELD(S)/UPDATE_FIELD(S)/WHERE_CLAUSE/PASSTHROUGH...) into
   PER_TICK_SCRIPT. No memory effect. Docs: query_optimizer.html in the official docs.
8. **Deliver**: new file, before/after table (peak MB, held MB from perf, elapsed, rows, IDENTICAL), list
   of changes, caveats, what was not changed and why (unknown production schema etc.).

Example run (references, 2026-11-27): 20,000 orders x 4 states + 40,000 fills: peak 593 -> 510 MB, IDENTICAL;
2,000 orders under measure_perf: held 55.2 -> 46.6 MB (JOIN 53.0 -> 44.9, LAST_TICK 2.2 -> 1.7).

## Memory patterns (what held the memory and what fixed it)
- **GROUP_BY(QUERY_NAME=nested graph)** = one graph instance per key (~46 KB/key; 40k keys = 2.15 GB).
  Replace by flat EPs. If the per-key concatenated string is only searched with INSTR, use
  FIRST_TICK(GROUP_BY="key,STATUS") -> CASE bit -> SUM(GROUP_BY=key) -> `long` cast -> BIT_AT.
  Do NOT use ORDER_BY + PER_TICK_SCRIPT if a JOIN follows (`ERR_02667396JWEDE` time order).
- **FIRST_TICK/LAST_TICK/HIGH with GROUP_BY** keep one whole tick per group (whole day when
  BUCKET_TIME=BUCKET_START with no interval): put PASSTHROUGH/TABLE(only fields used later) right before.
  If a downstream TABLE keeps only some `LAST.*`/`FIRST.*` fields, apply the same TABLE before the aggregation.
- **Keyed JOIN without time condition** keeps both inputs for the whole query: narrow both inputs to the
  fields used after the join; wide rows copied through a chain of joins multiply.
- **Inserting a node before a JOIN input**: copy the old source's `_NAME` (JOIN matches by name),
  else `ERR_02293490IEWSO`.
- **JOIN_WITH_AGGREGATED_WINDOW instead of JOIN-to-aggregate**: helps only when the aggregate may be the
  value *so far* (streaming). If the join needs the final whole-bucket value, JWAW needs a lookahead delay
  that buffers the pass side anyway: no gain. A lookahead JWAW goes last, after all other joins.
- Strings auto-sized to 64 bytes: declare `string[N]` where the source width is known (ask; don't guess
  production widths).

## Pitfalls hit
- `SUM` outputs double (BIT_AT -> `ERR_05257847FE1RN`); integer ops need a `long` cast node.
- ADD_FIELDS can't use a field defined in the same node: split nodes.
- CSV_FILE_LISTING: rows must be time-sorted; numeric columns need typed header (`ccypair,double pips`).
- ACL file one tag per line (else `ERR_08301729LIWOA`); WRITE_TO_ONETICK_DB needs write access in it.
- Bash heredocs mangle backslashes in Python written via the shell: write scripts with Write/Edit, use `chr(92)`.
- Timing under the interceptor is meaningless; take time from a plain `run.sh`.
