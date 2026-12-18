---
name: READ_FROM_PARQUET
kind: event_processor
category: Other
source: ep_guide/EP/READ_FROM_PARQUET.htm
---

# READ_FROM_PARQUET

**Type:** Other

**Description:** Converts each row of the given Parquet file into a tick and propagates only those that are satisfying the **WHERE** criterion. Column names of the Parquet file are used to name the tick fields.

In case the given Parquet file has a row group statistics, it may be used to skip reading entire row groups, when the row group statistics makes it clear that no row in the group satisfies the **WHERE** clause. This EP can read only flat Parquet files; nested structures are not supported.
 Fields with [reserved names](_reference/Pseudo-fields.md) may be dropped or renamed..
 For type conversions, refer to parquet_archives.html

**Note:** Reading from non-local paths (like s3 buckets) is supported only on 64-bit Windows/Linux platforms.

**Input:** None

**Output:** A time series of ticks

**Parameters:**

- **PARQUET_FILE_PATH** (string, mandatory)

Specifies the path of the Parquet file to read.

Following file paths are supported:

 - local file path
 - URLs (like http://parquetfiles.com/data.parquet). Please note that during execution the whole content of parquet file will be read into memory.
 - HDFS locations (like hdfs://<namenode>:<port>/<hdfs path>)
 - OneTick supports object cloud storage paths like Amazon S3, Google Cloud Storage, Azure Blob Storage.

 For more information about feature support and limitations please see Parquet Archive on cloud object storage document.

 Directories can also be specified, in which case that directory will be interpreted as a partitioned parquet file. All files and folders within the specified directory, except those starting with '.' will be considered part of the parquet dataset.

- **WHERE** (expression)

Specifies a criterion for selecting the ticks to propagate. It is an expression built with Boolean operators AND, OR, and NOT, which accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are represented without quotes, are case-sensitive, and have to be present in the tick. String literals must be wrapped by single or double quotes.

The **WHERE** expression accepts [OneTick built-in functions](_reference/BuiltIn.md). You can also use [OneTick event processors that act as a filter](_reference/Filters.md). Fields of preceding ticks (those corresponding to the Parquet file rows that were already considered and maybe converted/propagated) can also be involved in computations field names are followed by a negative integer index in square brackets, specifying how far to look back (for example, PRICE[-1] or SIZE[-3]). The expression can involve [state variables](_reference/StateVariables.md). You can also use the TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

- **TIME_ASSIGNMENT** (string)

Timestamps of the ticks created by **READ_FROM_PARQUET** are set to the start/end of the query or to the given tick field depending on the **TIME_ASSIGNMENT** parameter. Possible values are _START_TIME, _END_TIME or a field name.
 When a field name is selected, reading will be filtered by query start and end times. If the selected field does not possess timestamp metadata, it will be treated as a nanosecond timestamp
 If set to a field name, that field's values must be in non-descending order.
 Default value: _END_TIME.

- **DISCARD_FIELDS** (string)

A comma-separated list of fields to be discarded from the output ticks.

- **FIELDS** (string)

A comma-separated list of fields to be picked from the output ticks. The opposite to DISCARD_FIELDS.

- **SYMBOL_NAME_FIELD** (string)

Field that is expected to contain the symbol name. When this parameter is set and one or more symbols containing time series (i.e. [dbname]::[time series name] and not just [dbname]::) are bound to the query or to this EP, only rows belonging to those symbols will be propagated.
 When more than one symbols are present, rows will be sent to the appropriate subquery depending on the value of the field specified by this parameter.
 Default value: SYMBOL_NAME OR _SYMBOL_NAME

- **SYMBOLOGY** (string)

SYMBOLOGY of symbol names (values of SYMBOL_NAME_FIELD) of the parquet file. If specified, in order to find correct time series in the file for query symbol the EP will first find synonym[s] of this symbols in the specified symbology using reference database. Then it will find the history of this new symbol for the query interval and finally will query the parquet file using the symbol names from history.

**Examples**:

Convert the rows of the given Parquet file into ticks and propagate all of them:

READ_FROM_PARQUET(PARQUET_FILE_PATH="/path/of/the/parquet/file")

Convert the rows of the given Parquet file into ticks and propagate only those with _TIMESTAMP greater than 20060515 16:50:50.374 (EST5EDT). Use the field _TIMESTAMP to set the timestamps of the ticks and discard the field BID_PRICE:

READ_FROM_PARQUET(PARQUET_FILE_PATH="/path/of/the/parquet/file", TIME_ASSIGNMENT="_TIMESTAMP", WHERE="_TIMESTAMP > PARSE_TIME('%Y%m%d %H:%M:%S.%q', '20060515 16:50:50.374', 'EST5EDT')", DISCARD_FIELDS="BID_PRICE")

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Parquet, columnar, read
