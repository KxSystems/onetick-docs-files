---
name: FORMAT_TICK
kind: event_processor
category: Transformers
source: ep_guide/EP/FORMAT_TICK.htm
---

# FORMAT_TICK

**Type:** Transformers

**Description:**

In case if **MSG_FORMAT** is set to one of CSV, JSON, XML, PROTOBUF, AVRO, SBE, or FIX, input ticks are transformed into their representations in the specified format so, that further they can be fed directly into the **WRITE_TO_KAFKA** EP. Transformed ticks have a single field with name FORMATTED_TICK, whose value is the representation of the input tick in the specified format.

In case if **MSG_FORMAT** is set to one of PROTOBUF_SCHEMA, AVRO_SCHEMA, or SBE_SCHEMA,  a single output tick is produced. In case of Protobuf and Avro, this output tick carries, in text format, the list of Protobuf or Avro schemas, each item in that list corresponding to one of the input tick schemas (descriptors, in OneTick terminology). In case of SBE_SCHEMA, this single output tick will contain the **Intermediate Representation(IR)** of the SBE schema. For all of PROTOBUF_SCHEMA, AVRO_SCHEMA, and SBE_SCHEMA, the output tick has a single field, called SCHEMA. The contents of this field are identical to those one would have in the Protobuf schema file, Avro schema file, or SBE IR file. Note that the input tick descriptors are grouped together across all input symbols, so that the output tick is produced for only one of them, regardless of whether concurrency and/or batching options are specified or not. Moreover, the input symbol for which the output tick is produced is chosen in a non-deterministic way, although in most cases it will be the last symbol. Concurrency and batching on the client side, however, may still result in multiple output ticks to be produced.

If **MSG_FORMAT** is set to one of PROTOBUF, AVRO, SBE, PROTOBUF_SCHEMA, AVRO_SCHEMA, or SBE_SCHEMA, names for schemas corresponding to input tick descriptors are picked up either from the TICK_TYPE field, if any, or, if no such field is present, then from the tick type bound to the EP. In the latter case, if the bound tick type is empty, **FORMAT_TICK** will check if there is only one schema in the **FORMAT_FILE**. If so, the transformation will be done based on it. Otherwise, an error will be generated.

Python class name: FormatTick

**Input:** A time series of ticks

**Output:** A time series of ticks or none

**Parameters:**

- **MSG_FORMAT** (enum)

Specifies the output format: CSV, JSON, XML, PROTOBUF, AVRO, SBE, PROTOBUF_SCHEMA, AVRO_SCHEMA, or SBE_SCHEMA
 In case of CSV, each tick is converted into a sequence of values (FIELD_VALUE1,FIELD_VALUE2, ...).
 In case of JSON, ticks are converted to json strings ({"FIELD_NAME1":FIELD_VALUE1,"FIELD_NAME2":FIELD_VALUE2 ...}).
 In case of XML, ticks are converted to xml strings (<tick> <FIELD_NAME1>FIELD_VALUE1</FIELD_NAME1> <FIELD_NAME2>FIELD_VALUE2</FIELD_NAME2> ... </tick>).
 In case of PROTOBUF, ticks are converted to strings in google Protobuf format.
 In case of AVRO, ticks are converted to strings in Avro format.
 In case of SBE, ticks are converted to strings in SBE format.
 In case of FIX, ticks are converted to strings in FIX format.
 Note, that for fields, representing OneTick nanosecond granularity timestamps, only millisecond parts are converted to Avro long values and sub-millisecond parts are truncated. In order to retain sub-millisecond parts, nanosecond granularity timestamps must first be converted to OneTick long values.

- **FORMAT_FILE**

The file, containing schemas for the corresponding types specified in the **MSG_FORMAT**. Required, if **MSG_FORMAT** is set to PROTOBUF, AVRO, SBE, or FIX. In case of SBE, the file pointed to by this parameter should be in the **Intermediate Representation(IR)** format. For FIX, this parameter should point to the file one would specify for the FIX_PUBLISHER_FIELD_FID_MAP configuration parameter (for more information about the parameter, please refer here). The value of this parameter is required to be empty, if **MSG_FORMAT** is set to PROTOBUF_SCHEMA, AVRO_SCHEMA, or SBE_SCHEMA. The set of directories specified in the parameter CSV_FILE_PATH in the OneTick configuration file are also being searched for the file if the value of this parameter is a relative path.

When run on a tick server with TICK_SERVER_CSV_CACHE_DIR OneTick configuration variable pointing to some local directory, FORMAT_TICK EP will make an attempt to fetch the format file from the client host, in case if the file is not found locally.

Special value CONFLUENT_SCHEMA_REPOSITORY must be specified if using the confluent schema registry as the source of PROTOBUF or AVRO schemas, in this case Schema Registry address is taken from CONFLUENT_SCHEMA_REGISTRY_ADDRESS configuration variable.

- **SCHEMA_ID**

Schema id of PROTOBUF or AVRO schemas stored in Confluent Schema Registry(non-negative integer value).

- **PREPEND_MESSAGE_SIZE**

Adds the message size at the beginning of each message, works only when **MSG_FORMAT** is set to PROTOBUF.

- **ADD_SYMBOL_NAME**

 Works only when MSG_FORMAT is set to PROTOBUF_SCHEMA SBE_SCHEMA PROTOBUF or SBE. If set to true, then the following will happen:
 In case of PROTOBUF_SCHEMA, adds the symbol_name field to the proto file.
 In case of SBE_SCHEMA, adds the symbol_name field to the IR file.
 In case of PROTOBUF, adds the symbol_name field to the proto message.
 In case of SBE, adds the symbol_name field to the SBE message.

### More on SBE

**OneTick SBE** defines special composites which will represent different tick fields(in particular, timestamps and varstrings) in SBE format. **IR** generation will be performed using these composites as well. The composites provided below must be used to successfully perform encoding:

- **varString** - represents TYPE_VARSTRING type fields

```
<composite name="varString" description="Variable-length string."> 	<type name="length" primitiveType="uint32" maxValue="1073741824"/> 	<type name="varData" primitiveType="uint8" length="0"/></composite>
```

- **UTCTimestamp** - can represent one of the TYPE_TIME_NSEC64, TYPE_TIME_MSEC64, TYPE_TIME32, TYPE_MSEC_DAY_OFFSET type fields. To be able to indicate the timestamp precision, a special unit encoding will be added after the actual timestamp value, which may have one of the valus specified in the special **enum** TimeUnit. Optionally, it is allowed to store OneTick timestamp values in raw UINT64 SBE type value, however, it is not recommended. If such conversion is detected, SBE will log a warning about that.

```
<enum name="TimeUnit" encodingType="uint8">	<validValue name="second">0</validValue>	<validValue name="millisecond">3</validValue>	<validValue name="microsecond">6</validValue>	<validValue name="nanosecond">9</validValue></enum><composite name="UTCTimestamp" description="UTC timestamp with precision on the wire">	<type name="time" primitiveType="uint64" />	<type name="unit" primitiveType="uint8" /></composite><composite name="UTCTimestampSecs" description="UTC timestamp with precision on the wire">	<type name="time" primitiveType="uint64" />	<type name="unit" primitiveType="uint8" presence="constant" valueRef="TimeUnit.second" /></composite><composite name="UTCTimestampMillis" description="UTC timestamp with precision on the wire">	<type name="time" primitiveType="uint64" />	<type name="unit" primitiveType="uint8" presence="constant" valueRef="TimeUnit.millisecond" /></composite><composite name="UTCTimestampMicros" description="UTC timestamp with precision on the wire">	<type name="time" primitiveType="uint64" />	<type name="unit" primitiveType="uint8" presence="constant" valueRef="TimeUnit.microsecond" /></composite><composite name="UTCTimestampNanos" description="UTC timestamp with precision on the wire">	<type name="time" primitiveType="uint64" />	<type name="unit" primitiveType="uint8" presence="constant" valueRef="TimeUnit.nanosecond" /></composite>
```

### More on FIX

To understand how the **NaN** and **empty** values are being processed in the **OneTick FIX**, please refer to OneTick Fix Publisher documentation.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
