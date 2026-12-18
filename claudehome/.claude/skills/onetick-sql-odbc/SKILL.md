---
name: onetick-sql-odbc
description: OneTick SQL (TYPE = SQL sections, omdsql) and the OneTick ODBC driver. Use when writing/debugging OneTick SQL or ODBC/DSN/varstring issues.
---

# OneTick SQL and ODBC

Guides: `references/OneTick_SQL_Guide.md`, `references/sql_guide.md`, raw docs in `references/sql_docs/`.
Working example: `../otq-build/examples/otq/PHANTOM_LIQUIDITY_SQL.otq`.

## SQL inside `.otq` (`TYPE = SQL` section; there is no SQL EP)
- `-- comments` break the SQL when lines continue with `\` (all one line) → "Syntax error, failed to process next clause". Put notes in COMMENT.
- Nested window-function subqueries with `SELECT x.*` fail ("field with name expr1.VALUE is already present") → list columns explicitly at every level.
- SYMBOL_NAME exists only at the level reading the table/OTQ_FILES; outer levels: "Attribute SYMBOL_NAME was not found". Multi-symbol output is merged into ONE stream, so carry `SYMBOL_NAME SYM` up and PARTITION/GROUP BY it.
- Work: LAG / ROW_NUMBER / running SUM OVER (PARTITION BY ...), `{fn DATEDIFF('millisecond', LAG(TIMESTAMP) OVER(...), TIMESTAMP)}`, `HOUR(TIMESTAMP,'America/New_York')` in WHERE, `param_assign()` into OTQ_FILES graphs.
- `time_bucket` has no MONTH: group by `YEAR(TIMESTAMP,'America/New_York'), MONTH(TIMESTAMP,'America/New_York')`.
- No HEAD EP; use `LIMIT n`.

## omdsql
- Batch: `printf "<SELECT ...>\ngo\n" | omdsql.exe -context CLOUDDEV -exit_after_eval true`.
- Long ranges: CLOUDDEV answered 3 months in seconds; a 10y run on CLOUD2 hung >6 min.

## ODBC
- DSN-less: `DRIVER={OneTick ODBC Driver 64 bit};Configuration=...;Context=DEFAULT;`.
- varstring → SQL_VARCHAR (.NET ProviderType 22); fixed string → SQL_CHAR(n). A 1000-char varstring comes back whole but ColumnSize reports 8, so clients sizing buffers from metadata may truncate. No DSN option for strings (odbcsetup.html).
- `ERR_04912492I2VDY Can't process varlen fields via QueryWithCursor` = old rel126last omdodbc.dll (2026-04-10); fixed in BUILD_20260420 (OTDEV-38052/37488), 20260924 works.
- A DSN stores its own driver DLL path in `HKLM\SOFTWARE\ODBC\ODBC.INI\<DSN>\Driver`; repointing ODBCINST.INI doesn't change existing DSNs. Use DSN-less or recreate, and put that build's bin first on PATH so the matching libonetick.dll loads. Check with EnumProcessModules.
- PowerShell: `DataTable.Load(reader)` can fail "Failed to enable constraints" → read with an `ExecuteReader()` loop.
- `OTQ_CHAIN."SHOW_TICK_DESCRIPTOR;TRD"` works over ODBC but returns 0 rows (no error) when the range has no ticks.
