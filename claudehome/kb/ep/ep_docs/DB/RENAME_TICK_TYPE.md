---
name: RENAME_TICK_TYPE
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/RENAME_TICK_TYPE.htm
---

# RENAME_TICK_TYPE

**Type:** Transformer

**Description:** This event processor facilitates tick type changes in OneTick archives. It must be the first (source) event processor on the graph. It changes all archives that cover some of the range between the start time and the end time of the query.

Input tick type is taken from the query. Input symbols for the queries that involve this event processor should be of the form <db_name>:: or <db_name>::<some symbol name>.

**Note:** Currently, this event processor does not change tick types in accelerator and real-time databases.

Python class name: DbRenameTickType

**Input:** None

**Output:** For each day within the query range, one tick with two fields: DATE representing the affected date and NUM_AFFECTED_SYMBOLS representing the number of symbols for the renamed tick type.

**Parameters:**

- **NEW_TICK_TYPE** (string)

The new tick type.

**Examples:**

DB::RENAME_TICK_TYPE (NEW_TICK_TYPE='TRD')

See the Data Modeling in OneTick documentation for more information about data modifications.

[Transformers](../_reference/Transformers.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

[Logical expressions](../_reference/EventProcessorParameters.md)

Tags: DB, modify, change ticks, update, transform, edit
