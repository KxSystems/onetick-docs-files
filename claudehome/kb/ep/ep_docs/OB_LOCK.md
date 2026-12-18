---
name: OB_LOCK
kind: event_processor
category: Filter
source: ep_guide/EP/OB_LOCK.htm
---

# OB_LOCK

**Type:** Filter

**Description:** Causes price level ticks from a given source to be excluded from the aggregate order book when the LOCK_FIELD value is positive. This node requires two input streams: the stream of PRL ticks or output ticks of OB_SNAPSHOT and a stream of lock indications.

Python class name: ObLock

**Input:** A time series of book ticks (PRL ticks or output ticks of OB_SNAPSHOT) and a time series of lock indications.

**Output:** A time series of book ticks. A tick with RECORD_TYPE='X' and all other fields set to default values is inserted when the LOCK_FIELD value changes to positive. A tick with RECORD_TYPE='O' and all other fields set to default values is inserted when the LOCK_FIELD value changes to zero or negative.

**Parameters:**

- **LOCK_FIELD_NAME** - The name of the FIELD that serves as the lock flag.
 Default: None
- **LOCK_SOURCE_NAME** - The name of the lock input of the OB_LOCK node.
 Default: None
- **DETECT_LOCK_AT_START_TIME** - If set to *true*, the query attempts to determine the value of the lock field at the start time of the query, by going back in time from the query start time. If set to *false*, the value of the lock field is assumed to be *0* at the start time of the query.
 Default: true

**Note:** OB_LOCK requires that the RECORD_TYPE field be present in the input book tick stream. The output of OB_SNAPSHOT may not have this field. In this case, use the ADD_FIELD node, which adds the RECORD_TYPE field and sets it to 'A'. This node would be added between OB_SNAPSHOT and the book input of OB_LOCK.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: book, edit, exclude, order, orders, filter, ticks
