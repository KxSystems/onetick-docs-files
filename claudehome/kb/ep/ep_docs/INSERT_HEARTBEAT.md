---
name: INSERT_HEARTBEAT
kind: event_processor
category: Other
source: ep_guide/EP/INSERT_HEARTBEAT.htm
---

# INSERT_HEARTBEAT

**Type:** Other

**Description:** Generates an output series that is an input time series with some timer events (heartbeats) injected into it.

Python class name: InsertHeartbeat

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **WHERE** (expression)

Specifies a criterion for the selection of ticks whose arrival results in generation of a timer event. It is a logical expression, the format of which is described in [LogicalExpressions.htm](_reference/LogicalExpressions.md). If this expression returns true, a timer event will be inserted into a time series. The expression can also be empty, in which case each input tick generates a heartbeat.

- **INSERT_BEFORE** (Boolean)

If true, generated heartbeat will be inserted before the input tick that triggered its creation, otherwise generated heartbeat will be inserted after that input tick.
 Default: true

**Example**: Use this EP to insert a heartbeat before each tick with SIZE bigger than 1000:

INSERT_HEARTBEAT(WHERE="SIZE>1000")

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, messages, remove, data quality, quality
