---
name: WRITE_TO_KAFKA
kind: event_processor
category: Output Adapter
source: ep_guide/EP/OMD/WRITE_TO_KAFKA.htm
---

# WRITE_TO_KAFKA

**Type:** Output Adapter

**Description:** Publishes incoming ticks to a kafka broker.

To be able to run it, the following entry needs to be added to the main configuration file:

LOAD_KAFKA=true

Python class name: Omd_writeToKafka

**Input:** A time series of ticks

**Output:** A time series of ticks or none.

**Parameters:**

- **MSG_FORMAT** (enum)

Specifies the output format: NAME_VALUE_PAIRS, BINARY, STRING_VAL_OF_SINGLE_FIELD, PROTOBUF, or AVRO.
 In case of NAME_VALUE_PAIRS, each tick is converted into a sequence of name-value pairs (FIELD_NAME=FIELD_VALUE), separated by pipe.
 In case of BINARY, ticks are sent in binary format with occasional tick descriptor submissions. This format is required if the subscriber is OneTick application. If another application is going to subscribe for the published data, NAME_VALUE_PAIRS should be used to receive self-descriptive ticks.
 In case of STRING_VAL_OF_SINGLE_FIELD the single field of the tick will be converted into string.EP throws an exception when gets ticks that consist of more than one field.
 In case of PROTOBUF, ticks are sent in Google Protobuf format.
 In case of AVRO, ticks are sent in Avro format. Note, that for fields, representing OneTick nanosecond granularity timestamps, only millisecond parts are converted to Avro long values and sub-millisecond parts are truncated. In order to retain sub-millisecond parts, nanosecond granularity timestamps must first be converted to OneTick long values.

 Note that BINARY format provides better performance. Default: NAME_VALUE_PAIRS
- **PROPAGATE_TICKS** (Boolean)

Switches on the propagation of ticks. If set to true, ticks are propagated.
 Default: true

- **BROKER_LIST** (string)

The addresses of the brokers, represented as host1:port1,host2:port2,.... This sets the value of the kafka global configuration option metadata.broker.list.

- **PRODUCE_KEY** (expression)

Specifies the value that should be used as a key. Possible values are expression or empty field.
 If field is not empty the result of the expression will be set as a key.
 If field is empty SYMBOL_NAME will be set as a key

- **TOPIC** (string)

Specifies the value that should be used as a topic name. Possible values are DB_NAME, SYMBOL_NAME, CUSTOM and CUSTOM_TOPIC_NAME_EXPR.
 Default: DB_NAME

- **USER** (string)

The user name used to connect to kafka broker. This sets the value of the kafka global configuration option sasl.username.

- **PASSWORD** (string)

The password used to connect to kafka broker. This sets the value of the kafka global configuration option sasl.password.

- **CONNECTION_PROPERTIES** (string)

Specifies additional properties to be set for kafka global configuration in format property1=value1,property2=value2..., for full list of available values refer to this link https://kafka.apache.org/documentation/#producerconfigs .

- **CUSTOM_TOPIC_NAME**

Sets a custom name as a topic if the CUSTOM value is used for the **TOPIC** parameter. .
 If the CUSTOM_TOPIC_NAME_EXPR value is specified for the **TOPIC** parameter, then value of this parameter must be an expression and result of this expression will be set as a topic .

- **PARTITION**

Specifies the partition to produce.

- **TICK_DESCRIPTOR_RESEND_INTERVAL**

Sets an interval to resend tick descriptor for each time series.

- **SCHEMA_FILE**

The file, containing schemas of protobuf or avro messages. Required, if **MSG_FORMAT** is PROTOBUF or AVRO.

For AVRO and PROTOBUF the special value CONFLUENT_SCHEMA_REPOSITORY can be used instead of a local file to serialize against a schema stored in a Confluent Schema Registry. In that case **SCHEMA_ID** must be specified, the registry address is taken from the CONFLUENT_SCHEMA_REGISTRY_ADDRESS main config variable.

- **SCHEMA_ID**

The Confluent Schema Registry id of the schema to serialize against. Required (and only used) when **SCHEMA_FILE** is set to CONFLUENT_SCHEMA_REPOSITORY (supported for AVRO and PROTOBUF).

- **REPORT_KAFKA_LOG_EVENTS**

If specified, all log events received from Kafka library will be logged.

**Notes:**

1. Kafka message header TICK_TYPE is added to all sent Kafka messages. with its value set to that of the input field TICK_TYPE, if present, or to the value of the pseudo-column _TICK_TYPE.
2. Kafka message header SYMBOL_NAME is added to all sent Kafka messages. with its value set to that of the value of the pseudo-column _SYMBOL_NAME, if that value is not empty, and to _EMPTY_ otherwise.

[OutputAdapters](../_reference/OutputAdapters.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
