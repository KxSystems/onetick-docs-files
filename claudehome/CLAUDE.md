# OneTick workspace: read this first

Owner: OneTick developer. Work is OneTick queries (`.otq`), dashboards (`.dash`), normconfigs
and KB docs. Keep this file short.

**First run:** if `docs/environment.md` starts with `STATUS: NOT CONFIGURED`, follow `setup/FIRST_RUN.md`
(ask the user for the OneTick install, OMD root (optional, else `ONE_TICK_CONFIG`) and working folder, then run `setup/configure.ps1`) before anything else.

Topic docs live with their skill in `.claude/skills/<name>/references/`;
shared reference in `kb/` (`ep/ otq/ dashboards/`), working queries in `otqs/`, workspace notes in `docs/`. Start with `docs/INDEX.md`.
Official docs (they win over local notes): https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html

## Environment
- OneTick install: `<OT_INSTALL_DIR>\` (bin, `docs\ep_guide\EP\*.htm`, `docs\otqs\*.otq` official examples)
- Run a query:
  `<OT_INSTALL_DIR>/bin/tickdb_query.exe -context <CTX> -otq_file "file.otq::Graph" -readable_time true -separator ,`
  plus optional `-s YYYYMMDDHHMMSS -e ... -timezone <TZ> -otq_params K=V,...` (dashed `-s` fails on this build). Filter noise with `grep -vE 'INFO|GRAPH|EndGraph'`.
- Contexts and databases: `docs/environment.md`. Treat remote/shared contexts with care (context names are usually UPPERCASE).
- Working folder for queries: `<WORK_DIR>\`. Generators and worked examples now live in the skills
  (`otq-build/scripts`, `otq-build/examples`); machine values (install, OMD root, working folder) in `docs/environment.md`.

## Hard rules
1. **Don't guess EP params or DSL syntax.** Read `kb\ep\ep_docs\<EP_NAME>.md`
   (one small file per EP) or the `.htm` spec. Flag anything inferred.
2. `.otq` = INI format (`[Graph]` sections + `[_meta]`), never XML. See `.claude\skills\otq-build\references\OTQ_FORMAT_NOTES.md`.
3. Plain tick types (`TRD`, `NBBO`). Use `DB::TT` only when one symbol reads two DBs.
4. Keep the user's QueryDesigner node layout. Don't regenerate a file over their edits.
5. Lookahead JWAW (big negative `PASS_SOURCE_DELAY_MSEC`) goes **last**, after all quote joins.
6. Never test crash/hang repros (deep nesting, huge PERCENTILE) on a shared server.
7. Retry once on `ERR_00701911EOI0W: Error in recv` before debugging.

## Cheap lookups (don't read big files whole)
- EP exists? → grep the name in `kb\ep\EP_CATALOG.md`
- EP details → `kb\ep\ep_docs\<NAME>.md`; shared params → `kb\ep\ep_docs\_reference\*.md`
- `kb\ep\OneTick_EP_and_Query_Reference.md` is **1.6 MB**: grep `^### <NAME>` and read that range only.
- Normalization / normconfig work → `.claude/skills/onetick-normconfig-builder/references/normalization.md` first.
- Known errors / gotchas → the matching skill (`otq-build`, `onetick-sql-odbc`, `onetick-server-debug`,
  `onetick-normconfig-builder`; map in `docs/lessons.md`), then `.claude\skills\onetick-server-debug\references\onetick_warning_error_troubleshooting.md`.

## After a session
Add new gotchas as one dated bullet to the matching skill's `SKILL.md` (`.claude/skills/<name>/`; data quirks →
`docs/environment.md`); keep skill descriptions one line (they are always loaded). New working recipes to
`.claude/skills/otq-build/references/patterns.md`, and doc locations to `docs/INDEX.md`. New OneTick reference `.md` files go in the matching skill's `references/` (else the matching `kb/` subfolder).
