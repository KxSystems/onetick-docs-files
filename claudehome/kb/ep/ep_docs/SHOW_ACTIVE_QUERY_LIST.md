---
name: SHOW_ACTIVE_QUERY_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_ACTIVE_QUERY_LIST.htm
---

# SHOW_ACTIVE_QUERY_LIST

**Type:** Other

**Description:** Shows the list of active queries along with their properties on the server. If access control is enabled on the server, then corresponding permissions will be required.
 This event processor takes start time for the queries as a parameter. Only queries that have been started after that time will be displayed.

Python class name: ShowActiveQueryList

**Input:** None

**Output:** One tick for each query.

**Parameters:** None

**Examples:**

```
SHOW_ACTIVE_QUERY_LIST(START_DATE="04/29/2014",START_TIME="00:00:00",TIMEZONE=GMT)
```

This will show all queries that have started after specified time and are currently active.

See the SHOW_ACTIVE_QUERY_LIST example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
