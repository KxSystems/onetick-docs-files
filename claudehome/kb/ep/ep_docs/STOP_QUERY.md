---
name: STOP_QUERY
kind: event_processor
category: Other
source: ep_guide/EP/STOP_QUERY.htm
---

# STOP_QUERY

**Type:** Other

**Description:** Cancels a query by its global id. If a query generates subqueries (they get the same global id) that run on other hosts, STOP_QUERY will terminate them all.

QUERY_ID can be obtained from the Server Monitor which is embedded in OneTickDisplay or from tick_server_monitor.exe.
 Permission checks will be done on each contacted server.

Python class name: StopQuery

**Input:** None

**Output:** A single tick representing the result of termination

**Parameters:**

- **QUERY_ID** - Global query id that will be used to cancel the query on each server.

**Examples:**

```
STOP_QUERY(QUERY_ID="Rigel.176748.20140429094835.040.1")
```

This will try to stop the query with the given global id on each accessible server, recursively.

See the STOP_QUERY example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
