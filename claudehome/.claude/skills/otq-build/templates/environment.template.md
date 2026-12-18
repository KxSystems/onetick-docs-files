# OneTick environment

<!-- Copy to ~/.claude/onetick/environment.md and fill in. Keep it short: Claude reads it
     at the start of every OneTick task. Never put passwords or tokens here. -->

Last checked: YYYY-MM-DD

## Install and tools
- `<OT_INSTALL_DIR>` (OneTick install): `C:/OMD/one_market_data/one_tick`
- Run a graph query: `<OT_INSTALL_DIR>/bin/tickdb_query.exe -context <CTX> -otq_file "file.otq::Graph" -readable_time true -timezone America/New_York -separator ,`
- Run SQL: `printf "SELECT ...\ngo\n" | <OT_INSTALL_DIR>/bin/omdsql.exe -context <CTX> -exit_after_eval true`
- Python for `onetick.query`: `<path to python.exe>` with `PYTHONPATH=<OT_INSTALL_DIR>/bin;<OT_INSTALL_DIR>/bin/python`
- Working folder for generated queries: `<path>`
- Official example queries: `<OT_INSTALL_DIR>/docs/otqs/`; EP pages: `<OT_INSTALL_DIR>/docs/ep_guide/EP/`

## Contexts
| Context | What | Safe for experiments? |
|---|---|---|
| DEFAULT | local tick server | yes |
| <NAME> | shared / production | **no**: read-only, small time ranges, no repros |

## Databases
| DB | Context(s) | Tick types | Symbol format / notes |
|---|---|---|---|
| DEMO_L1 | DEFAULT | TRD, QTE | sample data from 2003 (A, AA, ...) |

## Conventions
- Default time zone for queries: America/New_York
- (field meanings, flag encodings, entitlement end dates, data quirks ...)
