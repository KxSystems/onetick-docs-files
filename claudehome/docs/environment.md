STATUS: NOT CONFIGURED

# Environment: paths, contexts, databases

Machine-specific values for this workspace. Filled in on first run (see `setup/FIRST_RUN.md`).
Skills and scripts use these values (they held the OT_INSTALL_DIR / OMD_ROOT / WORK_DIR placeholders before setup).

## Install and tools
- OneTick install (OT_INSTALL_DIR): `OT_INSTALL_DIR_VALUE` (the folder that has `bin/tickdb_query.exe`, e.g. `C:/OMD/one_market_data/one_tick`)
- OMD root (OMD_ROOT): `OMD_ROOT_VALUE` (logs: `OMD_ROOT_VALUE/log/`)
- OneTick config file (`ONE_TICK_CONFIG`): `ONE_TICK_CONFIG_VALUE` (if OMD root was not given, this is the `ONE_TICK_CONFIG` environment variable's value)
- Working folder for generated / scratch queries (WORK_DIR): `WORK_DIR_VALUE`
- Run a graph query: `OT_INSTALL_DIR_VALUE/bin/tickdb_query.exe -context <CTX> -otq_file "file.otq::Graph" -readable_time true -timezone America/New_York -separator ,`
- Official example queries: `OT_INSTALL_DIR_VALUE/docs/otqs/`; EP pages: `OT_INSTALL_DIR_VALUE/docs/ep_guide/EP/`

## Contexts
- Local: `LOCAL_CONTEXT_VALUE` (safe for experiments and crash/hang repros)
- Remote / shared: REMOTE_CONTEXTS_VALUE (never run crash/hang repros or very long ranges here)

## Databases
Fill in as you learn them (`SHOW_DB_LIST`, `FIND_DB_SYMBOLS`; examples in `examples/`).

| DB | Context | Notes (tick types, symbol format, date range) |
|---|---|---|
| | | |

## Conventions
- `[_meta]` start/end = `YYYYMMDDHHMMSS000`. Prefer `TZ = America/New_York` over `EST5EDT`.
- CME PRL_FULL `BUY_SELL_FLAG`: 1=BID, 0=ASK (not FIX). Check per DB; other feeds differ.

## Data quirks
Add one dated bullet per quirk found in your data.
