---
name: SAVE_SNAPSHOT
kind: event_processor
category: Other
source: ep_guide/EP/SAVE_SNAPSHOT.htm
---

# SAVE_SNAPSHOT

**Type:** Other

**Description:** Saves last (at most) *n* ticks of each group of ticks from the input time series in global storage or in a memory mapped file under a specified snapshot name. Tick descriptor should be the same for all ticks saved into the snapshot. These ticks can then be read via the [READ_SNAPSHOT](READ_SNAPSHOT.md) event processor by using the name of the snapshot and the same symbol name (<db_name>::<symbol>) that were used by the SAVE_SNAPSHOT.

Python class name: SaveSnapshot

**Input:** A time series of ticks.

**Output:** None

**Parameters:**

- **SNAPSHOT_NAME** (string)

The name of the snapshot, can be any string which doesn't contain slashes or backslashes. Two snapshots can have the same name if they are stored in memory mapped files for different databases. Also, they can have the same names if they are stored in the memories of different processes (different tick_servers). In all other cases the names should be unique.
 Default: VALUE

- **SNAPSHOT_STORAGE** (enumerated)

This parameter specifies the place in which to store the snapshot. Possible options are:

 - **MEMORY**

The snapshot will be stored in dynamic (heap) memory of the process that executes SAVE_SNAPSHOT EP (tick_server in most cases).

 - **MEMORY_MAPPED_FILE**

The snapshot will be stored in a memory mapped file. For each symbol to determine the location of the memory mapped file, SAVE_SNAPSHOT looks at the SAVE_SNAPSHOT_DIR parameter in the locator section for the database of the symbol. In a specified directory it creates a new directory with the name of the snapshot and keeps the memory mapped file and some other helper files there.

 Default: MEMORY
- **DEFAULT_DB** (string)

The ticks with empty symbol names or symbol names with no database name as a prefix are saved as if they have symbol names equal to **DEFAULT_DB::SYMBOL_NAME** (where **SYMBOL_NAME** can be empty). These kinds of ticks, for example, can appear after merging time series. To save/read these ticks to/from storage a dummy database with the specified default name should be configured in the locator.
 Default: CEP_SNAPSHOT

- **DATABASE** (string)

Specifies the output database for saving the snapshot.
 Default: <empty>

- **SYMBOL_NAME_FIELD** (string)

If this parameter is specified, then each input time series is assumed to be a union of several time series and the value of the specified attribute of each tick determines to which time series the tick actually belongs. These values should be pure symbol names (for instance if the tick belongs to the time series **DEMO_L1::A**, then the value of the corresponding attribute should be **A**) and the database name will be taken from symbol of the merged time series.
 Default: <empty>

- **EXPECTED_SYMBOLS_PER_TIME_SERIES** (integer)

This parameter makes sense only when **SYMBOL_NAME_FIELD** is specified. It is the number of real symbols that are expected to occur per input time series. Bigger numbers may result in larger memory utilization by the query but will make the query faster.
 Default: 1000

- **NUM_TICKS** (integer)

The number of ticks to be stored for each group per each symbol.
 Default: 1

- **REREAD_PREVENTION_LEVEL** (integer)

For better performance we do not use synchronization mechanisms between the snapshot writer[s] and reader[s]. That is why when the writer submits ticks for some symbol very quickly the reader may fail to read those ticks and it will keep trying to reread them until it succeeds. The REREAD_PREVENTION_LEVEL parameter addresses this problem. The higher the reread prevention level the higher the chance for the reader to read ticks successfully. But high prevention level also means high memory utilization, that is why it is recommended to keep the value of this parameter unchanged until you get an error about inability of the reader to read the snapshot due to fast writer.
 Default: 1

- **GROUP_BY** (string[,string [...]])

When specified, the EP will keep the last *n* ticks of each group for each symbol; otherwise it will just keep the last *n* ticks of the input time series. The group is a list of input ticks with the same values in the specified fields.
 Default: <empty>

- **EXPECTED_GROUPS_PER_SYMBOL** (integer)

The number of expected groups of ticks for each time series. The specified value is used only when **GROUP_BY** fields are specified, otherwise it is ignored and we assume that the number of expected groups is **1**. The number hints the EP to allocate memory for such number of tick groups each time a new group of ticks is going to be created and no free memory is left.
 Default: 10

- **KEEP_SNAPSHOT_AFTER_QUERY** (Boolean)

If the snapshot is saved in process memory and this parameter is set, the saved snapshot continues to live after the query ends. If this parameter is not set, the snapshot is removed as soon as the query finishes and its name is released for saving new snapshots with the same name. This parameter is ignored if the snapshot is saved in the memory mapped file.
 Default: false

- **ALLOW_CONCURRENT_WRITERS** (Boolean)

If this parameter is **true** multiple saver queries can write to the same snapshot contemporaneously. But different writers should write to different time series. Also, saver queries should run inside the same process (i.e., different tick servers or loaders with otq transformers cannot write to the same MEMORY_MAPPED_FILE snapshot concurrently).
 Default: false

- **REMOVE_SNAPSHOT_UPON_START** (Boolean)

If this parameter is **true** the snapshot will be removed at the beginning of the query the next time SAVE_SNAPSHOT is called for the same snapshot. If the parameter is **false** the snapshot with the specified name will be appended to upon the next run of SAVE_SNAPSHOT. There is also the **NOT_SET** option that operates in the same way as **true** for MEMORY snapshots or **false** for MEMORY_MAPPED_FILE snapshots.
 Default: NOT_SET

**Access control:** The event processor cannot be used by default. To enable it, access control should be used.

**Examples:** Saves last 100 ticks under the name SNAPSHOT1 in memory:

SAVE_SNAPSHOT (SNAPSHOT1, 100)

See the SAVE_SNAPSHOT example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, saves ticks, save, global storage, memory mapped file, shmem, snapshot name
