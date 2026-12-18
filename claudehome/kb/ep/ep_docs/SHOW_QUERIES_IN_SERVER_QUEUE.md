---
name: SHOW_QUERIES_IN_SERVER_QUEUE
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_QUERIES_IN_SERVER_QUEUE.htm
---

# SHOW_QUERIES_IN_SERVER_QUEUE

**Type:** Other

**Description:** Shows the list of active queries along with their properties on the server. "viewing_query_list" permission is required to execute this EP.

Python class name: ShowQueriesInServerQueue

**Input:** None

**Output:** One tick for each query.

**Parameters:** None

**Examples:**

```
SHOW_QUERIES_IN_SERVER_QUEUE()
```

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
