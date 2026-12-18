---
name: SHOW_ARCHIVE_STATS
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_ARCHIVE_STATS.htm
---

# SHOW_ARCHIVE_STATS

**Type:** Other

**Description:** This event processor (EP) shows various stats about the queried symbol, as well as an archive as a whole for each day within the queried interval. Accelerator databases are not supported. Memory databases will be ignored even within their life hours. It must be the first (source) EP on the graph.

Python class name: ShowArchiveStats

**Input:** A time series of ticks.

**Output:** Archive stats:

- **COMPRESSION_TYPE** - archive compression type. In older archives native compression flag is not stored, so for example for gzip compression this field may say "GZIP or NATIVE_PLUS_GZIP". The meta_data_upgrader.exe tool can be used to determine and inject that information in such cases in order to get a more precise result in this field.
- **TIME_RANGE_VALIDITY** - whether lowest and highest loaded timestamps (see below) are known. Like native compression flag, this information is missing in older archives and can be added using meta_data_upgrader tool.
- **LOWEST_LOADED_DATETIME** - the lowest loaded timestamp for the queried interval (across all symbols)
- **HIGHEST_LOADED_DATETIME** - the highest loaded timestamp for the queried interval (across all symbols)
- **TOTAL_TICKS** - the number of ticks for the queried interval (across all symbols). Also missing in older archives and can be added using meta_data_upgrader. If not available, -1 will be returned
- **SYMBOL_DATA_SIZE** - the size of the symbol in archive in bytes. This information is also missing in older archives, however the other options, it cannot later be added. In such cases -1 will be returned.
- **TOTAL_SYMBOLS** - the number of symbols for the queried interval
- **TOTAL_SIZE** - archive size in bytes for the queried interval (including the garbage potentially accumulated during appends).
- **ARCHIVE_MODIFICATION_TIME** - the latest modification time of the archive.

**Parameters:** There are no parameters for this event processor.

**Examples:** Shows archive stats:

SHOW_ARCHIVE_STATS()

See the SHOW_ARCHIVE_STATS example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: DB, time ranges, time, ranges, archive, statistics, compression, compression type
