---
name: WRITE_TO_SOLACE
kind: event_processor
category: Output Adapter
source: ep_guide/EP/OMD/WRITE_TO_SOLACE.htm
---

# WRITE_TO_SOLACE

**Type:** Output Adapter

**Description:** Publishes incoming ticks to a Solace broker.

Python class name: Omd_writeToSolace

**Input:** A time series of ticks

**Output:** A time series of ticks or none

**Parameters:**

- **PROPAGATE_TICKS** (Boolean)

Switches on the propagation of ticks. If set to true, ticks are propagated.
 Default: true

- **HOSTNAME** (string)

The IP address (or host name) to connect to.

- **VPN** (string)

The name of the Message VPN to attempt to join when connecting to the broker.

- **USERNAME** (string)

The username required for authentication.

- **PASSWORD** (string)

The password required for authentication.

- **ENDPOINT** (string)

Endpoint name, depending on used DELIVERY_MODE this is either topic name(DIRECT mode is used) or queue name(GUARANTEED mode is used).

- **DELIVERY_MODE** (enum)

Specifies the delivery mode: DIRECT or GUARANTEED.

- **MSG_FORMAT** (enum)

Specifies the output format: NAME_VALUE_PAIRS , BINARY or STRING_VAL_OF_SINGLE_FIELD.
 In case of NAME_VALUE_PAIRS, each tick is converted into a sequence of name-value pairs.
 In case of BINARY, ticks are sent in binary format with occasional tick descriptor submissions. This format is required if the subscriber is OneTick application. If another application is going to subscribe for the published data, NAME_VALUE_PAIRS should be used to receive self-descriptive ticks.
 In case of STRING_VAL_OF_SINGLE_FIELD the single field of the tick will be converted into string.EP throws an exception when gets ticks that consist of more than one field.
 Note that BINARY format provides better performance. Default: NAME_VALUE_PAIRS

- **TICK_DESCRIPTOR_RESEND_INTERVAL** (int64)

Sets an interval to resend tick descriptor for each time series.

[Output Adapters](../_reference/OutputAdapters.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
