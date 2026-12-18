# Doc index: what to read for which task

Topic reference `.md` files live in each skill's `.claude\skills\<name>\references\` (moved 2026-11-16);
shared ones (EPs, dashboards, graph-query guide, history) stay in `kb\`.
Official docs (they win over local notes): https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html
Paths below are relative to the workspace root.

| Task | Read | Size |
|---|---|---|
| Build/edit `.otq` | `.claude\skills\otq-build\references\otq_build_guide.md` (pitfalls §5, workflow §6) | small |
| `.otq` file format spec | `.claude\skills\otq-build\references\OTQ_FORMAT_NOTES.md` | 826 lines, read by section |
| Optimize / profile a query (memory, measure_perf, synthetic data) | `.claude\skills\otq-optimize\SKILL.md` + `scripts\` | small |
| Graph query guide (client-facing) | `kb\otq\OTQ_GRAPH_QUERY_GUIDE.md` | 30 KB |
| Splitting the big reference for the MCP server | `kb\otq\splitting.md` | small |
| One EP's parameters | `kb\ep\ep_docs\<EP>.md` (+ subfolders `DB\`, `ML\`, ... and `_reference\`) | tiny |
| Does an EP exist | `kb\ep\EP_CATALOG.md` | small |
| Full EP + example reference | `kb\ep\OneTick_EP_and_Query_Reference.md`: **grep only** (`^### NAME`; A=EPs, B=examples from line ~19754, C=Claude-built from ~30878) | 1.6 MB |
| Catalog of the whole OneTick docs tree | `kb\ep\ONETICK_DOCS_REFERENCE.md` | medium |
| EP retrieval (Postgres/pgvector) setup | `kb\ep\ONETICK_EP_AGENT_SETUP.md` | small |
| SQL in OneTick | `.claude\skills\onetick-sql-odbc\references\OneTick_SQL_Guide.md`, `.claude\skills\onetick-sql-odbc\references\sql_guide.md`, raw doc conversions in `.claude\skills\onetick-sql-odbc\references\sql_docs\` | medium |
| Dashboards (`.dash`) | `kb\dashboards\onetick-dashboard-guide.md` | 42 KB |
| Normconfigs / normalization (all docs, work files, open questions) | `.claude\skills\onetick-normconfig-builder\references\normalization.md` (normconfig guides are in the same folder) | small |
| Errors / troubleshooting | skills `otq-build`, `onetick-sql-odbc`, `onetick-server-debug` (map in `docs\lessons.md`) → `.claude\skills\onetick-server-debug\references\onetick_warning_error_troubleshooting.md` | grows |
| onetick-py (Python API) | `.claude\skills\onetick-server-debug\references\onetick_python_reference.md` | medium |
| Paths, databases, symbols, contexts (first-run setup: `setup\FIRST_RUN.md`) | `docs\environment.md` | small |
| Working query recipes | `.claude\skills\otq-build\references\patterns.md` | small |
| More working queries / dashboards from these sessions (multistage DB health check `MULTISTAGE_2.otq`, huge-trade impact, cancel impact, Bessel dashboards, order-book checks, ...) | `otqs` (92 .otq/.dash) | small |
| Client-facing query examples (one .md per query + cleaned .otq) | `examples\README.md` → `examples\NN_*.md`, `examples\otq\` | small |

Generators that built `kb\` (author-side, not included in this package):
Query generators and worked examples (2026-11-19): `.claude/skills/otq-build/scripts/`, `.claude/skills/otq-build/examples/`; SQL examples: `.claude/skills/onetick-sql-odbc/examples/`.
`generate_ep_docs.py` (writes `kb\ep\ep_docs`), `ep_ingest.py`, `build_onetick_reference_v2.py`.
