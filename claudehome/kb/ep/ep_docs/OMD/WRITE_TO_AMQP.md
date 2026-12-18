---
name: WRITE_TO_AMQP
kind: event_processor
category: Output Adapter
source: ep_guide/EP/OMD/WRITE_TO_AMQP.htm
---

# WRITE_TO_AMQP

**Type:** Output Adapter

**Description:** Publishes incoming ticks to AMQP broker. To use this event processor you should set the LOAD_AMQP configuration variable by adding it to the main configuration file as follows:

LOAD_AMQP=true

Python class name: Omd_writeToAmqp

**Input:** A time series of ticks

**Output:** A time series of ticks or none

**Parameters:**

- **PROPAGATE_TICKS** (Boolean)

Switches on the propagation of ticks. If set to true, ticks will be propagated.
 Default: true

- **BROKER_ADDRESS** (string)

The address of the broker, represented as host:port.

- **TARGET_ADDRESS** (string)

The target in AMQP broker to collect data from.

- **AMQP_VERSION** (string)

The AMQP version. Valid values are: amqp0-10 and amqp1.0
 Default: amqp1.0

- **ASYNCH_PUBLISHING** (Boolean)

Specifies whether asynchronous publishing is enabled or not.
 Default: true

- **CONNECTION_OPTIONS** (opt1=val1,opt2=val2,..,optK=valK})

Represents a list of options for the connection to the broker.
 To see a complete list of the available connection options, see the AMQP Collector documentation.

- **MSG_FORMAT** (enum)

Specifies the output format: NAME_VALUE_PAIRS or STRING_VAL_OF_SINGLE_FIELD.
 In case of NAME_VALUE_PAIRS, each tick is converted into a sequence of name-value pairs.
 In case of STRING_VAL_OF_SINGLE_FIELD the single field of the tick will be converted into string.EP throws an exception when gets ticks that consist of more than one field.
 Default: NAME_VALUE_PAIRS

- **AUTHENTICATION_METHOD** (enum)

Specifies the authentication method to be used to establish the connection to the broker. Valid values are: none.
 Default: none

[Output Adapters](../_reference/OutputAdapters.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
