---
name: WRITE_TO_PARQUET
kind: event_processor
category: OutputAdapter
source: ep_guide/EP/WRITE_TO_PARQUET.htm
---

# WRITE_TO_PARQUET

**Type:** OutputAdapter

**Description:** Writes the input tick series to parquet data file. This event processor (EP) also propagates input ticks if the **PROPAGATE_TICKS** parameter is set to TRUE.
 Input must not have field 'time' as that field will also be added by the EP in the resulting file(s)
 Setting PARTITIONING_KEYS parameter or ending OUTPUT_PATH with a path separator ('/' or '\') will switch this EP to **partitioned mode**.
 In non-partitioned mode, if the path points to a file that already exists, it will be overwritten.
 When partitioning is active : If the target directory (or, when partitioning keys are used, any of its partitions) already exists, its contents will be overwritten once per query; several WRITE_TO_PARQUET EPs of the same query may write to the same directory without overwriting each other. Key fields and their string values will be automatically uri-encoded to avoid conflicts with filesystem naming rules.
Pseudofields '_SYMBOL_NAME' and '_TICK_TYPE' may be used as PARTITIONING_KEYS and will be added to the schema automatically.
 Since WRITE_TO_PARQUET cannot guarantee that the order in which ticks arrive will be the same as the order in which data will be submitted to the files, in queries with more than one symbol, this EP must either partition by '_SYMBOL_NAME' or have its input merged.
 For type conversions, refer to parquet_archives.html

When this EP is marked as a local-processing node and has no outputs (it is a terminal sink), it can be executed on the client machine without a local license. This allows reading data from a remote Tick Server and writing the result to parquet on the local machine.

**Input:** A time series of ticks.

**Output:** A time series of ticks or none.

**Parameters:**

- **OUTPUT_PATH** (String)

Partitioned : Path to the root directory of the parquet files.
 Non-partitioned : Path to the parquet file.
 Setting the same path in multiple WRITE_TO_PARQUET EPs in the same query is only allowed for partitioned mode.

Following paths are supported:

 - local path
 - OneTick supports object cloud storage paths like Amazon S3, Google Cloud Storage, Azure Blob Storage.

 For more information about feature support and limitations please see Parquet Archive on cloud object storage document.

 Cannot be empty

- **COMPRESSION_TYPE** (String)

Compression algorithm used when writing the parquet files.
 Supported values: NONE, SNAPPY, GZIP, LZ4, ZSTD
 Default: SNAPPY

- **MEMORY_THRESHOLD** (Float)

How much, in Megabytes, WRITE_TO_PARQUET will store per thread before passing ticks to be written.
 Default: 50

- **PARTITIONING_KEYS** (String)

Comma-separated list of fields to be used as keys for partitioning.

- **PROPAGATE_INPUT_TICKS** (Boolean)

Switches propagation of the ticks. If set to true, ticks will be propagated.
 Default: false

- **FIELDS_FOR_DISABLED_DICTIONARY_ENCODING** (String)

Comma-separated list of fields for which dictionary encoding should be disabled.
 By default, dictionary encoding is enabled for all fields.

 **Note:** This parameter can only be used if **PARTITIONING_KEYS** is specified.

[OutputAdapters](_reference/OutputAdapters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Write.Data, file, input
