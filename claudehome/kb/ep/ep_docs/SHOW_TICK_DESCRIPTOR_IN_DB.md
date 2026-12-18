---
name: SHOW_TICK_DESCRIPTOR_IN_DB
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_TICK_DESCRIPTOR_IN_DB.htm
---

# SHOW_TICK_DESCRIPTOR_IN_DB

**Type:** Filter

**Description:** This event processor (EP) shows the fields of the archive database. The output fields are FIELD_NAME, TYPE, SIZE, COMPRESSION_GROUP (fields with the same compression group compressed together; 0 means that the field is not compressed), and COMPRESSED (tells whether the field is, in fact, compressed. If set to 1, SIZE carries a compressed size in bytes of the field, otherwise its size is not compressed). COLUMN_INDEX(for databases with column storage mode this is column number). If COLUMN_INDEX is -1, then database does not use column storage. TYPE_FOR_EP indicates which type specifier must be used in EPs (ADD_FIELD , UPDATE_FIELD , etc.)

For parquet databases COLUMN_INDEX, COMPRESSED and COMPRESSION_GROUP fields are set to -1.

This EP shows the static tick descriptor of the data in the database. To see the dynamic tick descriptor potentially affected by the EPs in your query, use [SHOW_TICK_DESCRIPTOR](SHOW_TICK_DESCRIPTOR.md) EP.

Python class name: ShowTickDescriptorInDb

**Input:** No input (this EP is a data source and should be the root of the graph).

**Output:** A tick for each tick descriptor in each archive day.

**Parameters:** There are no parameters for this event processor.

**Examples:** Show all archive tick descriptors:

SHOW_TICK_DESCRIPTOR_IN_DB ()

See the SHOW_TICK_DESCRIPTOR_IN_DB example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Show, DB, database, display, show, filter
