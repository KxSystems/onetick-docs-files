# OneTick knowledge base and query toolkit for Claude Code

A ready-made workspace for building and debugging OneTick queries with an AI assistant.
Unzip it, open the folder in Claude Code, answer [four setup questions](#the-setup-questions), and Claude can build,
run and fix `.otq` graph queries, OneTick SQL, dashboards (`.dash`) and normalization configs
on your own OneTick installation.

Everything here is plain text (Markdown, INI-format `.otq`, small scripts). People can read it
too: the examples and the EP reference work without Claude.

## What is in the zip

| Part | What it gives you |
|---|---|
| **`CLAUDE.md`** | Rules Claude reads at the start of every session: how to run a query, where to look things up, hard rules learned the hard way. |
| **Skills** (`.claude/skills/`) | Five task guides Claude loads when the task matches. Each has a `SKILL.md` (gotchas, dated) and `references/` (guides, cheat sheets). See the table below. |
| **EP reference** (`kb/ep/`) | All Event Processors: `EP_CATALOG.md` (one line each) and `ep_docs/<EP>.md` (one small file per EP), so Claude reads exact parameters instead of guessing. |
| **Guides** (`kb/otq/`, `kb/dashboards/`) | Graph-query guide, query-splitting notes, dashboard guide. |
| **Worked examples** (`examples/`) | About 30 explained queries (discovery, filtering, bars, VWAP, as-of joins, order books, CEP, SQL vs graph). Each `.md` explains the graph node by node; the runnable files are in `examples/otq/`. Start with `examples/README.md`. |
| **Working queries** (`otqs/`) | 92 `.otq` / `.dash` files built and run in real sessions, copied as-is. Recipes behind them: `.claude/skills/otq-build/references/patterns.md`. |
| **Setup** (`setup/`) | First-run script that fills in your paths. |
| **Notes** (`docs/`) | `INDEX.md` (where each topic lives), `lessons.md` (which skill holds which gotchas), `environment.md` (your paths, contexts and databases; empty until setup). |

### Skills

| Skill | Use it for |
|---|---|
| `otq-build` | Building, editing, running and debugging `.otq` graph queries: EPs, joins, order books, aggregations, `tickdb_query`. Holds the `.otq` format spec and most query gotchas. |
| `otq-optimize` | Cutting memory/time of an existing `.otq`: per-EP `measure_perf`, a private test environment with synthetic data, rewrites, identical-output check. See its `README.md`. |
| `onetick-sql-odbc` | OneTick SQL (`TYPE = SQL` sections, `omdsql`) and the ODBC driver. |
| `onetick-normconfig-builder` | Normalization configs (normconfig, exch_config, field dictionary, ascii_loader formats) from a feed spec. |
| `onetick-server-debug` | Server/runtime problems: errors, hangs, CEP, memdb and DB writes, tick-server logs, `one_tick_config`, the `onetick.query` Python API. |

## What is not in the zip

- **Contexts, databases and data.** The examples use demo names (`DEMO_L1`, `US_COMP`, `NASDAQ`,
  `CME_FEED`, ...) and `<CONTEXT>` placeholders. You point them at contexts, databases, symbols,
  tick types and dates that exist on your side.
- **Sample output.** The "Sample output" sections in `examples/` are placeholders; run the query
  (or ask Claude to) to fill them in.
- **OneTick itself, a license, or Claude Code.** See prerequisites.

## Prerequisites

| Need | Why | Check |
|---|---|---|
| **OneTick** installed locally, with a valid license | Claude runs queries with `bin/tickdb_query.exe` and reads the EP pages in `docs/ep_guide/` | `<install>/bin/tickdb_query.exe` exists and runs |
| A **OneTick config** (`one_tick_config.txt`) | Defines your contexts and databases. Setup takes the OMD root folder, or the `ONE_TICK_CONFIG` environment variable | `echo %ONE_TICK_CONFIG%`, or `<OMD root>/client_data/config/one_tick_config.txt` exists |
| At least one **context** you can query (usually `DEFAULT`) | Every query needs `-context` | the `SHOW_DB_LIST` example returns rows |
| **Claude Code** (CLI, desktop app or IDE extension) | Uses `CLAUDE.md` and `.claude/skills/` from this folder | `claude --version` |
| **Windows PowerShell 5.1+** | Runs `setup/configure.ps1` once | `$PSVersionTable.PSVersion` |
| **Python 3** (standard library only) | `.otq` / `.dash` generator scripts in the skills, `otq-optimize` scripts | `python --version` |
| **Git Bash** (comes with Git for Windows) | `.sh` scripts in `otq-optimize` and `onetick-server-debug` | `bash --version` |
| Optional: **OneTick ODBC driver** / `omdsql` | Only for the SQL/ODBC skill | |
| Optional: **`onetick.query`** Python package | Only for Python API work in `onetick-server-debug` | `python -c "import onetick.query"` |

Built and tested on Windows. On Linux the knowledge base, queries and commands are the same
(including `bin/tickdb_query.exe`); only the setup script is PowerShell, so without PowerShell do
the setup step by hand (see `setup/FIRST_RUN.md`).

## Install

1. **Unzip** to a folder of your choice, for example `C:\onetick_claude\`.
   You get one folder, `claudehome\`. That folder is the workspace: open Claude Code *in it*,
   not in its parent, or Claude will not see `CLAUDE.md` and the skills.
2. **Start Claude Code** in that folder:
   ```
   cd C:\onetick_claude\claudehome
   claude
   ```
   (Or open the folder in the desktop app / VS Code.)
3. **Let Claude run first-time setup.** `docs/environment.md` starts with `STATUS: NOT CONFIGURED`,
   so on your first request Claude follows `setup/FIRST_RUN.md` and asks you four questions in one
   message: the OneTick install folder, the OMD root (optional), a working folder, and your contexts.
   Each one is explained in [The setup questions](#the-setup-questions) below; have the answers ready.

   A simple first message is enough: *"Set up this workspace."*

   Claude then runs `setup/configure.ps1`, which writes your values into `docs/environment.md`
   and replaces the `<OT_INSTALL_DIR>`, `<OMD_ROOT>` and `<WORK_DIR>` placeholders in all files.

   To run it yourself instead (from the `claudehome` folder):
   ```
   powershell -ExecutionPolicy Bypass -File setup\configure.ps1 -OtInstallDir "C:/OMD/one_market_data/one_tick" -OmdRoot "C:/OMD" -WorkDir "C:/onetick_work/otq" -LocalContext DEFAULT -RemoteContexts "CTX1,CTX2"
   ```
   Run it once only: after the first run the placeholders are gone. To change paths later, edit
   `docs/environment.md` (and the paths in files) by hand, or start again from the zip.
4. **Check.** Ask Claude to *"run the SHOW_DB_LIST example on my local context"*, or run it yourself:
   ```
   <install>/bin/tickdb_query.exe -context DEFAULT -otq_file "examples/otq/SHOW_DB_LIST.otq::show_db_list_query" -s 20031201000000 -e 20031202000000 -readable_time true -separator ,
   ```
   It lists the databases your context can see (no market data is read, so the dates don't matter).
5. **Describe your data.** Ask Claude to list your databases and fill the **Databases** table in
   `docs/environment.md` (tick types, symbol format, date range). Claude uses that table to pick
   the right DB for later questions. Say which contexts it may query: it asks before querying a
   shared server.

## The setup questions

Claude asks these once, in one message, and suggests defaults. Answer them in one reply, for example:

> 1. `C:/OMD/one_market_data/one_tick`
> 2. `C:/OMD`
> 3. `C:/onetick_work/otq`
> 4. local `DEFAULT`; remote `PROD`, `UAT`

Use forward slashes or backslashes, with or without quotes: the setup script turns them all into
forward slashes. If you don't know an answer, say so: Claude can look for it on your machine
(it asks before reading your config files).

### 1. OneTick install folder (required)

**What it is:** the OneTick software folder, the one that has `bin\tickdb_query.exe` in it.
Typical: `C:/OMD/one_market_data/one_tick`.

**What it is used for:** Claude runs every query with `<install>/bin/tickdb_query.exe`, uses other
tools from `bin/` (such as `measure_perf` for `otq-optimize`), and reads the official EP pages in
`<install>/docs/ep_guide/EP/` and the official example queries in `<install>/docs/otqs/`.
In the files of this workspace it replaces the `<OT_INSTALL_DIR>` placeholder.

**How to find it:** search your disk for `tickdb_query.exe` and take the folder *above* `bin`.
Check: `<install>/bin/tickdb_query.exe` exists. Give the folder, not the `bin` folder or the `.exe`.

### 2. OMD root folder (optional)

**What it is:** the top folder of your OneTick installation's data and settings: the one with
`client_data/config/one_tick_config.txt` and `log/`. Typical: `C:/OMD`.

**What it is used for:** Claude finds your main OneTick config (`one_tick_config.txt`, which
defines your contexts and databases) and the tick-server and client logs in `<OMD root>/log/`
when it debugs an error. It replaces the `<OMD_ROOT>` placeholder.

**If you skip it:** the setup script uses the `ONE_TICK_CONFIG` environment variable instead (the
full path to `one_tick_config.txt`) and works out the OMD root from it. If you give neither,
setup stops with *"Give -OmdRoot or set the ONE_TICK_CONFIG environment variable."*
Check what you have with `echo %ONE_TICK_CONFIG%` (cmd) or `$env:ONE_TICK_CONFIG` (PowerShell).

### 3. Working folder (required)

**What it is:** a folder of your choice where Claude writes the queries it builds for you (`.otq`,
`.dash`), generator scripts, and scratch output such as CSV results. Typical: `C:/onetick_work/otq`.
It is created if it doesn't exist.

**Why a separate folder:** it keeps your queries apart from the workspace, so you can update the
workspace from a newer zip without losing them. Pick a folder you back up, and not one inside
the OneTick install. It replaces the `<WORK_DIR>` placeholder.

### 4. Contexts (optional, but answer it if you can)

**What it is:** a OneTick *context* is a named connection setting (for example `DEFAULT`, `PROD`,
`UAT`) defined in your OneTick configuration. It decides which tick server and which databases a
query reads. Every query runs with `-context <name>`.

- **Local context:** the one on your own machine, usually `DEFAULT`. Claude uses it for tests,
  experiments and anything risky. Default if you don't answer: `DEFAULT`.
- **Remote / shared contexts:** contexts that point at a shared tick server other people use.
  Claude treats them with care: it asks before querying them, keeps time ranges short, and never
  runs crash or hang repros there. Default: none.

**How to find them:** ask your OneTick admin, or let Claude read `one_tick_config.txt` and the
locator/context files it points to (with your OK). Context names are usually UPPERCASE.

### What setup does with your answers

- writes them into `docs/environment.md` and changes its first line to `STATUS: configured <date>`
  (from then on Claude doesn't ask again);
- replaces the `<OT_INSTALL_DIR>`, `<OMD_ROOT>` and `<WORK_DIR>` placeholders in every text file
  of the workspace (skills, scripts, KB, `CLAUDE.md`);
- creates the working folder.

It doesn't touch your OneTick installation, its config files or any database.
The **Databases** table in `docs/environment.md` is not part of these questions: you fill it in
after setup (install step 5).

## Using it

Ask in plain language. Claude picks the skill, looks up the EPs it needs in `kb/ep/`, writes the
`.otq` into your working folder, runs it, and fixes errors. Some starting points:

- *"Build a query with 1-minute OHLCV bars and VWAP for `<DB>::<SYMBOL>` on 2026-11-03."*
- *"Join each trade to the prevailing NBBO quote and flag trades outside the spread."*
- *"This query fails with `ERR_...`: here is the file. Why?"*
- *"Rewrite this graph query in OneTick SQL and check the results match."*
- *"This query uses 20 GB of memory. Make it smaller without changing the output."* (`otq-optimize`)
- *"Write a normconfig for this feed spec."* (attach the spec)
- *"Explain what `examples/otq/...` does, node by node."*

Tips:
- Give the context, database, symbol, tick type and time range (with time zone) when you can.
- `.otq` files you edit in QueryDesigner keep their layout: Claude edits them in place and does
  not regenerate them over your changes.
- Use your local context for experiments. Crash/hang repros and very long time ranges must never
  run on a shared server; `CLAUDE.md` tells Claude the same.
- When the local notes and the official docs disagree, the official docs win:
  https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html

### Running examples without Claude

```
tickdb_query -context <CONTEXT> -otq_file "examples/otq/<FILE>.otq::<GRAPH>" -s 20031201093000 -e 20031201160000 -timezone America/New_York -readable_time true -separator ,
```
- Use `YYYYMMDDHHMMSS` for `-s` / `-e`. Without `-timezone`, times print in the machine's local zone.
- Pass query parameters with `-otq_params NAME=value,...`.
- Queries that call other `.otq` files use relative names: run them from `examples/otq/`, or add
  that folder to `OTQ_FILE_PATH`.
- Example `05` **writes to a database**: point it at a test database first.

## Keeping it growing

The workspace is meant to learn from your sessions. `CLAUDE.md` asks Claude, at the end of a
session, to add new gotchas as one dated bullet to the matching skill's `SKILL.md`, data quirks
to `docs/environment.md`, working recipes to `otq-build/references/patterns.md`, and new doc
locations to `docs/INDEX.md`. You can also just say *"add this to the KB"*.

Keep skill descriptions (the `description:` line at the top of each `SKILL.md`) to one line:
they are loaded into every session.

## Troubleshooting

| Symptom | Fix |
|---|---|
| Claude doesn't follow `CLAUDE.md` or know the skills | Claude Code was started in the wrong folder. Start it inside `claudehome\`. |
| Setup asks again every session | `docs/environment.md` still starts with `STATUS: NOT CONFIGURED`: setup did not finish. Run `setup/configure.ps1` again. |
| `configure.ps1` stops with "Give -OmdRoot or set the ONE_TICK_CONFIG environment variable" | Pass `-OmdRoot`, or set `ONE_TICK_CONFIG` to the full path of `one_tick_config.txt`. |
| `configure.ps1` is blocked by execution policy | Run it with `powershell -ExecutionPolicy Bypass -File ...` as shown. |
| Placeholders like `<OT_INSTALL_DIR>` still appear in files | Setup was not run, or not from the `claudehome` folder. |
| A query returns nothing | The DB, symbol, tick type or time range in it does not exist on your side; check with `SHOW_DB_LIST` / `FIND_DB_SYMBOLS` and adjust. |
| `-s 2026-11-03...` is rejected | Use `-s 20261103093000` (no dashes). |
| `ERR_00701911EOI0W: Error in recv` | Usually transient: retry once before debugging. |
| Other errors | Ask Claude; it checks the skills' gotchas and `onetick-server-debug/references/` first. |

## Layout

```
claudehome/
  CLAUDE.md                 rules Claude reads every session
  README.md                 this file
  setup/                    FIRST_RUN.md, configure.ps1
  docs/                     INDEX.md, lessons.md, environment.md
  .claude/skills/
    otq-build/              SKILL.md, references/ (format spec, build guide, patterns), scripts/, templates/, examples/
    otq-optimize/           README.md, SKILL.md, scripts/, references/ (worked example)
    onetick-sql-odbc/       SKILL.md, references/ (SQL guides, raw SQL docs), examples/
    onetick-normconfig-builder/  SKILL.md, references/ (DSL and data-modeling cheat sheets, normconfig guide)
    onetick-server-debug/   SKILL.md, references/ (errors, warnings, troubleshooting, onetick-py), scripts/
  kb/
    ep/                     EP_CATALOG.md, ep_docs/<EP>.md, OneTick_EP_and_Query_Reference.md (1.6 MB: search, don't read whole)
    otq/                    graph-query guide, splitting notes
    dashboards/             dashboard (.dash) guide
  examples/                 README.md + explained examples; runnable files in otq/
  otqs/                     92 working .otq / .dash files
```
