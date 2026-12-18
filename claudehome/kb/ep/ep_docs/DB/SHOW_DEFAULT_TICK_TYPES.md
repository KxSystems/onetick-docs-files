---
name: SHOW_DEFAULT_TICK_TYPES
kind: event_processor
category: Other
source: ep_guide/EP/DB/SHOW_DEFAULT_TICK_TYPES.htm
---

# SHOW_DEFAULT_TICK_TYPES

**Type:** Other

**Description:** This event processor shows default schemas for the specified (or all)  tick types for the queried database. These schemas are created and modified using [DB/MODIFY_DEFAULT_TICK_TYPES](MODIFY_DEFAULT_TICK_TYPES.md) event processor. They are recorded in the directory pointed to by the DEFAULT_SCHEMA_DIR locator parameter for this database. These schemas are used in the queries that have Apply default db schema query property enabled. In those queries, the default schema configured for a tick type of a database overrides tick descriptors of ticks extracted from that tick type of that database. These schemas are also used in [DB/INSERT_ROW](INSERT_ROW.md) event processor if no ticks are present for the symbol and no schema is specified.

Python class name: DbShowDefaultTickTypes

**Input:** A time series of ticks.

**Output:** A tick for each field of the configured default schema, for the specified tick type or, if no tick type was specified in this EP, schemas for all tick types will be shown.

**Parameters:**

- **TICK_TYPE** (string)

If specified, output ticks will be produced only for the schema of this tick type.
 Default: empty

**Examples:**

Show all default tick types for a database and their schemas:

DB/SHOW_DEFAULT_TICK_TYPES ()

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: DB, types, tick, database, show schema, names, types, sizes
