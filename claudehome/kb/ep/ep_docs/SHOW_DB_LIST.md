---
name: SHOW_DB_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_DB_LIST.htm
---

# SHOW_DB_LIST

**Type:** Other

**Description:** Returns a list of all databases visible from the process (it could be a client process, or could be a tick server, depending on where a queried symbol resides) where the query containing this event processor is executed. Those databases are specified in the locator file explicitly or are auto-discovered, by the above-mentioned process.

Python class name: ShowDbList

**Input:** None

**Output:** One tick for each database.

**Parameters:**

- **CEP_ONLY** (true,false)

If set to true, only CEP databases will be returned.
 Default: false.

- **SHOW_DESCRIPTION** (true,false)

If set to true the output will also include the database's description, in the field DESCRIPTION
 Default: false.

**Examples:**

```
SHOW_DB_LIST(CEP_ONLY=false)
```

will return all available databases.

See the SHOW_DB_LIST example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
