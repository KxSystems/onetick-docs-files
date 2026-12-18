---
name: SHOW_SNAPSHOT_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_SNAPSHOT_LIST.htm
---

# SHOW_SNAPSHOT_LIST

**Type:** Other

**Description:** Outputs all snapshots names for global memory storage and/or for memory mapped files. These snapshots should be written there by the SAVE_SNAPSHOT event processor. Output ticks have SNAPSHOT_NAME, STORAGE_TYPE and DB_NAME fields.

This event processor must be an input node of the graph, since it generates ticks.

Python class name: ShowSnapshotList

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **SNAPSHOT_STORAGE** (enumerated)

This parameter specifies the place of storage of the snapshot. Possible options are:

 - **MEMORY**

The snapshot is stored in the dynamic (heap) memory of the process that ran (or is still running) the [SAVE_SNAPSHOT](SAVE_SNAPSHOT.md) EP for the snapshot.

 - **MEMORY_MAPPED_FILE**

The snapshot is stored in a memory mapped file. For each symbol to get the location of the snapshot in the file system, SHOW_SNAPSHOT_LIST looks at the SAVE_SNAPSHOT_DIR parameter value in the locator section for the database of the symbol.

 - **ALL**

Shows both, MEMORY , MEMORY_MAPPED_FILE snapshots

Default: ALL

See the SHOW_SNAPSHOT_LIST example in SHOW_SNAPSHOT_LIST.otq.

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, global storage, memory mapped file, shmem, snapshot, name, symbol name, reads, data
