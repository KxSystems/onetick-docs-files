---
name: SHUTDOWN_CEP_ADAPTER
kind: event_processor
category: Other
source: ep_guide/EP/SHUTDOWN_CEP_ADAPTER.htm
---

# SHUTDOWN_CEP_ADAPTER

**Type:** Other

**Description:** Forces the server to shutdown CEP adapter for the database specified by the DB_NAME parameter.

**Python class name:** ShutdownCepAdapter

**Input:** None

**Output:** None

**Parameters:**

- **DB_NAME** (string)

Specifies the database name.

**Example:**

```
SHUTDOWN_CEP_ADAPTER(DB_NAME="TEST_FEED")
```

will force the server to shutdown the CEP adapter for TEST_FEED database.

See the SHUTDOWN_CEP_ADAPTER example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
