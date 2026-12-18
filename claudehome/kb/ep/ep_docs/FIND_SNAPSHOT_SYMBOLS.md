---
name: FIND_SNAPSHOT_SYMBOLS
kind: event_processor
category: Other
source: ep_guide/EP/FIND_SNAPSHOT_SYMBOLS.htm
---

# FIND_SNAPSHOT_SYMBOLS

**Type:** Other

**Description:** Takes snapshot's name and storage type and produces a union of all symbols in the snapshot. It also optionally translates the symbols into a user-specified symbology and propagates those that match a specified name pattern as a tick with a single field: SYMBOL_NAME.

If symbol name translation is performed, symbol names in native snapshot can optionally be propagated as another tick field: ORIGINAL_SYMBOL_NAME, in which case symbols with missing translations are also propagated. Symbol name translation is performed as of the query symbol date and requires the reference database to be configured.

The name of the database to query is extracted from the input symbol. For example, if an input symbol is TAQ::, the symbols from the TAQ database will be returned.

The PATTERN parameter can contain the special characters **%** (matches any number of characters) and **_** (matches any character). For example, the pattern I_M% returns any symbol beginning with I and has M as its third letter.

If the DISCARD_ON_MATCH parameter is set to true, the names that do not match the pattern will be propagated.

The timestamps of the ticks created by FIND_SNAPSHOT_SYMBOLS are set to the start time of the query.

This event processor must be an input node of the graph, since it generates ticks.

Python class name: FindSnapshotSymbols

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

The snapshot is stored in a memory mapped file. For each symbol to get the location of the snapshot in the file system, FIND_SNAPSHOT_SYMBOLS looks at the SAVE_SNAPSHOT_DIR parameter value in the locator section for the database of the symbol.
 Default: MEMORY

- **PATTERN** (string)

The pattern for symbol selection. It can contain special characters **%** (matches any number of characters) and **_** (matches any character). To avoid this special interpretation of characters **%** and **_**,the **\** character must be added in front of them. Note that if symbol name translation is required, translated rather than original symbol names are checked to match the name pattern.

- **SYMBOLOGY** (string)

The destination symbology for a symbol name translation, the latter being performed, if destination symbology is not empty and is different from that of the queried database.
 Default: empty

- **SHOW_ORIGINAL_SYMBOLS** (Boolean)

Switches original symbol name propagation as a tick field after symbol name translation is performed. Note that if this parameter is set to true, database symbols with missing translations are also propagated.
 Default: false

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: DB, symbol aggregation, metadata, start time, end time, group, symbols
