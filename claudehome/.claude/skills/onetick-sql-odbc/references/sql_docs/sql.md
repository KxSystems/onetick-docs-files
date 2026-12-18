Documentation Home

Table of contents

Overview

Mapping of the data model

Running OTQ files

Running chain queries

Using omdsql.exe

Querying through ODBC

Example queries

Annotated syntax

JOIN ... USING (...)

Subqueries

WHERE clause conditions

Specifying query start and end times and the symbol date

Specifying the symbols

Non-join conditions

Specifying lookback times

Join conditions

Specifying OTQ parameter values

Specifying query properties

Aggregations

Scalar functions

Window Functions

Order by clause

Limit clause

Offset clause

Union All Clause

Modification operations

Comments

ODBC prepare statement

# Overview

Data in the OneTick database system can be queried using a restricted form of SQL SELECT and EXEC syntax. The queries can be made via the ODBC interface or directly, using a command line tool (omdsql.exe).

The system converts the query to a OneTick RequestGroup object and executes it like any other such object. SQL is just an interface for creating OneTick queries. The underlying query engine is the same.

After a recent upgrade to a faster SQL parser, the legacy parser is still available as a fallback and can be enabled with the SQL.USE_LEGACY_PARSER configuration variable. It is significantly slower and should be used only to work around a suspected parsing regression; report any such issue so the default parser can be fixed.

SQL implementation in OneTick does not attempt to cover the standard SQL features. The intent is to supply enough functionality to inter-operate with other tools (some of which may generate SQL statements that are not necessarily standards-compliant), as well as give an easy alternative way of querying the system. SQL queries can invoke OTQ files and thus benefit from the flexibility of the OneTick query system.

# Mapping of the data model

Since the OneTick database system is not an RDBMS, mapping is required between OneTick concepts and relational database system concepts. In order to establish this mapping, some properties of RDBMS are emulated and some properties of OneTick are hidden. Most importantly, the OneTick schema (tick descriptor) is variable, in other words ticks that belong to the same tick type for the same security can acquire and lose fields over time.

The OneTick database is associated with SQL 'schema'/'owner', although the association with SQL catalogs is also supported -- see syntax notes below.

OneTick tick types generally define the schema of the data, so it is natural to associate them with SQL tables. The data for a given tick type is split into series with potentially varying schema (both across series and across time). To make this compatible with the SQL table concept, all series are assumed to belong to the same table. To distinguish between elements of different series, all data rows are assumed to contain a SYMBOL_NAME field that carries the symbol name and a TICK_TYPE field that carries the tick type. The schema of the table is assumed to be the union of the schemata of all the series (plus the extra fields).

For example, TAQ.TRD represents a table that is the union of all TRD sequences in TAQ database, where each element of a sequence is annotated with the symbol name and tick type.

Note that the 'tick_type' column appears only in the output -- you cannot place conditions on it.

All tables also contain a 'timestamp' field.

The examples help demonstrate the mapping.

For generic recommendations on when to use DB/* EPs, please see Knowledge Base article KB-37.

Some sql queries that require chronological order may fail if the input data is sorted by something other than TIMESTAMP, those include queries requiring MERGE EP or aggregations. This can happen when OTQ files, chain queries or subqueries are used

# Running OTQ files

An important use of the SQL interface is invoking queries saved in OTQ files. It is generally preferable to incorporate query logic in OTQ files and use simple SELECT statements to retrieve the results.

The query contained in the OTQ file is modeled either as a 'view' (and therefore works with SELECT) or a stored procedure (and therefore works with EXEC). This feature allows running OTQ files from other tools if they support data access via ODBC.

Remote query execution can be invoked directly from omdsql.exe, without ODBC, when for instance enumerating the tables in the OneTick database.

OTQ queries are assumed to be 'views' or 'procedures' under schema 'OTQ_FILES.' Their names are resolved relative to the OTQ_FILE_PATH OneTick configuration parameter.

If only the name of the OTQ file is given in the SELECT statement, such as:

select * from OTQ_FILES.my_otq

then the OTQ file should contain only one query. You can, however, identify a specific query in a multi-query OTQ using the scope notation:

select *from OTQ_FILES."mylib/my_otq::first_query"

Note that because we use special characters (slash and colon), the name of the view is quoted.

The procedure syntax with positional parameters is as follows:

[EXEC|CALL] *procedure_name* ['('] [*parameter*,]... [')']

Parameters are numbers, string literals or empty strings (which indicate omitted parameters). The first parameter is always the start time of the query (can be omitted to use the OTQ's saved start time), the second parameter is the end time (which likewise can be omitted). The remaining parameters correspond to the parameters of the OTQ file. Their order is determined by order of declaration within the OTQ file. The order of parameters can be seen by looking at the order of parameters in the GUI's Parameters window (in the query list of the main window). ODBC tools usually first request the procedure prototype and make the parameters visible to the user, so it is easy to specify them in the correct order.

The procedure syntax with named parameters is as follows:

[EXEC|CALL] *procedure_name* ['('] [*parameter_name=parameter_value*,]... [')']

*_START_TIME* and *_END_TIME* can be used to specify query start and end times.

Positional and named parameters cannot be mixed.

*procedure_name* follows the same conventions as the view name.

The following are examples on 'exec' invocations:

**exec OTQ_FILES.my_otq**

**exec OTQ_FILES."my_otq::MY_QUERY" ,,'VALUE'**

**exec OTQ_FILES."my_otq::MY_QUERY" _START_TIME = '2003-12-1 9:30 EST5EDT',FIELD = 'PRICE'**

In the second example, the start and end times of the query are not overridden. The (first) parameter of the query is assigned the value 'VALUE'. NOTE: String literals are assigned to parameters without the surrounding single quotes. If you need to pass the single quotes, you need to add another pair of quotes and escape them:

**exec OTQ_FILES."my_otq::MY_QUERY" ,,'''QUOTED_PARAMETER_VALUE'''**

There are some requirements on the OTQs that can be accessed from SQL. The query in the OTQ should have only one output node. The views, like the tables, are assumed to have symbol_name and timestamp columns. The symbols specified in the symbol_name column are used to override the symbol list in the OTQ. Note that the query result may not contain the symbol_name column. This is different from how real views work. Alternatively, symbol_name can be considered a parameter to a parametric view.

For parametric OTQs the parameter values can be specified via a pseudo-function PARAM_ASSIGN(a, b). The function takes two string literal arguments. The first argument is the name of the parameter, and the second one is the value. See the examples.

The extension can be omitted. If a file is not found with the provided name and the name lacked the ".otq" extension, the latter is appended and the file is searched again. Extensions can only be supplied in double quotes. For example:

**exec OTQ_FILES."my_otq.otq"**

# Running chain queries

Similarly, SELECT statements can be run against a chain query.

Chain queries are assumed to be 'views' under the 'OTQ_CHAIN' schema.

An example query follows:

select * from OTQ_CHAIN."PASSTHROUGH;TRD" where symbol_name = 'DEMO_L1::A' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'

Timestamp and symbol name conditions are mandatory for chain queries. The chain query string should be double quoted. Quote and double quotes used in the query string have to be escaped.

select * from OTQ_CHAIN."PASSTHROUGH,ADD_FIELDS(FIELDS='SYMBOL_NAME=\'A\'');TRD" where symbol_name = 'DEMO_L1::A' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'

# Using omdsql.exe

omdsql.exe is an interactive SQL query evaluation tool. When invoked, it presents you with a prompt (>). You can enter queries at the prompt. Multi-line queries are allowed -- the query lines are concatenated until a command (such as 'go') is entered on a separate line. Here's an example session:

```
> select *> from OTQ_FILES.my_otq> go
```

To clear the command accumulated thus far, enter 'clear' at the prompt. You can limit the number of lines of output by specifying a number after 'go' (e.g., 'go 10'). 'Quit' causes the session to exit.

omdsql.exe converts the SQL query to a OneTick query and executes the latter. Expect that the OneTick graphs obtained from SQL are using the -save_prefix option.

omdsql.exe can be used in batch mode as well. If the -exit_after_eval flag is specified, the program will evaluate the first query fed to it from the standard input and exit. Note that the input given to the program must still include 'go' on a separate line. Using omdsql.exe as a batch tool is generally suboptimal, since it involves considerable preprocessing and translation. Instead, the query should be converted to an OTQ file (see below), which can then be executed as part of a batch process.

By default, the program outputs timestamps as Unix time values. -readable_time interprets the timestamps in the GMT timezone and prints them out as YYYYMMDDhhmmss.

omdsql.exe can save the graphs that are obtained by interpreting the SQL queries. If -save_prefix argument is specified, its value will be used as a prefix for OTQ files that contain the queries entered at the prompt. If the prefix is, for instance, ~/sql_otq, the OTQ files corresponding to the SQL queries will be named ~/sql_otq_1, etc. Only queries that pass the checks and are successfully converted to graphs are saved (note that the execution of the graph itself may still yield an error).

Here's a summary of omdsql.exe options (note that OneTick ODBC driver has similar options, described here):

| Option | Default value | Description |
|---|---|---|
| -context *name* | DEFAULT | The context to use in queries. |
| -user *name* | default | The user name to use in queries. |
| -login *name* | | The username used in authentication. Needs to be set only when the tick server is configured to use authentication that is based on username/password. |
| -password *name* | | Needs to be set when the tick server is configured to use password-based authentication. |
| -symbol_date *YYYYMMDD* | 0 | The symbol date to apply to queries. The symbol date can also be specified via a symbol_date = .... clause in the query. Note that if a non-zero date is specified here, it will be used to fetch the symbols from databases when required (e.g., by a LIKE clause). |
| -parse_only | | If this is specified, the tool will only parse the queries. Not that many of the restrictions we put on SQL queries are checked after parsing, so parsing a query successfully does not guarantee error-free query construction. This option is mostly for internal testing purposes. |
| -exit_after_eval | | If specified, causes the tool to exit after the first evaluation instead of looping waiting for input. This is to run queries in batch mode (by piping query text to omdsql.exe). Note that a 'go' command is still required for the query to be executed. |
| -log_file *value* | empty | If specified, causes all entered queries to be logged to the specified file. |
| -leading_time | | If this is specified, outputs a timestamp as the first value of every tick. By default, only the fields listed in the SELECT clause are output. |
| -display_tz | GMT | The timezone used to output time values (tick timestamps in -readable_time mode and fields that carry times). |
| -readable_time | | Time values are output as YYYYMMDDhhmmss.mmm values in the timezone specified by -display_tz. By default, UNIX timestamps are output. |
| -replace_carets_with_dots | | All carets in SQL object names are replaced with dots. This is necessary to achieve consistency with ODBC driver's behavior, for more details see the ReplaceDotsWithCarretsInSQLObjectNames parameter of the ODBC driver in ODBC Setup). |
| -save_prefix *value* | | Every successfully constructed query is saved in an OTQ file before being executed, named value_1.otq, value_2.otq ... (where value is the value of the option). And corresponding second stage queries, retrieving the symbol sets for the tables will be saved to value_1_symbols1.otq, value_1_symbols2.otq, ..., value_2_symbols1.otq ...1 Once the query is saved as an OTQ file, it is more efficient to execute the OTQ rather than the SQL query. |
| -merge | true | If merge parameter is set to false, omdsql.exe processes each queried symbols independently, regardless of the contents of the SQL query.  If a query is against an OTQ file and the OTQ has concurrency options set, these options will be used to execute the query. The same is true when query concurrency options are configured explicitly in the SQL query or implicitly on a tick server.  If merge parameter is set to true, omdsql usually. merges the data streams of the query into a single stream using a MERGE event processor with the symbols bound to the MERGE.  This ensures that the output  is sorted chronologically across all queried symbols. However, the sorting step adds overhead which can be unnecessary. Also, in this mode, multiple requests (i.e., same query for different symbols) are joined into a single query which reduces or prevents concurrency of the query's execution.  Please note that since binding symbols to a MERGE combines all of the queries into a single query, the _PARAM_START_TIME and _PARAM_END_TIME stage 1 columns (which select different time ranges for each symbol) cannot be used. Since this is now a single query, a single time range must be used. It should be noted, however, that unless COMPATIBILITY.SQL.NO_MERGE_HANDLING_AS_OF_1_24 is set to true, setting merge parameter to true is ignored if SQL query does not have aggregations and window functions without PARTITION BY SYMBOL_NAME, and does not have DISTINCT, LIMIT, OFFSET, ORDER BY, and GROUP BY (other then by symbol_name) clauses in the outer query. |
| -time_clause.allow_ticks_at_end_time | true | Some OneTick queries can return ticks at a timestamp equal to end time. When end time is determined by a condition on 'end_time' these ticks are always propagated to SQL query output. However when the end time is determined by conditions on 'timestamp'(see Specifying query start and end times and the symbol date ), propagation of such ticks depends on the value of this parameter. By default it is set to true, and ticks at end time get propagated. |
| -allow_select_of_missing_fields | false | If enabled, SQL queries will not generate exceptions if any of the selected fields are not present in the schema. |

# Querying through ODBC

The main application of the SQL interface is the ability to channel data from OneTick into ODBC-enabled applications. For example, raw tick data or query result data can be imported into Microsoft Excel using an SQL query over the ODBC interface.

ODBC-enabled applications are quite diverse in their handling of the queries. Some just pass the query to OneTick's ODBC driver, while others attempt to perform initial verification of the queries or transform the queries in quite radical ways. As a rule, the less intrusive the tool is, the better. If the tool has an option to directly pass the query to the driver, it should be used. When this is not possible, the operation of the tool with respect to ODBC can be monitored using the OneTick ODBC driver's logging capabilities (see the description of ODBC_TRACE_FILE config variable in the OneTick Configuration Variables document).

Using the ODBC link to OneTick in specific applications is described in separate documents (see the ODBC Setup document).

# Example queries

Here are some sample queries.

This is the simplest query -- just fetching trade data for a symbol from the sample database (available in the OneTick distribution under examples/data).

select * from DEMO_L1.TRD where symbol_name = 'AA' and start_time = '2003-12-1 9:30 EST5EDT' and end_time = '2003-12-1 16:00 EST5EDT'

In this query, some trade fields are queried for all symbols starting with 'AA':

select PRICE,SIZE from DEMO_L1.TRD where symbol_name like 'AA%' and start_time = '2003-12-1 9:30 EST5EDT' and end_time = '2003-12-1 16:00 EST5EDT'

This query prints out all the trades with the quote valid as of the time of the trade. It uses a LEFT join and SAMETIME_AS_EXISTING functionality (see the annotated syntax).

```
select * from DEMO_L1.TRD t, DEMO_L1.QTE qwhere t.symbol_name = 'AA' and q.symbol_name = 'AA' and sametime_as_existing(t.timestamp, q.timestamp, 0) = TRUE and start_time = '2003-12-1 9:30 EST5EDT' and end_time = '2003-12-1 10:30 EST5EDT'
```

This query simply invokes an OTQ.

select * from OTQ_FILES.my_otq

This query changes the symbols used by the OTQ and the start time.

select * from OTQ_FILES.my_otq where symbol_name = 'DEMO_L1::AA' and start_time = '2003-12-1 13:00 EST5EDT'

This query uses a standard parameterized query std/find_symbols.otq to fetch symbols for the specified database in the specified interval. Note the dummy comparison to 1 - it's redundant but needed to keep the statement syntactically correct since **param_assign** is a function.

select * from OTQ_FILES."std/find_symbols" where param_assign('DB', 'DEMO_L1') = 1 and start_time = '2003-12-1 9:30 EST5EDT' and end_time = '2003-12-1 16:00 EST5EDT'

This query uses ORDER BY construction. Note that by default "order by" sorts in ascending order (asc).

select * from OTQ_FILES.my_otq OTQ where symbol_name = 'DEMO_L1::AA' order by PRICE, OTQ.SIZE desc

This query uses aggregations and HAVING clause:

```
select COUNT(*) as ROWS_COUNT, AVG(PRICE) as AVERAGE_PRICE from OTQ_FILES.DATA group by SIZE having AVG(PRICE) > 10
```

This query uses searched CASE expression in select list and simple case expression in GROUP BY:

```
select CASE WHEN COUNT(PRICE) > 10 THEN MAX(PRICE) ELSE MIN(PRICE) END from OTQ_FILES.pass group by CASE PRICE WHEN 33.25 THEN 2 ELSE 1 END
```

# Annotated syntax

This section presents the annotated syntax of the SELECT statement. Lowercase names are used for non-terminals in the syntax definition.

```
SELECT [DISTINCT] selected_fields
 FROM from_clause
 [ WHERE where_clause ] [GROUP BY group_by_clause] [HAVING conditional_expression] [ORDER BY order_by_clause ] [LIMIT number]
```

A form of SELECT without 'WHERE' is only supported when selecting from OTQs. For other queries, there are mandatory conditions (symbol_name, timestamp).

selected_fields = * | selected_expression[,selected_expression]

selected_expression = table_name.* | expr [AS field_alias]

Constant values, aggregation calls, function calls, escape sequences, arithmetic operators, CASE expressions and semantically correct combinations of these are allowed in expressions. For a complete list of supported functions, see Aggregations and Scalar Functions. When a selected field is the result of an expression that returns a string, the size of the selected field is assumed to be 64 bytes, unless its size is overridden via the DECLARE_STRING_SIZE function, which would be used as the wrapper for the expression.

When using the asterisk character without specifying the tablename, only standalone syntax is supported: "SELECT *,*..." "SELECT *,column_name..." is not allowed.

SELECT DISTINCT * is not supported. DISTINCT requires an explicit list of fields to use as distinct keys; use "SELECT DISTINCT field1, field2, ..." instead.

Because the tick schema is not fixed, the names of table fields are not known in advance. In the presence of several tables the system cannot resolve a field name to the appropriate table. Therefore, if more than one table appears in the FROM clause, all field references must include the table name or table alias that they refer to.

The same field can't be selected twice, unless renamed (that is, "SELECT size as size1, size as size2 ...").

Field names are all converted to uppercase internally, so they can be specified in any case. The field names are usually stored in uppercase by the system.

Fields that contain special characters should be enclosed in double quotes. This is usually needed when querying against an OTQ file, since the output of an OTQ can often have a field named, for instance, "PRICE.VALUE".

The *field_alias* can be enclosed in single or double quotes. Double quotes prevent the alias from being converted to uppercase.

When selecting from a database table, you can specify arbitrary field names. If the field is not present, it will be added with empty values. This is done to avoid errors when a field is present for one symbol but not the other. This relaxed handling is NOT applied when selecting from OTQ files.

The limitation in the character set for the columns can lead to problems when selecting from OTQ files. Most importantly, some event processors generate column names that contain dots. These should be double-quoted.

```
from_clause = table_name | table_name_with_alias | join_clause
table_name_with_alias = table_name [AS] table_aliastable_name = db.tick_type | OTQ_FILES.otq_name | OTQ_CHAIN."chain_string"
```

You can pass symbol names from other symbologies by defining the table as <symbology::>table_name.

If a single table is listed in the FROM clause, an alias is not required. An example table name is TAQ.QTE. Here, 'TAQ' is an SQL schema name associated with a OneTick database. 'QTE' is an SQL table associated with a OneTick tick type.

For better interoperability with other tools, the syntax also allows using the OneTick database as an SQL catalog name (i.e., TAQ..TRD is equivalent to TAQ.TRD). Furthermore, a leading dot is allowed -- .TAQ..TRD and .TAQ.TRD are both acceptable.

Field references can use table names ("TAQ.TRD.price") or aliases. Aliases/table names in field references can be omitted if only one table is present in the *from_clause* ("SELECT price from TAQ.TRD AS t WHERE...").

OTQ files are specified via a reserved schema name 'OTQ_FILES'. Queries involving OTQ files cannot use joins. See Running OTQ files for more about this.

join_clause = join_on_clause | join_plain_clause

Two types of join clauses are supported. The join_on_clause uses the ANSI **JOIN .. ON** syntax. The join_plain_clause uses the more traditional FROM table1, table2 syntax, where the join conditions are defined by the conditions in the WHERE clause.

join_on_clause = table_name_with_alias ([LEFT|INNER] JOIN table_name_with_alias (ON conditions | USING (column [, column]...)))+

Here, conditions are SQL expressions used to join the tables. The USING form is described below.

ON conditions can refer to 'timestamp' fields of the joined tables, in order to bind time sequences. For this purpose, aside from the simple t1.timestamp = t2.timestamp, there are special functions that identify rows (ticks) that are 'simultaneously in effect' in one sense or another. To explain their semantics, we introduce the concept of "*validity interval"* for a tick. This is the [t(i), t(i+1)] time interval, where t(i) is the timestamp of the tick, and t(i+1) is the timestamp of the next tick in the series. Note that it's closed.

SAMETIME(t1.timestamp, t2.timestamp[, bool keep_zero_duration_ticks]) - The function evaluates to TRUE if the validity interval specified via the first argument intersects the validity interval of the second argument. Roughly, the two ticks were in effect at the same time. The optional boolean *keep_zero_duration_ticks* controls whether ticks whose validity interval has zero duration (a tick immediately followed by another tick with the same timestamp) are taken into account.

SAMETIME_AS_EXISTING(t1.timestamp, t2.timestamp, c) - The function evaluates to TRUE if the validity interval specified via the first argument intersects the second argument shifted by constant *c*, AND the start of the first validity interval is greater than or equal to the start of the second validity interval (also shifted, if necessary).

For an example application of the latter, consider joining trades with quotes. We want to see the quote that was in effect when the trade happened (but not vice versa). The join condition would be: "sametime_as_existing(trd.timestamp, qte.timestamp, 0)". If we wanted to slightly "delay" trades relative to quotes, we'd specify a positive shift.

In the latter example, a LEFT join is more appropriate, to allow trades that occurred when no quote was present to still be shown.

A WHERE condition on a field of the right (nullable) table of a LEFT join is applied after the join. Unmatched left rows carry no value for the right table's fields, so such a condition removes them — a LEFT join with a WHERE condition on the right table therefore returns the same rows as an INNER join. To keep the unmatched left rows, do not place conditions on the right table's fields in the WHERE clause.

The syntax of the functions above is unconventional, since the values of timestamps of the current rows aren't sufficient to determine the value of the function. In effect, the functions look at two rows to do this.

These are functions, not custom predicates, so you need to say 'sametime( ... ) = TRUE' in expressions.

Inner joins aren't completely symmetric. The timestamp of the output sequence is taken from the 'left' joined table. Both timestamps become fields in the joined tick.

join_plain_clause = table_name_with_alias (, table_name_with_alias )+

When this syntax is used, the join conditions have to reside in the WHERE clause. In the case of JOIN .. ON syntax, join conditions (i.e., conditions that bind values from more than one table together) aren't allowed in the WHERE clause. All conditions described above for the join_on_clause can reside in the WHERE clause (including SAMETIME functions).

### JOIN ... USING (...)

As an alternative to **JOIN .. ON**, the **USING** form lists columns that must be equal on both sides of the join. Each column must exist in both tables. Join key columns appear in the joined output unprefixed (and only once, even when the SELECT list references them via more than one table alias).

When this syntax is used, the translated query graph passes the listed columns to the join via the JOIN_KEYS parameter, rather than generating equality conditions in the join's criteria expression.

```
select t.PRICE, t.EXCHANGE, q.ASK_PRICE, q.BID_PRICE
 from DEMO_L1.TRD as t JOIN DEMO_L1.QTE as q USING (EXCHANGE)
 where t.symbol_name = 'AA' and q.symbol_name = 'AA'
 and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'
```

Listing SYMBOL_NAME among the USING columns is equivalent to writing t1.symbol_name = t2.symbol_name in an ON clause: it triggers the same symbol-name-equality handling (see Joining tables on symbol_name equality) and lets the user omit per-table symbol conditions when all tables are joined this way.

```
select trd1.price, trd2.price, trd3.price
 from DEMO_L1.TRD as trd1 JOIN DEMO_L1.TRD as trd2 USING (SYMBOL_NAME)
 JOIN DEMO_L1.TRD as trd3 USING (SYMBOL_NAME)
 where start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:30 EST5EDT'
```

USING (SYMBOL_NAME) and USING with a non-symbol key can be combined, in which case the symbol-equality handling and the per-key equality are both applied:

```
select t.PRICE, t.EXCHANGE, q.ASK_PRICE
 from DEMO_L1.TRD as t JOIN DEMO_L1.QTE as q USING (SYMBOL_NAME, EXCHANGE)
 where start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'
```

Because a **JOIN .. USING** join has no ON clause, a condition that references two joined tables (for example sametime_as_existing(...) or a cross-table equality such as t.exchange = q.exchange) may be placed in the WHERE clause when the query uses USING; it is routed to the relevant join's criteria rather than being applied as a residual filter:

```
select t.PRICE, q.ASK_PRICE, q.BID_PRICE
 from DEMO_L1.TRD as t JOIN DEMO_L1.QTE as q USING (EXCHANGE)
 where sametime_as_existing(t.timestamp, q.timestamp, 0) = TRUE
 and t.symbol_name = 'A' and q.symbol_name = 'A'
 and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 10:00 EST5EDT'
```

When all tables are joined on SYMBOL_NAME equality, as shown in the following examples, the user may omit specifying the symbol name for each table separately.

```
select trd1.price, trd2.price, trd3.price from DEMO_L1..TRD as trd1 JOIN DEMO_L1..TRD as trd2 on trd1.symbol_name = trd2.symbol_name JOIN DEMO_L1..TRD as trd3 on trd3.symbol_name = trd1.symbol_name where trd1.symbol_name = 'AA'		and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
```

```
select trd1.price, trd2.price, trd3.price from DEMO_L1..TRD as trd1, DEMO_L1..TRD as trd2, DEMO_L1..TRD as trd3 where trd1.symbol_name = 'AA'		and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'		and trd1.symbol_name = trd2.symbol_name and trd2.symbol_name = trd3.symbol_name
```

If the user specifies the symbol name for more than one table in cases when tables are joined on SYMBOL_NAME equality, the sets of symbols must have a non-empty intersection. The following example is of a query that will not compile due to not having any common symbols between tables

```
select * from DEMO_L1..TRD as trd, DEMO_L1..QTE as qte where trd.symbol_name = 'AA' and qte.symbol_name = 'A'		and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'		and SAMETIME_AS_EXISTING(trd.TIMESTAMP, qte.TIMESTAMP, 0) = TRUE and trd.symbol_name = qte.symbol_name
```

When joining with **OTQ** on SYMBOL_NAME equality, the query in the file must not have bound symbols. Symbol conditions may also be omitted when joining on SYMBOL_NAME with an **OTQ**, and the non-bound symbols from the **OTQ** will be interpreted as the symbol list for that branch.

In the following query example, both the symbol list and the start/end times are taken from the **OTQ** file

```
select * from DEMO_L1.TRD as A join OTQ_FILES."some_otq" as B on A.SYMBOL_NAME = B.SYMBOL_NAME
```

When joining with **chain** queries on SYMBOL_NAME equality, if more than one database is referenced in the query, at least one condition on SYMBOL_NAME must be present for the table representing the **chain** query.

The following examples of joins with **chain** queries are allowed

```
select * from DB1.TT1 as A, DB1.TT2 as B, OTQ_CHAIN."PASSTHROUGH;TT3" as C
 where A.SYMBOL_NAME = B.SYMBOL_NAME and B.SYMBOL_NAME = C.SYMBOL_NAME
 and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'
 and A.SYMBOL_NAME = 'A'

select * from DB1.TT1 as A, DB2.TT2 as B, OTQ_CHAIN."PASSTHROUGH;TT3" as C
 where A.SYMBOL_NAME = B.SYMBOL_NAME and B.SYMBOL_NAME = C.SYMBOL_NAME
 and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'
 and C.SYMBOL_NAME = 'DB1::A'
```

While the following query isn't allowed, because the Database for table **C** is ambiguous

```
select * from DB1.TT1 as A, DB2.TT2 as B, OTQ_CHAIN."PASSTHROUGH;TT3" as C
 where A.SYMBOL_NAME = B.SYMBOL_NAME and B.SYMBOL_NAME = C.SYMBOL_NAME
 and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:31 EST5EDT'
 and B.SYMBOL_NAME = 'A'
```

If more than one **OTQ** is present in the query, and no time condition is explicitly specified, it is taken from the **OTQ** which appears earliest in the query.

The ORDER BY syntax is as following:

```
order_by_clause = column_identifier [ASC | DESC] (, identifier [ASC | DESC] )*column_identifier = column_name |alias.column_name | table_name.column_name | case_expr
```

## Subqueries

Subqueries are currently allowed only in from and symbol_name in cases. The subquery must be in parentheses and can be followed by an alias. Here is an example:

```
select * from (select * from DEMO_L1..TRD) as A where start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:35 EST5EDT' and symbol_name = 'AA'
```

The where clause can be omitted in all of the queries if the most inner query is an OTQ query:

```
select * from (select * from OTQ_FILES.pass_bound) as A
```

If it is not an OTQ query, at least one where clause is necessary to provide the symbol and time conditions. It can be specified in any of the subqueries or in the outer query.

The times conditions are intersected. Only one start condition and one end time condition is allowed, but they can be specified in different where clauses. For example:

```
select * from (select * from DEMO_L1..TRD as t where t.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT') as B where end_time = '2003-12-01 9:35 EST5EDT'
```

Column names can be prefixed with the subquery aliases. Any of the aliases can be omitted.
 E.g., for the following query:

```
select A.B.trd.price, B.qte.ask_price, A.qte.bid_price, trd.exchange, trd.cond from (select * from (select * from DEMO_L1..TRD as trd, DEMO_L1..QTE qte where trd.symbol_name like 'A%' and qte.symbol_name = 'A' and sametime_as_existing(trd.timestamp, qte.timestamp,0) = TRUE and trd.exchange = qte.exchange and start_time = '2003-12-01 9:30 EST5EDT') as B) as A where end_time = '2003-12-01 10:00 EST5EDT' and A.B.trd.symbol_name = 'A'
```

all A.B.trd.price, B.qte.ask_price, A.qte.bid_price and trd.exchange are valid names; but B.A.trd.price is invalid.

Only one symbol_date condition is allowed and only one value of a query property can be provided. Therefore, the following **is incorrect**:

```
select * from (select * from DEMO_L1..TRD WHERE assign_query_property('tz', 'GMT') = 1) as A WHERE assign_query_property('tz', 'EST5EDT') = 1
```

as multiple values were specified for the timezone property.

Selecting SYMBOL_NAME field inside a subquery which has an aggregation but no GROUP BY clause is not allowed

### Joining with subqueries

Joins with subqueries are allowed if all branches have symbols, either through explicitly defined conditions on SYMBOL_NAME, like in

```
select * from DEMO_L1.TRD as trd, (select * from DEMO_L1.QTE where symbol_name = 'AA') as qte
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
 and sametime_as_existing(trd.timestamp,qte.timestamp,0) = TRUE
```

Or if all tables are joined on SYMBOL_NAME equality and there is at least one SYMBOL_NAME condition, like in

```
select * from DEMO_L1.TRD as trd, (select * from DEMO_L1.QTE) as qte
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
 and qte.symbol_name = trd.symbol_name

select * from DEMO_L1.TRD as trd join (select * from DEMO_L1.QTE) as qte on qte.symbol_name = trd.symbol_name
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
```

To join with a subquery on SYMBOL_NAME equality, the subquery MUST produce a SYMBOL_NAME column

```
select * from DEMO_L1.TRD as trd, (select SYMBOL_NAME, AVG(BID_PRICE) from DEMO_L1.QTE group by SYMBOL_NAME) as qte
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
 and qte.symbol_name = trd.symbol_name
```

is allowed, while

```
select * from DEMO_L1.TRD as trd, (select AVG(BID_PRICE) from DEMO_L1.QTE) as qte
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
 and qte.symbol_name = trd.symbol_name
```

is not allowed.

Any ORDER BY clause inside a subquery part of a join will be ignored. ORDER BY clauses on the level of the join or above will apply as usual.
For example : The first query will produce ticks in the same order as if ORDER BY wasn't present, while the second will have the order reversed.

```
select *
 from DEMO_L1.TRD as trd, (select * from DEMO_L1.QTE where symbol_name = 'AA' order by timestamp desc) as qte
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
 and sametime_as_existing(trd.timestamp,qte.timestamp,0) = TRUE

select *
 from DEMO_L1.TRD as trd, (select * from DEMO_L1.QTE where symbol_name = 'AA') as qte
 where trd.symbol_name = 'AA' and start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
 and sametime_as_existing(trd.timestamp,qte.timestamp,0) = TRUE order by timestamp desc
```

Joining with subqueries that contain subqueries is allowed.

```
select * from
(
	select * from (select PRICE from DEMO_L1.TRD where symbol_name = 'AA') as t1, (select SIZE from DEMO_L1.TRD where symbol_name = 'AA') as t2
	where sametime(t1.timestamp, t2.timestamp) = TRUE
) as trd join (select BID_PRICE from DEMO_L1.QTE where symbol_name = 'AA') as qte on sametime_as_existing(trd.timestamp,qte.timestamp,0) = TRUE where start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'

select * from
 (
 select * from (select SYMBOL_NAME, PRICE from DEMO_L1.TRD) as t1, (select SYMBOL_NAME, SIZE from DEMO_L1.TRD) as t2
 where t1.symbol_name = t2.symbol_name
 ) as trd join (select SYMBOL_NAME, BID_PRICE from DEMO_L1.QTE) as qte on trd.symbol_name = qte.symbol_name
where start_time = '2003-12-01 9:30 EST5EDT' and end_time = '2003-12-01 9:30:26 EST5EDT'
and trd.t1.symbol_name = 'AA'
go
```

If specifying a SYMBOL_NAME condition on a subquery, it MUST NOT contain more than one table.

# WHERE clause conditions

The expressions in the 'WHERE' clause have several functions:

1. Specifying/overriding the start and end times of the query and the symbol date.
2. Specifying/overriding the symbols to be selected from each table.
3. Specifying non-join conditions.
4. Specifying lookback times for tables.
5. Specifying join conditions for queries that use join_plain_clause.
6. Specifying OTQ parameter values.

These functions are discussed separately below. Before proceeding, note that in Boolean expressions, the NOT operator is always implicitly pushed inward to the atomic relations. This means that NOT (a OR b) is interpreted as NOT a AND NOT b. Restrictions on the allowed expressions mentioned in the following sections apply to these converted expressions.

Tools often preprocess queries sent through them to the ODBC driver. Some of them complain about unknown functions like SAMETIME. To make this work, OneTick SQL had to have a workaround. Instead of saying SAMETIME(T.TIMESTAMP, Q.TIMESTAMP) = TRUE, you can say 'omd_pass: SAMETIME(T.TIMESTAMP, Q.TIMESTAMP) = TRUE' != '' (empty literal). The literals that start with 'omd_pass: ' are processed specially -- the single quotes, omd_pass and != '' parts are stripped and the clause inside is used instead. The " != '' " part is to preserve syntax correctness.

## Specifying query start and end times and the symbol date

Every OneTick query must have 'start' and 'end' times defined. In SQL queries, the start and end times are sometimes implicitly defined, as when selecting from an OTQ file. When there are no implicit start and end times or when the user needs to override them, 'start_time' and 'end_time' conditions are added to the 'where' clause. Other time conditions can be specified using 'timestamp' field, the following operators are supported: "timestamp >= *time*", "timestamp < *time*", "timestamp IN (*time1, time2, ...*)". By OR-ing and AND-ing these conditions a set of time ranges is constructed. If 'start_time' or 'end_time' conditions are not set, start time is defined as the smallest start point and end time as the largest end point of these ranges. Table qualification is not needed for these fields, since the start and end times apply to the whole query (although qualifying the fields will not break the query). The conditions must be AND-ed with all other conditions, so as to apply to everything else.

Queries containing an otq chain starting with EPs that don't require query start/end times to fall into the time range for the queried database are exempt from requiring a time condition in the SQL query.

A database can also be configured to permit queries without any time condition by setting the ALLOW_FULL_TIME_RANGE locator variable to *yes*. This variable is *no* by default; when set to *yes*, SQL queries may be issued against the database without start/end time or timestamp conditions, in which case the query runs over the full time range of the database.

The time value used in these conditions must be a literal or timestamp escape sequence. Time literals are in the SQL's 'YYYY-MM-DD hh:mm[:ss] [TZ]' or 'YYYY-MM-DD hh:mm:ss.f [TZ]'(only 9 digits are allowed after decimal point) formats, 'YYYYMMDDHHmmss.[nanoseconds](trailing zeros can be omitted)' OR in the form of OneTick constant time expressions. The SQL/ODBC timestamp escape sequence has the following syntax: {ts 'yyyy-mm-dd h:mm:ss[.f…]'} . Milliseconds/nanoseconds part is optional and only the first 9 most significant digits are considered. The rest of the digits are ignored. If the time zone is NOT specified, then the time is assumed to be in the client's local time zone. Dates after 22000101, will be adjusted to 22000101.

Examples:

WHERE start_time = '2003-12-01 9:30:00' AND end_time = 'PARSE_TIME(''%Y-%m-%d %H:%M'', ''2003-12-1 10:00'', ''GMT'')'

WHERE start_time = '2003-12-01 9:30:00' AND end_time = 'PARSE_TIME(''%Y-%m-%d %H:%M'', ''2003-12-1 10:00'', ''GMT'')' and timestamp in ({ts '2003-12-01 9:32:00'})

select * from CUS::NYSE_TAQ.TRD where symbol_name = '00846U101' and start_time = '2019-05-28 15:00 EST5EDT' and end_time = '2019-05-28 16:00 EST5EDT' and symbol_date= 20190528

Note the need for escaping the single quotes.

The query can also have a symbol_date condition that determines which symbol date will be used in the query. If no symbol_date is specified (and none is passed as an argument to omdsql.exe), current date symbol date is used if ref-data functions are used in the query or symbology is specified, other wise 0 is used.

Example:

WHERE symbol_date = 20031201

## Specifying the symbols

Each table must have a fixed set of symbols. Only the following relational constructs involving 'symbol_name' field are allowed:

 *******
*****
****
************

```
[table_alias.]symbol_name LIKE 'pattern'
[table_alias.]symbol_name NOT LIKE 'pattern'[table_alias.]symbol_name ILIKE 'pattern'[table_alias.]symbol_name NOT ILIKE 'pattern'[table_alias.]symbol_name IN ('sym1','sym2',...,'symN')
[table_alias.]symbol_name IN ({subquery})
[table_alias.]symbol_name = 'sym'
```

Note that like start/end times, complex expressions are not allowed on both sides of the relational operator. On the left side, only a reference to symbol_name field is allowed; on the right side, only constants. LIKE, NOT LIKE, ILIKE, NOT ILIKE, and IN clauses can be preceded by NOT (explicitly or implicitly). Equality can't be negated.

LIKE, NOT LIKE, ILIKE, NOT ILIKE, and negated IN allow to easily select a large number of symbols. This can lead to extremely heavy queries. The system may be configured in a way that it rejects such queries.

A symbol passed in a query symbol_name condition can be in the form: [symbology::][db::]symbol. E.g., symbol_name = 'TAQ::AA' or symbol_name LIKE 'TAQ::TAQ::%'.
Note that the database name cannot include patterns.

However for database queries, the symbol's database and optionally the symbology is determined by the table (e.g., when selecting from TAQ.TRD, the symbol_name condition applies to the TAQ database). For the table name SYM::DB and symbol name [symbology::][db::]symbol, the symbol SYM::DB::SYMBOL will be passed into the query. If the symbology in the table name is missing, it can be retrieved form the symbol_name condition.

If symbology or dbname is included in the symbol_name condition, it will also be in the results. This rule does not apply when joining tables by symbol_name; see Joining tables on symbol_name equality.

[symbology::][db::]_ALL_DATA_ and [symbology::][db::]_ALL_SYMBOLS_ can be specified as the symbol. The special symbol _ALL_DATA_ retrieves every tick of a tick type in the query interval, from all symbols at once; _ALL_SYMBOLS_ stands for every symbol of the database, as symbol_name LIKE '%' does. Both must be written as the literal of an equality condition and be the only symbol name given for their table, and neither is selected by a LIKE pattern. _ALL_DATA_ cannot be returned by a symbol list subquery either, and is converted to _ALL_SYMBOLS_ internally when tables are joined.

When a LIKE, NOT LIKE, ILIKE, or NOT ILIKE pattern is used, the system needs to compare all the symbols in the database against the pattern. The databases contain different symbols on different dates. The rule to determine which symbols are being fetched is as follows:

- If end_time is before now, then the query fetches all symbols from the interval (start_time,end_time) that match the given pattern.
- Otherwise, if end_time is after now, the query fetches all symbols that are present in the time interval (start_time,now) and match the given pattern.

There can be more than one condition specifying the symbols for a given table. Each symbol specification condition must be AND-ed with the rest of the WHERE clause (including the other symbol specification conditions) -- **as a single symbol list that applies to the whole query**.

*An exception* is that those symbol specification conditions that refer to the same table can be OR-ed:

... (t1.symbol_name like 'A%' OR t1.symbol_name like 'B%' OR t1.symbol_name IN ('X', 'Y')) ...

Note that the above condition must still be AND-ed with the rest (or OR-ed, subject to the same restriction).

Another exception is more complex and is motivated by support for certain tools that transform the WHERE conditions. Thus, the following condition satisfies the above requirements:

... (t1.symbol_name = 'A'OR t1.symbol_name = 'B') AND t1.value = 10 ...

However, tools may transform this to the logical equivalent:

... (t1.symbol_name = 'A'AND t1.value = 10)OR (t1.symbol_name = 'B'AND t1.value = 10) ...

As long as both clauses use the same non-symbol_name condition ("value=10" in this case), they will be allowed and interpreted as the untransformed statement.

When the symbol list is retrieved via subquery, the subquery must either return a single column, or have a column named SYMBOL_NAME

Rules regarding symbologies and db names when using SYMBOL_NAME IN LIST syntax apply to SYMBOL_NAME IN SUBQUERY syntax

Using subquery to select only those symbols, which appear in the first five minutes:

... SYMBOL_NAME IN (SELECT DISTINCT REPLACE(SYMBOL_NAME,'DEMO_L1::','') from DEMO_L1.TRD where SYMBOL_NAME like '%' and START_TIME = '2003-12-01 9:30:00 EST5EDT' and END_TIME = '2003-12-01 9:35:00 EST5EDT')

Using subquery to select symbols from an otq file:

... SYMBOL_NAME IN (SELECT SYMBOL from OTQ_FILES.symbol_list)

If no symbol names conditions are present for a table representing a database and its symbols can't be inferred from other joined tables, the query will work as if the query contains a SYMBOL_NAME like '%' for that table.

### Joining tables on symbol_name equality

When tables are joined on symbol_name (e.g. ... t1.symbol_name = t2.symbol_name ...), the allowed forms of the symbol_name literal in the WHERE clause depend on which kind of table the condition refers to:

- For a **database** table or a **subquery** table, the literal must be the bare symbol — no symbology:: or db:: prefix is allowed. A prefixed literal is rejected with an error.
- For an **OTQ** or **chain** table, the [symbology::][db::] prefix is allowed.

Regardless of the input form, the output SYMBOL_NAME column always contains the **bare** symbol (no symbology or db prefix) when joining by symbol_name. This overrides the general rule that the output mirrors the form used in the condition.

## Non-join conditions

These conditions can contain complex expressions on both sides of the relational operator (e.g., PRICE * SIZE > 10000), LIKE, NOT LIKE, ILIKE and NOT ILIKE clauses, IN clause. Arbitrary combinations of these using Boolean operators are allowed. The only restriction is that each predicate refer to fields of a single table.

A predicate on the right table of a LEFT JOIN is applied to the joined output, not to that table's own sequence, so it is not equivalent to adding the predicate to the ON clause: the join still pairs each left row with the same right row it would have paired without the predicate, and left rows whose right row fails it are dropped. For every other table the predicate is applied to that table's sequence before the join.

Because OneTick has no NULL, an unmatched right row of a LEFT JOIN carries empty values rather than NULLs. A missing double or decimal field reads as NaN and therefore fails every comparison, so unmatched rows are dropped as SQL would drop them; but a missing integer or timestamp field reads as 0 and a missing string field as the empty string, so predicates such as q.MODE = 0 or q.EXCHANGE = '' keep unmatched rows.

For the same reason a field that is added to an unmatched row is typed as a double, whatever its type on the rows that did match. Relational operators promote their operands and are unaffected, but a function that requires all of its arguments to have the same type is not: WHERE q.ASK_SIZE BETWEEN q.BID_SIZE AND 1000 on an integer field fails once any row is unmatched, because the bounds stay integers. Write the bounds as doubles (1000.0) in that case.

## Specifying lookback times

Sometimes we want to get the most recent tick as of the start time of the query to be the first tick in the sequence. In OneTick graphs, this is accomplished by passing a non-zero value of GO_BACK_TO_FIRST_TICK parameter to PASSTHROUGH. The system then looks back the specified number of seconds from the query start time to fetch the most recent tick.

The value of the parameter can be specified in an SQL query via fake field 'init_lookback'. Like other fixed conditions, it must be AND-ed with everything else. For example:

SELECT * FROM TAQ..TRD t WHERE t.init_lookback = 300 AND ...

The other WHERE conditions on the table and the lookback apply **in the order they are written**. Conditions written before 'init_lookback' filter the input of the lookback: the initial tick is the most recent tick before start time that **satisfies** them, and more recent ticks that fail them are skipped. Conditions written after 'init_lookback' apply to the output of the lookback, including the re-stamped initial tick, which they may drop. For example, the first of the following queries prepends the most recent trade with SIZE > 1000, even if trades with smaller sizes occurred after it; the second takes the most recent trade regardless of size and then drops it if its size is too small:

SELECT * FROM TAQ..TRD t WHERE t.SIZE > 1000 AND t.init_lookback = 300

SELECT * FROM TAQ..TRD t WHERE t.init_lookback = 300 AND t.SIZE > 1000

Conditions on TIMESTAMP (both equality and range), 'start_time', 'end_time', 'symbol_date', and conditions on SYMBOL_NAME, TICK_TYPE, or DB_NAME do not participate in this ordering: they define the query time range and symbol set, or are applied after merging, regardless of where they are written. In particular, a TIMESTAMP = <literal> condition is always applied after the lookback, so it matches the re-stamped initial tick.

A condition that references a SELECT-list alias cannot be applied before the lookback, because the alias is not computed at that point of the query; such a query fails, reporting that the field was not found. Write conditions on aliases after 'init_lookback'.

The order can also be pinned explicitly by placing 'init_lookback' and the conditions at different nesting levels of a subquery: conditions of the query level that specifies 'init_lookback' (and of levels inside it) are applied before the lookback, while conditions of the levels outside it are applied after. This works for TIMESTAMP conditions too: in the following query the TIMESTAMP filter is applied to the input of the lookback, so it drops all ticks before start time and the lookback finds nothing:

SELECT * FROM (SELECT * FROM TAQ..TRD t WHERE TIMESTAMP = '2006-06-01 11:43:49 GMT') WHERE init_lookback = 300

## Join conditions

When the query uses join_plain_clause, the conditions that would otherwise reside in ON clauses are AND-ed to WHERE clauses instead.

## Specifying OTQ parameter values

OTQs can be parametric. To set the values of the parameters, we use a pseudo-function PARAM_ASSIGN. Here's an example query that sets the value of parameter DB:

select* from OTQ_FILES."std/find_symbols" where param_assign('DB', 'DEMO_L1') = 1 and start_time = '2003-12-1 9:30 EST5EDT' and end_time = '2003-12-1 16:00 EST5EDT'

## Specifying query properties

Queries can be run with additional parameters, such as the 'apply_times_daily' flag. To pass these in, another pseudo-function ASSIGN_QUERY_PROPERTY is used. Here's an example query that sets the timezone and apply_daily_flag properties in a query:

select* from OTQ_FILES."my_query" where assign_query_property('tz', 'EST5EDT') = 1 and assign_query_property('apply_times_daily', '1') = 1

Besides query properties mentioned here, the following properties are also supported:

- apply_times_daily; allowed values - '0' and '1'.
- tz; allowed values - valid timezone identifiers.
- continuous_query; allowed values - '0' and '1'.
- merge; allowed values - '0' and '1'.

When the 'tz' property is set, it will be used to parse time expressions, if other timezone is not provided explicitly for a specific timestamp value.

Sample scripts follow:

select * from TEST_FEED.EXMP where symbol_name = 'AA' and assign_query_property('continuous_query','1') = 1 and start_time = 'NOW()' and end_time = 'get_time_usec()/1000+5*1000'

The following example shows that the timezone of the start expression is not set, but the timezone property is set to 'EST5EDT', therefore 'EST5EDT' is used for the start time, and 'GMT' is used for the end time expression, because its timezone is explicitly set.

select * from DEMO_L1.TRD where symbol_name = 'AA' and start_time = '2003-12-01 9:30:00' AND end_time = '2003-12-01 14:35:00 GMT' and assign_query_property('tz', 'EST5EDT') = 1

In the following example, the timezone of the start expression is not set, therefore the local timezone is used, and PARSE_TIME uses 'GMT' by default, unless timezone is provided as its last argument.

select * from DEMO_L1.TRD where symbol_name = 'AA' and start_time = '2003-12-01 9:30:00' AND end_time = 'parse_time(''%Y-%m-%d="" %H:%M:%S'', ''2003-12-1="" 14:31:00'')'

# Aggregations

OneTick SQL implementation supports the following aggregate functions:

- SUM();
- AVG();
- TW_AVG();
- MIN();
- MAX();
- COUNT();
- FIRST();
- LAST();
- VAR();
- VARP();
- STDDEV();
- STDDEVP();
- FIRST_TIME();
- LAST_TIME();
- HIGH_TIME();
- LOW_TIME();
- VWAP();
- MEDIAN();
- CORRELATION();
- EXP_TW_AVERAGE();
- EXP_W_AVERAGE();
- STANDARDIZED_MOMENT();
- SKEWNESS();
- KURTOSIS();
- RANKING();
- AT_HIGH();
- AT_LOW();
- SLOPE();
- INTERCEPT();

All aggregate function results should be named with aliases (using AS).

Standard SQL aggregations that do not have identical names for OneTick aggregations (like MIN(), MAX(), etc) do not support named parameters. Aggregations with identical OneTick aggregation names support named parameters with names of the corresponding OneTick aggregation described here and a single leading unnamed parameter, which, if provided, will be used as a value of INPUT_FIELD_NAME parameter. CORRELATION supports two leading unnamed parameters for INPUT_FIELD1_NAME and INPUT_FIELD2_NAME. OUTPUT_FIELD_NAME cannot be used as a named parameter. All the unnamed parameters of the aggregate functions can be column names or expressions (COUNT(), VWAP(), LAST_TIME() and FIRST_TIME() also supports * as an argument).

AT_HIGH(input_field_name, output_field_name, [selector]) and AT_LOW(input_field_name, output_field_name, [selector]) return the value of the output_field_name field in the row which has correspondingly the highest and the lowest values of the input_field_name field. Selector can have the values FIRST or LAST and controls the selection of first or last row in case of ties. The default value for selector is FIRST.

SLOPE(dependent_variable_field_name, independent_variable_field_name) and INTERCEPT(dependent_variable_field_name, independent_variable_field_name) return the the linear regression parameters slope and intercept of specified input fields correspondingly. See details here.

Example of queries with aggregations:

select MIN(PRICE) as MIN_PRICE, MAX(2*PRICE) as MAX_DOUBLE_PRICE from OTQ_FILES.DATA

select EXP_W_AVERAGE(INPUT_FIELD_NAME=PRICE, DECAY = 0.1) as ewa1, EXP_W_AVERAGE(PRICE, DECAY = 0.1) as ewa2, VWAP(PRICE_FIELD_NAME=P, SIZE_FIELD_NAME = S) as v from OTQ_FILES.DATA

select VWAP(*) as v from OTQ_FILES.DATA

select CORRELATION(INPUT_FIELD1_NAME=PRICE, INPUT_FIELD2_NAME = SIZE) as c1, CORRELATION(PRICE, SIZE) as c2 from OTQ_FILES.DATA

Here ewa1 and ewa2 are equivalent, c1 and c2 are equivalent and VWAP(*) uses default values of its parameters.

Since OneTick doesn't support NULL values, function COUNT() always returns the number of rows, no matter what arguments it gets, similarly LAST_TIME() always returns the timestamp of the last tick and FIRST_TIME() the timestamp of the first tick.

OneTick also supports GROUP BY and HAVING clauses.

 GROUP BY syntax:

group_by_clause = GROUP BY group_by_list

Where group_by_list is a list of column names, column numbers, CASE expressions, scalar function calls or calls to special functions ticks_bucket and time_bucket. The latter two are used to group by number of ticks or by a specific time interval and have the following syntax:

ticks_bucket(number_of_ticks)

time_bucket(time_interval_literal[, bucket_time])

number_of_ticks is an integer and time_interval_literal can be one of the following:

- an interger followed by be one of: ms, s, m, h, d, w, indicating millisecond, second, minute, hour, day and week correspondingly. These functions cannot appear in the GROUP BY clause together or more than once.
- INTERVAL 'N' time_unit where time_unit can be one of: MILLISECOND, SECOND, MINUTE, HOUR, DAY, WEEK.

bucket_time can be either BUCKET_END(the default) or BUCKET_START. If the value is BUCKET_START, the timestamp assigned to the bucket is the start time of the bucket. If the value is BUCKET_END, the timestamp assigned to the bucket is the end time of the bucket.

ticks_bucket and time_bucket are only allowed in the GROUP BY clause.

The following two queries compute average price for every 5 minutes and for every 10 ticks:

select AVG(PRICE) as AVG_PRICE from OTQ_FILES.DATA group by time_bucket(5m)

select AVG(PRICE) as AVG_PRICE from OTQ_FILES.DATA group by ticks_bucket(10)

First query could also be written like this:

select AVG(PRICE) as AVG_PRICE from OTQ_FILES.DATA group by time_bucket(INTERVAL '5' MINUTE)

If a query contains GROUP BY clause, all columns appearing in select list should also be in the group by list, except aggregations, window functions and constant expressions

The HAVING clause contains a condition related to aggregate functions, which is presented in the selected clause.

HAVING syntax:

having_clause = HAVING condition_with_aggregate_functions

Below is an example of a query with aggregations, having clause, and group by clause:

select MIN(PRICE) as MIN_PRICE, COUNT(*) as ROW_COUNT from OTQ_FILES.DATA group by SIZE having MIN(PRICE) > 10 and MIN(PRICE) < 100

Additionally OneTick SQL implementation supports the following Ordered-Set Aggreagate Functions with special syntax:

- PERCENTILE_CONT({value}) WITHIN GROUP (ORDER BY {column} [ASC|DESC])
- PERCENTILE_DISC({value}) WITHIN GROUP (ORDER BY {column} [ASC|DESC])

# Scalar functions

Besides aggregations, there are other functions that can be used in SQL queries:

- Onetick built-in functions are listed here. They include a number of SQL scalar functions.
- TIMESTAMPADD
- TIMESTAMPDIFF

Scalar functions support only positional parameters.

Below are a few examples of a queries using these functions:

select PRICE, SUBSTRING(TRIM(symbol_name), -2, 3) as SYM, NOW() as T, LENGTH(symbol_name) as length from OTQ_FILES.pass where PRICE < ABS(-33-0.1)

select {fn DATEDIFF('millisecond', '1970-01-01 00:00 GMT', TIMESTAMP)} from OTQ_FILES."chain"

select TIMESTAMPADD(SQL_TSI_FRAC_SECOND, TIMESTAMP, '1970-01-01 00:00 GMT') from OTQ_FILES."chain"

# Order By clause

With ORDER BY you can specify the order of output data rows. It contains list of column names with optional order specifiers ASC and DESC (by default ASC is used). List elements are separated from each other with a comma.

Column names can also contain table names or table alias names (for instance table_name.column_name or alias_name.column_name).

# Window functions

Window functions are used for running aggregations. They can only be used in SELECT clause and cannot be arguments to other functions. The following syntax is supported:

aggregate_function_call OVER ([partition_by_clause] ORDER BY expression [frame_clause])

Here partition_by_clause is similar to group by clause, except it doesn't accept column numbers.

The ORDER BY clause is mandatory.

frame_clause has the syntax of one of the following:

{ RANGE | ROWS } frame_start

{ RANGE | ROWS } BETWEEN frame_start AND frame_end

frame_start can be UNBOUNDED PRECEDING or offset PRECEDING. With ROWS frames it can also be CURRENT ROW. frame_end can only be CURRENT ROW. With RANGE frames offset will correspond to the number of seconds to include in the frame, but time interval bounds can also be used for frame_start to specify a different time unit:

time_interval_literal PRECEDING

time_interval_literal was described here.

The default frame is from UNBOUNDED PRECEDING to CURRENT ROW

RANGE frames should be used for time-based frames and ROWS frames for row-based frames. RANGE frames can only be used for window functions ordered by TIMESTAMP.

Processing off CURRENT ROW frame bound differs from what SQL standard states. CURRENT ROW upper frame bound will include only rows up until the row currently being considered. No following peers will be included in the window frame.

Processing off RANGE frames differs from what SQL standard states. The row triggering the end of window frame will not be included in it.

aggregate_function_call is one of the following:

- a call to one of the functions listed here
- FIRST_VALUE(expr)
- LAST_VALUE(expr)
- RANK()
- DENSE_RANK()
- ROW_NUMBER()
- LAG(expr [, offset])
- LEAD(expr [, offset])

Using frame_clause together with RANK(), DENSE_RANK(), ROW_NUMBER(), LAG() or LEAD() is not supported.

FIRST_VALUE() and LAST_VALUE() return correspondingly the first or the last value in the window frame of a field name provided as an argument.

RANK() returns the rank of each row within the partition of a result set. The rank of a row is one plus the number of ranks that come before the row in question. DENSE_RANK() returns ranks with no gaps in the ranking values. The ORDER BY clause is required and frame clause of the OVER clause cannot be specified for the RANK function.

ROW_NUMBER() returns the sequential number of a row within a partition of a result set, starting at 1 for the first row in each partition. Frame clause of the OVER clause cannot be specified for the RANK function

Fields on the previous rows can be accessed using LAG function and on the following rows using LEAD function.

All the fields used in expr will be taken from a row with the specified offset from the current row. The default offset is 1. expr cannot contain aggregations or nested LAG/LEAD calls.

If there is no tick for a given offset default value will be returned. The default is NULL for double fields, 0 for integer type fields, and '' (the empty string) for string fields

Below are a few example of window functions:

Query returning the price for the current row, the next row and the average price of the previous 2 rows:

select PRICE, LEAD(PRICE) OVER(ORDER BY TIMESTAMP), (p1 + p2) / 2 as avg_price from (select PRICE, LAG(PRICE) OVER(ORDER BY TIMESTAMP) p1, LAG(PRICE, 2) OVER(ORDER BY TIMESTAMP) p2 from OTQ_FILES.DATA)

Query computing a running average of PRICE over a single window frame of the whole result set.

select AVG(PRICE) OVER(ORDER BY TIMESTAMP) as a from OTQ_FILES.DATA

Query computing a running average of PRICE over every 4 rows(3 preceding rows + the current row):

select AVG(PRICE) OVER(ORDER BY TIMESTAMP ROWS 3 PRECEDING) as s from OTQ_FILES.DATA

Query computing a running sum of PRICE for every hour:

select TIMESTAMP, PRICE, SUM(PRICE) OVER(ORDER BY TIMESTAMP RANGE INTERVAL '1' HOUR PRECEDING) as s from OTQ_FILES.DATA

Query computing a running average of PRICE for every 2 seconds partitioned by SIZE:

select AVG(PRICE) OVER(PARTITION BY SIZE ORDER BY TIMESTAMP RANGE BETWEEN 2 PRECEDING AND CURRENT ROW) from OTQ_FILES.DATA

Window functions can also be called on aggregate function call aliases like this:

select SUM(SIZE) s, AVG(s) OVER(PARTITION BY SYMBOL_NAME) from OTQ_FILES.DATA GROUP BY SYMBOL_NAME, PRICE

# Limit clause

With the LIMIT keyword you can specify how many rows you want to retrieve.

Below is an example of a query that will return only the first 10 rows:

select * from OTQ_FILES.DATA limit 10

# Offset clause

With the OFFSET keyword you can specify how many initial ticks produced by the query should be skipped before propagating all other ticks.

Below is an example of a query that will return rows from 7 to 11 (5 rows):

select * from OTQ_FILES.DATA limit 5 offset 7

# Union All Clause

Union of two tables can be retrieved using the Union All keyword pair between select statements. Example:

 ****

```
select * from DEMO_L1.TRD where symbol_name = 'A'
 and start_time = '2003-12-1 9:30 EST5EDT' and end_time = '2003-12-1 9:35 EST5EDT'
UNION ALL
select * from DEMO_L1.TRD where symbol_name = 'AA'
 and start_time = '2003-12-1 9:35 EST5EDT' and end_time = '2003-12-1 10:00 EST5EDT'
```

As shown in the above example, UNION ALL can be used to combine outputs of queries against different symbols and with different start/end times.

OneTick SQL does not require that the queries under a union have the same output schemas.

# Modification Operations

OMD SQL supports DELETE, INSERT, and UPDATE statements. When executed for an archive database these commands are saved in special files and are automatically executed each time the archive is reloaded. If the memory database is present and corrections to it are enabled (see the OneTick Installation and Administration Guide for how to do it) then the memory loader regularly checks those files and applies the operations (if applicable). The following are example statements:

```
delete DAILY_DATA.STATS where SYMBOL_NAME= '11126' and start_time= 19960101000000 and end_time= 19960103060000update DAILY_DATA.STATS set CLOSE= 0.1 where start_time= 19960101000000 and end_time= 19960101235959 and SYMBOL_NAME='11126'insert into DAILY_DATA.STATS (SYMBOL_NAME,TIMESTAMP,CLOSE) values ('11126',19960102000000,33.04)
```

In order to run the SQL INSERT command (for example, via omdsql.exe), there should already be ticks (even deleted ones) for a given time series. For example, inserting a new tick for the .DJI symbol will fail if there were no other .DJI ticks in the DB already. A similar operation via the GUI using the DB/INSERT_ROW EP will succeed only if the TICK_SCHEMA property was specified. There is no way to specify the tick schema in SQL. See the DB/INSERT_ROW EP help for more information.

# Comments

Single-line comments can be included in the queries. They will be ignored during the evaluation of the query. Text following "--" is considered commented out. Comments are terminated by a newline:

```
-- this is a commentselect * from OTQ_FILES.file_name -- nested comment
```

# ODBC prepare statement

OMD ODBC supports the SQL Prepare statement. The OMD ODBC SQLPrepare function can be called with queries containing question marks instead of literals (number literals and string literals). The SQLBindParameter should be called to bind the value of parameter (with question marks).

For instance:

```
// Prepare a statement to update salaries in the Employees table.SQLPrepare(hstmt, "SELECT * from OTQ_FILES.filename WHERE PRICE>?", SQL_NTS);SQLBindParameter(hstmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQLINTEGER, 7, 0, &Price, 0, &PriceInd);SQLExecute(hstmt);
```

If a query is not called through ODBC (through the GUI or omdsql) it should not contain question marks.

## KNOWN ISSUES:

The OneTick ODBC driver does not support the SQLDescribeParam() optional function, which can lead to issues with some third-party applications. Applications such as Microsoft Excel cannot know the type of parameters, and they pass all parameters as strings. To resolve this problem all parameters having numeric values should be wrapped in ATOL() or ATOF() built-in functions, which convert strings to integers and real numbers correspondingly.

For instance, to pass values for PRICE in problematic applications the following syntax should be used:

select * from OTQ_FILES.MY_OTQ where PRICE>ATOF(?)

The OMD ODBC Prepare statement has known issues with the Python 3 PyODBC library. PyODBC for Python 3 uses types that are not defined in ODBC 2. To resolve this problem integers should always be passed as real numbers (5.0 should be written instead of 5). Also instead of ordinary strings (which PyODBC will interpret as Unicode strings) text should be passed to the driver as a bytes array with following syntax.

bytes('Your Text','ascii')

To specify the minimum release version to support, COMPATIBILITY.SQL.MIN_SUPPORTED_RELEASE configuration variable should be used.
