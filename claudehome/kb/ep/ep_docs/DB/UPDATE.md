---
name: UPDATE
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/UPDATE.htm
---

# UPDATE

**Type:** Transformer

**Description:** Modifies database ticks that match selection criteria, setting their value to the result of an expression. This event processor (EP) must be a source on the graph.

All corrections launched via this EP are assigned unique IDs. The ID (a string value) is available to users in the EP output (OPERATION_ID field).

This EP can detect if the memory loader is running. If it is not, the corresponding error message will appear against the memdb row for detailed output.

Python class name: DbUpdate

**Input:** A time series of ticks.

**Output:** A tick with a NUM_AFFECTED_ROWS field.

**Parameters:**

- **SET** (expressions)

Expressions are in the following form: field_name1=<expression1>,field_name2=<expression2>,…., field_nameN=<expressionN>
 An expression can be a constant, or a function of other fields. The function can be constructed by using standard arithmetic operators: +, -, *, /.
 In constructing the expression, one can use comparison operators =, !=, <, <=, >, >=, as well as Boolean operators AND, OR, NOT (true evaluates to 1 and false to 0). Also, OneTick built-in functions can be used in the expression (see [Catalog of Built-in Functions](../_reference/BuiltIn.md) for details).
 Fields of preceding ticks (those having already arrived) (e.g., PRICE[-1], SIZE[-3], etc.) currently cannot be used in the SET clause.
 You can also use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](../_reference/Pseudo-fields.md) document).

- **WHERE** (expression)

Specifies the criteria for selecting ticks to modify. The expression can be built with Boolean operators AND, OR, and NOT. It accepts arithmetic operators +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names must be present in the tick: they are case-sensitive and are presented without quotes. String literals must be surrounded by single or double quotes.
 The special field **TIMESTAMP** can be used in **WHERE**. It represents the value of the tick timestamp.
 In addition, **WHERE** accepts OneTick built-in functions (see [Catalog of Built-in Functions](../_reference/BuiltIn.md) for details). Also, OneTick event processors that act as a filter can be used.
 Fields of preceding ticks (those having already arrived) (e.g. PRICE[-1], SIZE[-3], etc.) cannot be used in the WHERE clause.
 You can also use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](../_reference/Pseudo-fields.md) document).

- **KEEP_HISTORY** (Boolean)

Currently supported only for archive databases.
 If set to false, corrected and canceled ticks are removed from the time series.
 If set to true, corrected and canceled ticks are stored in the time series with their TICK_STATUS set to UPDATED and DELETED_TIME set to the current time, respectively. Therefore, setting this parameter to true requires that TICK_STATUS and DELETED_TIME fields are present in the tick schema.
 For accelerator and memory databases, this value cannot be changed from the default.
 Default: true

- **APPLY_ON_RELOAD**

If this is false, the correction will be applied to the archive once, and will be recorded to the corrections file with "expiration time", which is **TIMEOUT** seconds from that moment. Once expired, neither archive loader (if archive is reloaded), nor memory loader (if in-memory database exists for that day) will apply this correction.
 Default: true

- **OUTPUT**

This parameter accepts two values: **aggregated** and **detailed**. It controls how the correction result will be shown to the user.
 Aggregated includes the OPERATION_ID field. For detailed output, a separate row will appear for each <archive unit> (*day* for daily archives, *month* for monthly archives, the whole interval for continuous archives, and memdb separately). The row will show the number of affected rows, the operation ID (which is the same for all rows,) start/end times for that unit, whether the operation is in progress and the error message if the operation has failed.
 Default: aggregated

- **TIMEOUT**

If the correction is to be applied to the in-memory database, the memory loader will log the operation result, and this event processor will check the log, locating the operation by its ID. The checking will be done once per second, and the maximum number of attempts is controlled via the TIMEOUT parameter. If the entry is found, NUM_AFFECTED_ROWS will be set correspondingly. Otherwise, IN_PROGRESS will be set to 1.
 This parameter also controls loader behavior if APPLY_ON_RELOAD is false (see below).
 Default: 5

**Examples:**

DB::UPDATE (SET='SIZE=SIZE*10',WHERE='SIZE < 100')

See the Data Modeling in OneTick documentation for more information about data modifications.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

[Logical expressions](../_reference/EventProcessorParameters.md)

Tags: DB, modify, change ticks, update, transform, edit
