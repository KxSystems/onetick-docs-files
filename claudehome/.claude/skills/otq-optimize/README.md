# otq-optimize: a Claude Code skill for OneTick query optimization

Cuts the memory (and time) of an existing OneTick `.otq` without changing its output. Claude reads the
graph, builds a private local test environment, measures memory per EP with `measure_perf`, trims the
fields that reach aggregations and joins, and proves the result is identical.

## Install
Copy this folder to either place, then restart Claude Code:
- one project: `<project>/.claude/skills/otq-optimize/`
- all your projects: `~/.claude/skills/otq-optimize/` (Windows: `%USERPROFILE%\.claude\skills\otq-optimize\`)

Then ask, for example: "optimize the memory of `my_query.otq::Graph`". Claude loads the skill by itself.
Optional: the `otq-build` skill (OneTick build rules); this skill works without it.

## Requirements
- OneTick installed locally, with a license. `bin/` must have `tickdb_query`, `measure_perf` and, for
  per-EP memory on Windows, `withdll.exe` and `liballocation_interceptors.dll`.
- Environment variables:
  - `ONE_TICK_CONFIG`: your normal `one_tick_config.txt`. Only its license lines are copied into the
    private test config; nothing else from it is used or changed.
  - `ONE_TICK_INSTALL_DIR`: the folder that has `bin/tickdb_query.exe`, e.g. `C:/OMD/one_market_data/one_tick`.
    Not needed if `tickdb_query` is on `PATH`.
- `bash` (Git Bash on Windows) and Python 3.

## Safety
All profiling and test data stay in a private work folder (its own config, locator, ACL and databases),
run in-process with context `DEFAULT`. Nothing is written to your databases or to a shared server, and your
`.otq` is never edited: results go to `<name>.memoptN.otq`.

## Try it on the example (about a minute)
```
K=<path to this folder>; W=<empty work folder>
python $K/scripts/make_env.py $W $K/references/example_tables.json
python $K/references/example_gen_data.py $W 20000
cd $W
for t in ORD TRD; do W=$W bash $K/scripts/run.sh load_data.otq load_$t load_$t; done
cp $K/references/example_query.otq q.otq
W=$W bash $K/scripts/run.sh q.otq Report orig
PYTHONPATH=$K/scripts python $K/references/example_optimize.py q.otq q.memopt1.otq
W=$W bash $K/scripts/run.sh q.memopt1.otq Report opt
bash $K/scripts/cmp.sh orig.csv opt.csv      # -> IDENTICAL
```
For per-EP memory: `W=$W bash $K/scripts/perf.sh q.otq Report before`, the same for the optimized file
with tag `after`, then `python $K/scripts/perf_rank.py perf_before.txt perf_after.txt`.
Use a small dataset (e.g. 2000 orders) for `perf.sh`; it runs about 50x slower.

## Files
| Path | What |
|---|---|
| `SKILL.md` | Instructions Claude follows: rules, loop, memory patterns, pitfalls |
| `scripts/make_env.py` | Private env: config, locator, ACL, CSV load query, from a table spec |
| `scripts/make_test.py` | Local test copy of a query: test day, local paths, a symbol where needed |
| `scripts/run.sh`, `perf.sh` | Plain run (rows, peak MB, time) and `measure_perf` per-EP profile |
| `scripts/perf_rank.py`, `cmp.sh` | Rank EPs by memory held; check two outputs are identical |
| `scripts/dag.py`, `otqpatch.py` | Read a graph one line per node; edit an `.otq` in place, keeping the layout |
| `references/example_*` | Worked example: table spec, data generator, query, optimization steps |
