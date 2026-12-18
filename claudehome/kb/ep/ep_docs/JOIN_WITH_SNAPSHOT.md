---
name: JOIN_WITH_SNAPSHOT
kind: event_processor
category: Guide
source: ep_guide/EP/JOIN_WITH_SNAPSHOT.htm
---

# JOIN_WITH_SNAPSHOT

**Type**: Join

**Description**: Joins every input tick with the ticks from snapshot.

An output tick is formed by joining the respective input tick with the snapshot ticks. To avoid name collisions, field names of resulting ticks are optionally prefixed with the value of the **PREFIX_FOR_OUTPUT_TICKS** parameter (see below).

Python class name: JoinWithSnapshot

**Input**: A time series of ticks.

**Output**: A time series of ticks.

**Parameters**:

- **SNAPSHOT_NAME** (expression)

The snapshot name that was specified in [SAVE_SNAPSHOT](SAVE_SNAPSHOT.md) as a SNAPSHOT_NAME during saving.

- **SNAPSHOT_STORAGE** (expression)

This parameter specifies the place of storage of the snapshot. Possible options are:

 - **MEMORY**

The snapshot is stored in the dynamic (heap) memory of the process that ran (or is still running) the [SAVE_SNAPSHOT](SAVE_SNAPSHOT.md) EP for the snapshot.

 - **MEMORY_MAPPED_FILE**

The snapshot is stored in a memory mapped file. For each symbol to get the location of the snapshot in the file system, READ_SNAPSHOT looks at the SAVE_SNAPSHOT_DIR parameter value in the locator section for the database of the symbol.

 Default: MEMORY
- **ALLOW_SNAPSHOT_ABSENCE** (expression)

If specified, the EP does not display an error about a missing snapshot if the snapshot has not been saved or is still being saved.
 Default: false

- **JOIN_KEYS** (expression)

A list of comma-separated names of attributes. A non-empty list causes input ticks to be joined only if all of them have matching values for all specified attributes. Currently, these fields need to match with GROUP_BY fields of the corresponding snapshot.
 Default: empty

- **SYMBOL_NAME_IN_SNAPSHOT** (expression)

Expression that evaluates to a string containing symbol name. Specified expression is reevaluated upon the arrival of each tick. If this parameter is empty, the input symbol name is used.
 Default: empty

- **DATABASE** (expression)

The database to read the snapshot. If not specified database from the symbol is used.
 Default: empty

- **DEFAULT_FIELDS_FOR_OUTER_JOIN** (expression)

A comma-separated list of fields in the following format: FIELD_1 [TYPE_1]=EXPR_1, FIELD_2 [TYPE_2]=EXPR_2, ... , FIELD_N [TYPE_N]=EXPR_N, which specifies the names and the values of the fields (also, optionally, the field type), used to form ticks to be joined with unmatched input ticks. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **PREFIX_FOR_OUTPUT_TICKS** (string)

The prefix for the names of joined tick fields.
 Default: empty

- **SNAPSHOT_FIELDS ** (string)

Specifies list of fields from the snaphot to join with input ticks. When empty, all fields are included.
 Default: empty

**Examples:**

```
JOIN_WITH_SNAPSHOT(SNAPSHOT_NAME=S1,SNAPSHOT_STORAGE=MEMORY_MAPPED_FILE,PREFIX_FOR_OUTPUT_TICKS="J.")
```

See the join_with_snapshot example in OTHER_EXAMPLES.otq.

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
