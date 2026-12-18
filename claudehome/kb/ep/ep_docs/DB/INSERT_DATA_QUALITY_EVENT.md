---
name: INSERT_DATA_QUALITY_EVENT
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/INSERT_DATA_QUALITY_EVENT.htm
---

# INSERT_DATA_QUALITY_EVENT

**Type:** Transformer

**Description:** Inserts data quality event into the database. The data quality event timestamp will be taken from the query start time. The result is a single tick with the following three fields:

- NUM_AFFECTED_EVENTS
- OPERATION_ID
- IN_PROGRESS

Normally, NUM_AFFECTED_EVENTS will be 1 and IN_PROGRESS will be 0. If the event is to be inserted into a memdb and the memory loader is either not running or times out, NUM_AFFECTED_EVENTS will be 0 and IN_PROGRESS will be 1. In that case, the result can be checked later passing the returned operation id to DB/SHOW_CORRECTION_STATUS event processor.

Python class name: InsertDataQualityEvent

**Input:** A data quality event.

**Output:** A single tick with three fields: NUM_AFFECTED_EVENTS, OPERATION_ID, and IN_PROGRESS.

**Parameters:**

See the Data Quality Events section in OneTick Modeling documentation.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Tick.Edit, insert tick, tick, insert, enhance, database
