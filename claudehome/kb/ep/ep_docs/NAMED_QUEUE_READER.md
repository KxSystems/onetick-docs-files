---
name: NAMED_QUEUE_READER
kind: event_processor
category: Other
source: ep_guide/EP/NAMED_QUEUE_READER.htm
---

# NAMED_QUEUE_READER

**Type:** Other

**Description:** Picks ticks from corresponding named queue and propagates.

Python class name: NamedQueueReader

**Input:** None.

**Output:** A time series of ticks.

**Parameters:**

- **QUEUE_NAME** (string)

Specifies the name of the queue.

You can use the following OneTick API classes to automate sending ticks to **NAMED_QUEUE_READER** EP:

- **omd::NamedQueue** - suitable for writing into named queues within the same process (can only be used for CEP queries).
- **omd::SymbolTickCollectionsForRemoteNamedQueues** - suitable for sending ticks from client to server side named queues.

**Examples:**

NAMED_QUEUE_READER(QUEUE_NAME="NAMED_QUEUE_1")

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, state variables, time series, timestamp
