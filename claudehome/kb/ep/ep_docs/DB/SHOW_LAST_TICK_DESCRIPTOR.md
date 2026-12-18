---
name: SHOW_LAST_TICK_DESCRIPTOR
kind: event_processor
category: Filter
source: ep_guide/EP/DB/SHOW_LAST_TICK_DESCRIPTOR.htm
---

# SHOW_LAST_TICK_DESCRIPTOR

**Type:** Filter

**Description:** This event processor shows the last tick descriptor for the given tick type in requested time range. If multiple descriptors exist for the last day on which a matching descriptor for a tick type was found, it will return the union of the fields of all descriptors. It must be the first (source) event processor on the graph.

Python class name: DbShowLastTickDescriptor

**Input:** None

**Output:** Information about the last tick description fields: FIELD_NAME(string), FIELD_SIZE(integer), FIELD_TYPE_NAME(string), SCHEMA_INDEX(integer. Will be equal to 0, except in the case related to SHOW_INACCESSIBLE_DATA_START parameter), PARTITION_NAME(string).

**Parameters:**

- **USE_CACHE** (Boolean)

If set to true, the event processor will use the cached results (see the META_DATA_CACHE_FILE description in the OneTick Installation and Administration Guide) if available. If the cache is available only up to some point, the rest of the data will be calculated first. If set to false, all the data will be re-calculated even if cache is available. Under no circumstances will the cache be updated.
 Default: true

- **INCLUDE_MEMDB** (Boolean)

Default: true

- **SHOW_INACCESSIBLE_DATA_START** (Boolean)

If set to true and the data is not accessible from any point within the requested range, an additional tick will be displayed with the following special values and with timestamp set to the start of inaccessible data start time:
 FIELD_NAME="INACCESSIBLE_DATA_START".
 FIELD_SIZE=0.
 FIELD_TYPE_NAME="TYPE_INT32".
 SCHEMA_INDEX=-1.

 Default: false

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: DB, types, tick, database, show schema, names, types, sizes
