---
name: READ_FROM_RAW
kind: event_processor
category: Other
source: ep_guide/EP/READ_FROM_RAW.htm
---

# READ_FROM_RAW

**Type:** Other

**Description:** Reads the raw data as ticks. It supports both native raw data format and RT format. For the native format the ticks correspond to the tick descriptor in the raw data file. For RT format, the ticks have the following fields:

- FID
- LONG_VAL
- DOUBLE_VAL
- STRING_VAL
- REAL_STRING_VALUE_SIZE
- MESSAGE_TYPE
- DELIMITER

For RT format, the CONVERT_ALL_VALUES_TO_STRINGS parameter is supported, in which case the output would become FID, STRING_VAL, REAL_STRING_VALUE_SIZE, MESSAGE_TYPE, DELIMITER.
 The DELIMITER field indicates the end of the message. The end of each message is set to 'D'. For this tick, other fields will be the defaults: NAN for double, 0 for long, "" for string, and FID=0.

Also normalized output is allowed for RT format. For producing this, normalization configuration files should be specified in the NORMALIZATION_CONFIG_DIR input parameter.

The database name is taken from symbols. For executing all symbols, <db_name>:: symbol should be queried. If all symbols are queried, then either the MOUNT or FILENAME parameter should be set with the proper value. In this case, SYMBOL_NAME and TICK_TYPE fields will be added to the tick, which will contain the symbol name and tick type, respectively. For native data, the CORRECTING_FLAG field will be added for all cases, which will be non-empty for correction ticks and will contain 'X' for cancel, 'C' for correct, and 'I' for insert messages.

Python class name: ReadFromRaw

**Input:** None.

**Output:** A time series of ticks.

**Parameters:**

- **RAW_DATA_TYPE** (enum)

The format of data. Possible values are **native** and **RT**.
 Default: native

- **MOUNT** (string)

The name of the mount. The value is optional -- all mounts will be read if not specified. Note that either the MOUNT or FILENAME input parameter can be specified.

- **LOCATION** (string)

The raw data location within the database.
 Default: PRIMARY

- **FILENAME** (string)

The raw data file name, including the entire path. This value is optional. Note that either the MOUNT or FILENAME input parameter can be specified.

- **MAX_SYMBOL_NAME_SIZE** (numeric)

When the queried symbol is <db_name>:: then all symbols are queried and the SYMBOL_NAME field is added to the tick. This parameter defines the size of this field.
 Default: 40

- **TICK_TYPES** (string)

This can contain a comma-separated list of tick types or the special value ALL_TICK_TYPES. It is used only when the symbol name is in the form <db_name>::. When it is empty only ticks with a bound tick type will be propagated. When a comma-separated list is set, ticks with the selected tick types, and ALL_TICK_TYPES ticks for all tick types, will be propagated.

- **FIELDS** (string)

This can contain a comma-separated list of field names or the special value ONLY_TIMESTAMP. It is used only when the symbol name is in the form <db_name>::. When it is empty all fields will be propagated. If there is a specified list, only selected fields from that list, as well as SYMBOL_NAME, TICK_TYPE, and CORRECTING_FLAG fields, will be propagated. If ONLY_TIMESTAMP is selected only SYMBOL_NAME, TICK_TYPE, and CORRECTING_FLAG fields will be propagated.

- **CONVERT_ALL_VALUES_TO_STRINGS** (Boolean)

Used only for RT format, when normalization is not chosen. If it is set to "true" for RT, the output tick has the following fields:

 - FID, STRING_VAL
 - REAL_STRING_VALUE_SIZE
 - MESSAGE_TYPE
 - DELIMITER

 Default: false
- **MAX_STRING_VALUE_SIZE** (numeric)

Used only for RT format, when normalization is not chosen. Defines the max size for the STRING_VAL field. The real size of the string value is shown in REAL_STRING_VALUE_SIZE field.
 Default: 64

- **DOUBLE_PRECISION** (numeric)

Used only for RT format, when normalization is not chosen and CONVERT_ALL_VALUES_TO_STRINGS is set to true. Set the precision for DOUBLE_VAL field.
 Default: 6

- **NORMALIZATION_CONFIG_DIR** (string)

Used only for RT format. If it is set, normalization is done for RT messages and this parameter specifies the location of normalization configuration files.

- **PREPEND_IMAGE** (Boolean)

Used only for RT format, when normalization is not chosen. If set to "true" and the image does not fall into the queried interval, it prepends the current image and status before the message.
 Default: false

- **SHOW_PER_MOUNT_EVENTS** (Boolean)

Used only for RT format when normalization is not chosen. If set to true, the _PER_MOUNT_EVENTS symbol name should be added in the symbols list and all messages without the symbol name will be shown under this symbol name. If this parameter is chosen and _PER_MOUNT_EVENTS is not added, then an error will appear. For all symbols being queried, when the symbol name is <db_name>::, _PER_MOUNT_EVENTS should not be mentioned, and in the output, _PER_MOUNT_EVENTS will be added automatically for messages without symbols in the SYMBOL_NAME field. This parameter can be used only when either the MOUNT or FILENAME parameter is set.
 Default: false

- **POLLING_INTERVAL** (numeric)

Used in cep queries. Specifies polling interval(in milliseconds) for the underlying raw data reader.
 Default: raw source specific(typically 100msec)

- **MAX_INACTIVITY_INTERVAL** (numeric)

Specifies maximal mount inactivity interval in seconds.
 Default: 5

- **ADDED_FIELD_NAME_SUFFIX** (string)

The suffix to add to the names of additional fields (that is, SYMBOL_NAME, TICK_TYPE, and CORRECTING_FLAG).
 Default: empty

- **SINGLE_FID_MSG_FORMAT_FILE** (string)

Can only be specified together with MSG_TYPE. If both are specified, we treat the raw data to have "full msg in single fid" format (e.g.kafka_native_collector_realtime with convert_msgs_to_ticks set to false, or a custom collector that creates raw data files with full message in a single fid).
 Currently supported formats are CSV, JSON, XML, PROTOBUF, AVRO, and SBE, with following format file descriptions correspondingly: ascii format description file, json format description file, xml format description file, protobuf format description file, avro format description file and sbe format description file.
- **MSG_TYPE** (enum)

Can only be specified together with SINGLE_FID_MSG_FORMAT_FILE. If both are specified, we treat the raw data to have "full msg in single fid" format.
 Possible values are **CSV**, **JSON**, **XML**, **PROTOBUF** and **AVRO**.

**Access control:**

In order to use this event processor, access control must be configured (refer to the OneTick Installation and Administration Guide).

**Examples:** Reads raw data files from PRIMARY location for mount1:

READ_FROM_RAW(MOUNT=mount1)

See the READ_FROM_RAW example in OTHER_EXAMPLES.otq.

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Read.Data, raw, file, native, RT
