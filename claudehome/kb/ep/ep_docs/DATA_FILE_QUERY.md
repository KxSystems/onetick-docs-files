---
name: DATA_FILE_QUERY
kind: event_processor
category: Other
source: ep_guide/EP/DATA_FILE_QUERY.htm
---

# DATA_FILE_QUERY

**Type:** Other

**Description:** Reads data streams, in supported formats, from file or file content, processes these streams to generate ticks, and queries the result against a list of symbols.
 Continuous processing (CEP) of the data file currently is not supported.

**Note:** The EP is supported only on 64-bit Windows/Linux platforms. It is not supported in VS2013 Windows builds.

Python class name: DataFileQuery

**Input:** None

**Output:** A time series of ticks

**Parameters:**

- MSG_FORMAT (string)

Specifies the input format: ARROW, JSON, PROTOBUF

The JSON and PROTOBUF formats support various types of compression provided by libarchive and allow reading from cloud storage services like S3, Azure Blob Storage (AZBLOB), and Google Cloud Storage (GCS).

For the PROTOBUF format the input must consist of varint-length-delimited protobuf messages, as described in the OneTick Protobuf Loaders documentation. The reading mode is selected by the use_normalization property of the protobuf format description file specified via FORMAT_FILE: when it is true, the messages are routed through the normalization configuration specified via CONFIG_DIR; when it is absent or false, ticks are built directly from the field definition file (see Field-definition mode) and CONFIG_DIR is not used.

Note: to filter rows per symbol (see SYMBOL_NAME_FIELD), the produced ticks must contain the symbol name field, so it must be mapped by the normalization configuration or listed in the field definition file.

- **FILE** (string)

Specifies the path of the file to process.
 The parameter DATA_FILE_PATH in the OneTick configuration file specifies the set of directories where DATA_FILE_QUERY looks for the file if the value of this parameter is a relative path to this file.

 When run on a tick server with TICK_SERVER_DATA_CACHE_DIR OneTick configuration variable pointing to some local directory, DATA_FILE_QUERY EP will make an attempt to fetch the file from the client host, in case if the file is not found locally. Fetched files are cached in the directory, pointed by TICK_SERVER_DATA_CACHE_DIR variable.

 To use AWS S3 file system paths, the AWS_ACCESS_KEY_ID and AWS_SECRET_ACCESS_KEY environment variables must be set.
 Note: Currently, AWS S3 is supported only for the ARROW format.

- **SYMBOL_NAME_FIELD** (string)

Defines the field expected to contain the symbol name. Its data type should be either string or varstring. When one or more symbols are associated with the query or this EP, only rows corresponding to those symbols will be transmitted.
 Default value: SYMBOL_NAME.

- **SYMBOLOGY** (string)

SYMBOLOGY of symbol names (values of SYMBOL_NAME_FIELD) of the data file. If specified, in order to find correct time series in the file for query symbol the EP will first find synonym[s] of this symbols in the specified symbology using reference database. Then it will find the history of this new symbol for the query interval and finally will query the data file using the symbol names from history.

- **TIMESTAMP_COLUMN** (string)

Specifies the field that is expected to hold the timestamp. In case of MSG_FORMAT=ARROW, Arrow type of this field must be DATE64 type, TIMESTAMP type or INT64 type with metadata "TIMESTAMP_TYPE=NANO/MILLI". If provided, the value of this field will be used to set the timestamps for the ticks.

- **TIME_ASSIGNMENT** (enum)

Specifies that the timestamps for the ticks are set to either the start_time or end_time of the query.
 Note: This functionality works only if the TIMESTAMP_COLUMN parameter is not specified.
 Default value: _END_TIME.

- **FILE_CONTENTS** (string)

If not empty, the EP treats its value as a stream from which it should read and construct ticks. The FILE parameter should be omitted as it is not used.

Default value: <empty>

- **FORMAT_FILE** (string)

Specifies the absolute path of the message format file. This parameter applies only to the JSON and PROTOBUF msg formats and is mandatory for both. For PROTOBUF it points to the protobuf format description file, whose use_normalization property selects the reading mode (see MSG_FORMAT).

- **CONFIG_DIR** (string)

Specifies the directory of the normalization file. This parameter applies only to the JSON and PROTOBUF msg formats. For JSON it is mandatory. For PROTOBUF it is mandatory in normalization mode (use_normalization=true in the format file) and is not used in field-definition mode.

**Examples**:

DATA_FILE_QUERY(MSG_FORMAT=JSON,FILE=/path/of/the/data_file,FORMAT_FILE=path/of/the/format_file,CONFIG_DIR =path/of/the/config_dir)

DATA_FILE_QUERY(TIMESTAMP_COLUMN="_TIMESTAMP", FILE_CONTENTS=eval("$otq_dir/get_file_content.otq","filename=$data_dir/arrow_file.arrow"))

DATA_FILE_QUERY(MSG_FORMAT=PROTOBUF,FILE=/path/of/the/data_file,FORMAT_FILE=/path/of/the/format_file,CONFIG_DIR=/path/of/the/config_dir)

DATA_FILE_QUERY(MSG_FORMAT=PROTOBUF,FILE=/path/of/the/data_file,FORMAT_FILE=/path/of/the/field_def_format_file)

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
