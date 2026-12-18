---
name: SHOW_DERIVED_DB_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_DERIVED_DB_LIST.htm
---

# SHOW_DERIVED_DB_LIST

**Type:** Other

**Description:** Shows the list of derived databases. See Derived Databases for details.

Python class name: ShowDerivedDbList

**Input:** None

**Output:** A list of derived databases, represented in base_db_name//derived_db_name format. Database names in the output are unique. Will skip processing of directories which have <.tmp> extension.

**Parameters:**

- **DB_DISCOVERY_SCOPE** (QUERY_HOST_AND_ALL_REACHABLE_HOSTS, QUERY_HOST_ONLY - default)

When QUERY_HOST_AND_ALL_REACHABLE_HOSTS is specified, an attempt will be performed to get derived databases from all hosts reachable from the process (it could be a client process, or could be a tick server, depending on where a queried symbol resides) where the query containing this event processor is executed.

When QUERY_HOST_ONLY is specified, only derived databases from the host on which the query is performed will be returned.

- **TIME_RANGE** (CONFIGURED_TIME_INTERVAL - default, QUERY_TIME_INTERVAL)

When CONFIGURED_TIME_INTERVAL is specified, an attempt will be performed to get all possible derived databases.

When QUERY_TIME_INTERVAL is specified, only derived databases that have data/raw data within the specified query time interval will be returned.

- **SELECTION_CRITERIA** (enum)

 Possible values are ALL, DERIVED_FROM_CURRENT_DB and DIRECT_CHILDREN_OF_CURRENT_DB. Default value is ALL.

**Example:**

```
SHOW_DERIVED_DB_LIST(DB_DISCOVERY_SCOPE=QUERY_HOST_AND_ALL_REACHABLE_HOSTS)
```

See the SHOW_DERIVED_DB_LIST example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: database
