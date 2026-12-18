---
name: INSERT_DATA_QUALITY_EVENT
kind: event_processor
category: Other
source: ep_guide/EP/INSERT_DATA_QUALITY_EVENT.htm
---

# INSERT_DATA_QUALITY_EVENT

**Type:** Other

**Description:** Generates an output series based on the field values of the input series.

Python class name: InsertDataQualityEvent

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **DATA_QUALITY** (string)

Type of data quality event. Must be one of the supported data quality event types

- **WHERE** (expression)

Specifies a criterion for the selection of ticks whose arrival results in generation of a data quality event. It is a logical expression, the format of which is described in [LogicalExpressions.htm](_reference/LogicalExpressions.md). If this expression returns true, a data quality event will be inserted into a time series. The expression can also be empty, in which case each input tick generates a data quality event.

- **INSERT_BEFORE** (Boolean)

If true, generated data quality event tick will be inserted before the input tick that triggered its creation, otherwise generated data quality event will be inserted after that input tick.
 Default: true

**Example**: Use this EP to insert data quality event 'MISSING' before each tick with SIZE bigger than 1000:

INSERT_DATA_QUALITY_EVENT(DATA_QUALITY="MISSING",WHERE="SIZE>1000")

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, enhance, insert, update, fix, modify
