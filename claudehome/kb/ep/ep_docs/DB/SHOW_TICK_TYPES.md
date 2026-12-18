---
name: SHOW_TICK_TYPES
kind: event_processor
category: Filter
source: ep_guide/EP/DB/SHOW_TICK_TYPES.htm
---

# SHOW_TICK_TYPES

**Type:** Filter

**Description:** This event processor shows tick types for a specified database. It must be the first (source) event processor on the graph.

Input symbols for the queries that involve this event processor should be of the form <db_name>:: or <db_name>::<some symbol name>.

Python class name: DbShowTickTypes

**Input:** None

**Output:** A series of tick type names.

**Parameters:**

- **USE_CACHE** (Boolean)

If set to true, the event processor will use the cached results (see the META_DATA_CACHE_FILE description in the OneTick Installation and Administration Guide) if available. If the cache is available only up to some point, the rest of the data will be calculated and merged with the cache contents. If set to false, all the data will be re-calculated even if cache is available. Under no circumstances will the cache be updated.
 Default: true

- **SHOW_SCHEMA** (Boolean)

If set to true, for each tick type its schema will be shown (names, types and sizes of fields).
 Default: false

- **SCHEMAS_TO_SHOW** (enumerated)

Have an effect only if SHOW_SCHEMA is true. If set to UNION_OF_FIELDS, only one of the occurrence of the field with its type is displayed for whatever field name ever was for that tick type. When set to EACH_SCHEMA, each field for a given tick type is displayed as many times as it appears in schemas. Indexing of various schemes is performed. It is possible that the same field will have different types for different dates.
 Default: UNION_OF_FIELDS

- INCLUDE_MEMDB (Boolean)

**Examples:**

Show all tick types for a database and their schemas (if requested):

SHOW_TICK_TYPES ()

See the DB_SHOW_TICK_TYPES example in FILTER_EXAMPLES.otq.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: DB, types, tick, database, show schema, names, types, sizes
