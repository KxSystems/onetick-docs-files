---
name: SYNCHRONIZE_TIME
kind: event_processor
category: Sort
source: ep_guide/EP/SYNCHRONIZE_TIME.htm
---

# SYNCHRONIZE_TIME

**Type:** Sort

**Description:** Synchronizes tick propagation across different branches in graph.

Python class name**:** SynchronizeTime

**Input:** Time series of ticks.

**Output:** Time series of ticks, sorted in time order across all SYNCHRONIZE_TIME EPs with equal value of SYNC_POINT_ID parameter.

**Parameters:**

- **SYNC_POINT_ID**(integer)

Specifies number for identifying synchronization group. Destination nodes of **SYNCHRONIZE_TIME** EPs will receive ticks that are sorted by timestamps across their synchronization group.

SYNCHRONIZE_TIME EP must have exactly one source and destination node (it can't be root or leaf node in the graph). SYNCHRONIZE_TIME EPs with the same SYNC_POINT_ID can't be in sources and destinations of the same EP (otherwise deadlock condition may occur).

See the SYNCHRONIZE_TIME__EXAMPLE example in SORT_EXAMPLES.otq.

[Sorts](_reference/Sorts.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, ascending order, organized, time order, presort
