---
name: INSERT_ROW
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/INSERT_ROW.htm
---

# INSERT_ROW

**Type:** Transformer

**Description:** Inserts one tick into the database. This event processor (EP) must be a source on the graph. If the time series into which you are inserting already has ticks (possibly even deleted), then you can either use this EP (DB/INSERT_ROW) or the SQL INSERT command (for example, via omdsql.exe). If the time series has no ticks so far, either TICK_SCHEMA parameter must be specified, or a default schema for that tick type must have been configured via [DB/MODIFY_DEFAULT_TICK_TYPES](MODIFY_DEFAULT_TICK_TYPES.md) event processor. Please note that the former option is not available for SQL INSERT. If both are available, TICK_SCHEMA takes precedence.

Also see the OneTick SQL Access documentation that describes the SQL INSERT statement.

All corrections launched via this EP are assigned unique IDs. The ID (a string value) is available to users in the EP output (OPERATION_ID field).

The timestamp of the inserted tick will be equal to the query start time, and the tick type of the inserted tick will be the tick type specified inside the query.

This EP can detect if the memory loader is running. If it is not, the corresponding error message will appear against the memdb row for detailed output.

DB/INSERT_ROW, DB/DELETE, and DB/UPDATE EPs are not suitable for only making mass updates of incorrect data. A data reload is the recommended method in such a situation. See the OneTick Data Modeling documentation for more information.

For generic recommendations on when to use DB/ EPs, please see Knowledge Base article KB-37.

Python class name: DbInsertRow

**Input:** A tick to insert.

**Output:** A tick with the NUM_AFFECTED_ROWS field.

**Parameters:**

- **SET** (expressions)

*Expressions* are in the following form:

field_name1=<expression1>,field_name2=<expression2>,…., field_nameN=<expressionN>

An expression can be a constant, or a function of other fields. The function can be constructed by using standard arithmetic operators: +, -, *, /.  In constructing the expression, one can use comparison operators =, !=, <, <=, >, >=, as well as Boolean operators AND, OR, NOT (true evaluates to 1 and false to 0). Also, OneTick built-in functions can be used in the expression (see [Catalog of Built-in Functions](../_reference/BuiltIn.md) for details).

You can also use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](../_reference/Pseudo-fields.md) document).

- **TICK_SCHEMA** (field_name [*type specification*] [,field_name [*type specification*]] )

Describes the tick schema. Supported type specifications are *string[<size>]*, *double*, *long*, *ulong*, *int*, *short*, *byte*, msectime and *nsectime*. If there are already one or more ticks present for that symbol within the same day, the tick schema does not have to be specified.

- **KEEP_HISTORY** (Boolean)

If set to true, TICK_STATUS and DELETED_TIME fields must be present in the tick schema; the inserted tick will have an INSERTED status and DELETED_TIME will be set to the current time. Otherwise, the tick will be inserted as a usual tick.

KEEP_HISTORY **must** be set to true for modifications of in-memory databases.

- **APPLY_ON_RELOAD**

If this is *false*, the correction will be applied to the archive once, and will be recorded to the corrections file with "expiration time", which is **TIMEOUT** seconds from that moment. Once expired, neither archive loader (if archive is reloaded), nor memory loader (if in-memory database exists for that day) will apply this correction.
 Default: true

- **TIMEOUT**

If the correction is to be applied to the in-memory database, the memory loader will log the operation result, and this event processor will check the log, locating the operation by its ID. The checking will be done once per second, and the maximum number of attempts is controlled via the TIMEOUT parameter. If the entry is found, NUM_AFFECTED_ROWS will be set correspondingly. Otherwise, IN_PROGRESS will be set to 1.
 This parameter also controls loader behavior if APPLY_ON_RELOAD is false (see below).
 Default: 5

- **ADD_OMDSEQ** (Boolean)

If set to true, the inserted tick will have OMDSEQ field, which will be set to 0. Otherwise it will be inserted without OMDSEQ field.
 Default: true

**Examples:**

DB::INSERT_ROW (SET='RECORD_TYPE='Q',PRICE=100.25')

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Tick.Edit, insert tick, tick, insert, enhance, database
