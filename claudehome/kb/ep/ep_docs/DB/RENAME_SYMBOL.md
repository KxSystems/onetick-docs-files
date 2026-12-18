---
name: RENAME_SYMBOL
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/RENAME_SYMBOL.htm
---

# RENAME_SYMBOL

**Type:** Transformer

**Description:** This event processor facilitates symbol name changes in OneTick archives. It must be the first (source) event processor on the graph. It changes all archives that cover some of the range between the start time and the end time of the query.

Symbol name and tick type are taken from the query. A special value of 'ALL' is supported for the tick type, in which case the symbol will be renamed for all existing tick types.

**Note:** Currently, this event processor does not change symbol names in accelerator and real-time databases.

Python class name: DbRenameSymbol

**Input:** None

**Output:** For each day within the query range, one tick with three fields: DATE representing the affected date, NUM_AFFECTED_TICK_TYPES representing the number of tick types for which the symbol name was changed, and NEW_SYMBOL_NAME stating the new symbol name.

**Parameters:**

- **NEW_SYMBOL_NAME** (string)

The new symbol name (without the database name and the tick type).

**Examples:**

DB::RENAME_SYMBOL (NEW_SYMBOL_NAME='A')

See the Data Modeling in OneTick documentation for more information about data modifications.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

[Logical expressions](../_reference/EventProcessorParameters.md)

Tags: DB, modify, change ticks, update, transform, edit
