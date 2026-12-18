---
name: RENAME_FIELD
kind: event_processor
category: Transformer
source: ep_guide/EP/DB/RENAME_FIELD.htm
---

# RENAME_FIELD

**Type:** Transformer

**Description:** This event processor facilitates field name changes in OneTick archives. It must be the first (source) event processor on the graph. It changes all archives that cover some of the range between the start time and the end time of the query.

Input symbols for the queries that involve this event processor should be of the form <db_name>:: or <db_name>::<some symbol name>.

**Note:** Currently, this event processor does not change field names in accelerator and real-time databases.

Python class name: DbRenameField

**Input:** None

**Output:** One tick with the NUM_AFFECTED_ARCHIVES field that represents the number of archives where the name of the field was changed.

**Parameters:**

- **OLD_FIELD_NAME** (string)

Specifies the name of the field in the archive that should be changed.

- **NEW_FIELD_NAME** (string)

Specifies the new name of the field.

**Examples:** Rename field PRICE2 to PRICE for tick type TRD:

DB/RENAME_FIELD (TRD,PRICE2,PRICE)

[Transformers](../_reference/Transformers.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: DB, rename, field, database, change name, name
