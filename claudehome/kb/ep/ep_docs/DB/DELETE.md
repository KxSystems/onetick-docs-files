---
name: DELETE
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/DELETE.htm
---

# DELETE

**Type:** Transformer

**Description:** Deletes database ticks that match the selection criteria. This event processor (EP) must be a source on the graph.

All corrections launched via this EP are assigned unique IDs. The ID (a string value) is available to users in the EP output (OPERATION_ID field).

This EP can detect if the memory loader is running. If it is not, the corresponding error message will appear against the memdb row for detailed output.

Python class name: DbDelete

**Input:** A time series of ticks.

**Output:** A tick with the NUM_AFFECTED_ROWS field.

**Parameters:**

- **WHERE** (expression)

Specifies a criteria for selecting ticks to delete. The expression is built with boolean operators AND, OR, and NOT. It accepts arithmetic operators +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are not quoted, are case sensitive, and have to be present in the tick. String literals must be surrounded by single or double quotes.

The special field **TIMESTAMP** can be used in **WHERE**. It represents the value of the tick timestamp.

In addition, **WHERE** accepts OneTick built-in functions (see [Catalog of Built-in Functions](../_reference/BuiltIn.md) for details). Also, OneTick event processors that act as filters can be used.

Fields of preceding ticks (those having already arrived) (e.g. PRICE[-1], SIZE[-3], etc.) cannot be used in the **WHERE clause.**

You can also use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](../_reference/Pseudo-fields.md) document).

- **KEEP_HISTORY** (Boolean)

Currently supported only for daily archives. If set to true, TICK_STATUS and DELETED_TIME fields must be present in the tick schema; the ticks will remain in the database with a DELETED status and DELETED_TIME will be set to the current time. Otherwise, the ticks will be physically deleted from the database.

- **APPLY_ON_RELOAD**

If this is *false*, the correction will be applied to the archive once, and will be recorded to the corrections file with "expiration time", which is **TIMEOUT** seconds from that moment. Once expired, neither archive loader (if archive is reloaded), nor memory loader (if in-memory database exists for that day) will apply this correction.
 Default: true

- **OUTPUT**

This parameter accepts two values: **aggregated** and **detailed**. It controls how the correction result will be shown to the user. Aggregated includes the OPERATION_ID field. For detailed output a separate row will appear for each <archive unit> (*day* for daily archives, *month* for monthly archives, the whole interval for continuous archives, and memdb separately). The row will show the number of affected rows, the operation ID (which is the same for all rows), start/end times for that unit, whether the operation is in progress, and the error message if the operation has failed.
 Default: aggregated

- **TIMEOUT**

If the correction is to be applied to the in-memory database, the memory loader will log the operation result, and this event processor will check the log, locating the operation by its ID. The checking will be done once per second, and the maximum number of attempts is controlled via the TIMEOUT parameter. If the entry is found, NUM_AFFECTED_ROWS will be set correspondingly. Otherwise, IN_PROGRESS will be set to 1.
 This parameter also controls loader behavior if APPLY_ON_RELOAD is false (see below).
 Default: 5

**Examples:**

DB::DELETE (WHERE='SIZE < 100')

See the Data Modeling in OneTick documentation for more information about data modifications.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

[Logical expressions](../_reference/EventProcessorParameters.md)

Tags: Tick.Edit, remove, delete, customize, filter
