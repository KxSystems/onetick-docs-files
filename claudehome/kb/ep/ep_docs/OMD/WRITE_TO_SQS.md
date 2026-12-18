---
name: WRITE_TO_SQS
kind: event_processor
category: Output Adapter
source: ep_guide/EP/OMD/WRITE_TO_SQS.htm
---

# WRITE_TO_SQS

**Type:** Output Adapter

**Description:** Publishes incoming ticks to an Amazon SQS.

To be able to run it, the following entry needs to be added to the main configuration file:

LOAD_SQS=true

**Input:** A time series of ticks

**Output:** A time series of ticks or none

**Parameters:**

- **PROPAGATE_TICKS** (Boolean)

Switches on the propagation of ticks. If set to true, ticks are propagated.
 Default: true

- **MSG_FIELD** (string)

The single field of the tick (if MSG_FIELD is not specified) or the field with specified MSG_FIELD name will be converted into string and sent to the queue.
 An exception is thrown when:

 - MSG_FIELD is not specified and the input tick contains more than one field.
 - MSG_FIELD is specified, but there is no field with the specified name in the input tick.

 Default: EMPTY

- **QUEUE** (string)

The full URL or name of the existing queue.

**Notes:**

- When the queue type is being deduced as FIFO message group id, the message deduplication id is internally applied to each message.
- Message group id is unique within one time series.
- Message deduplication id is unique for each message.

[OutputAdapters](../_reference/OutputAdapters.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
