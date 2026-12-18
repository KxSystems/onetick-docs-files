---
name: MODIFY_DEFAULT_TICK_TYPES
kind: event_processor
category: Other
source: ep_guide/EP/DB/MODIFY_DEFAULT_TICK_TYPES.htm
---

# MODIFY_DEFAULT_TICK_TYPES

**Type:** Other

**Description:** This event processor creates or modifies the default tick schemas for the specified tick type (DEFAULT_SCHEMA_DIR locator variable must be configured for the database). These schemas are used in the queries that have Apply default db schema query property enabled. In those queries, the default schema configured for a tick type of a database overrides tick descriptors of ticks extracted from that tick type of that database. These schemas are also used in [DB/INSERT_ROW](INSERT_ROW.md) event processor if no ticks are present for the symbol and no schema is specified.

In order to view currently configured schemas, please use [DB/SHOW_DEFAULT_TICK_TYPES](SHOW_DEFAULT_TICK_TYPES.md) event processor.

Python class name: DbModifyDefaultTickTypes

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **TICK_TYPE** (string)

The tick type, whose schema should be modified.

- **SCHEMA** (field_name field_type , field_type field_name )

A comma-separated list of fields to use as a default structure for TICK_TYPE.
 The list of supported types are listed [here](../_reference/FieldTypeDeclarations.md).

- **ACTION** (string)

Supported values are ADD, MODIFY and DELETE.
 If set to ADD, new tick type will be added to the list. If set to MODIFY, the schema of existing TICK_TYPE will be changed with the specified SCHEMA. If set to DELETE, the schema of specified TICK_TYPE will be removed from the list.
 Default: ADD

- **TS_PROPERTIES** (property_name = property_value, )

A comma-separated list of property_name = property_value strings, which represent the tick descriptor properties.
 Default: empty

**Examples:**

Add a tick type A with 3 fields:

DB/MODIFY_DEFAULT_TICK_TYPES(TICK_TYPE=A,SCHEMA="double PRICE, SIZE int, NEW_FLD string[20]")

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: DB, types, tick, database, show schema, names, types, sizes
