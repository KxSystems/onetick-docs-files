---
name: GET_SYMBOL_OFFSETS
kind: event_processor
category: Other
source: ep_guide/EP/DB/GET_SYMBOL_OFFSETS.htm
---

# GET_SYMBOL_OFFSETS

**Type:** Other

**Description:** This EP shows data date, data file (usually the name of the file starts with data_unassigned), start and end offsets within archive data file for each queried symbol for actually loaded days.

It must be the first (source) EP on the graph.

Python class name: DbGetSymbolOffsets

**Input:** None

**Output:** A time series of ticks with fields DATADATE, DATA_FILE, START_OFFSET, and END_OFFSET

**Parameters:** None

**Examples:**

DB/GET_SYMBOL_OFFSETS ()

[OtherProcessors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, values, character, compare, match
