---
name: READ_SNAPSHOT
kind: event_processor
category: Other
source: ep_guide/EP/READ_SNAPSHOT.htm
---

# READ_SNAPSHOT

**Type:** Other

**Description:** Reads ticks for a specified symbol name and snapshot name from global memory storage or from a memory mapped file. These ticks should be written there by the SAVE_SNAPSHOT event processor. Ticks with an empty symbol name (for example, those after merging the time series of different symbols) are saved under **CEP_SNAPSHOT::** symbol name, so for reading such ticks a dummy database with the name **CEP_SNAPSHOT** must be configured in the database locator file.

This event processor must be an input node of the graph, since it generates ticks.

Python class name: ReadSnapshot

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **SNAPSHOT_NAME** (string)

The name that was specified in SAVE_SNAPSHOT as a SNAPSHOT_NAME during saving.
 Default: VALUE

- **SNAPSHOT_STORAGE** (enumerated)

This parameter specifies the place of storage of the snapshot. Possible options are:

 - **MEMORY**

The snapshot is stored in the dynamic (heap) memory of the process that ran (or is still running) the [SAVE_SNAPSHOT](SAVE_SNAPSHOT.md) EP for the snapshot.

 - **MEMORY_MAPPED_FILE**

The snapshot is stored in a memory mapped file. For each symbol to get the location of the snapshot in the file system, READ_SNAPSHOT looks at the SAVE_SNAPSHOT_DIR parameter value in the locator section for the database of the symbol.

Default: MEMORY

- **ALLOW_SNAPSHOT_ABSENCE** (Boolean)

If specified, the EP does not display an error about missing snapshot if the snapshot has not been saved or is still being saved.
 Default: false

**Examples:** Reads and propagates the last ticks that are stored under the name SNAPSHOT1:

READ_SNAPSHOT (SNAPSHOT1)

See the READ_SNAPSHOT example in OTHER_EXAMPLES.otq.

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, global storage, memory mapped file, shmem, snapshot, name, symbol name, reads, data
