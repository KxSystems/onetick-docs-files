---
name: Pseudo-fields
kind: reference
category: Guide
source: ep_guide/EP/Pseudo-fields.htm
---

# Pseudo-fields

OneTick defines several pseudo-columns that can be treated as if they were columns of every tick. The reserved names/prefixes for these fields are:

- **TIMESTAMP** - The value of the tick timestamp. Timestamps of preceding and succeeding ticks that entered this EP can be referred by **TIMESTAMP**, followed respectively by negative and positive indexes, like **TIMESTAMP[-3]** and **TIMESTAMP[+4]**. The case of positive indexes is supported in the ADD_FIELDS EP only. Any constant expression resulting in a non-0 integer value may serve as an index.
 The default value 0 is used when an index points to a non-existing tick: the EP has not seen that many ticks for the case of a negative index and EP will not see that many ticks for the case of a positive one.
- **TIMESTAMP_PSEC** - The value of the sub-millisecond portion of the tick timestamp. Sub-millisecond portions of timestamps of preceding and succeeding ticks that entered this EP can be referred by **TIMESTAMP_PSEC**, followed respectively by negative and positive indexes, like **TIMESTAMP_PSEC[ATOL(_SYMBOL_PARAM.INDEX)]**. The case of positive indexes is supported in the ADD_FIELDS EP only. Any constant expression resulting in a non-0 integer value may serve as an index. Default value 0 is used when an index points to a non-existing tick: the EP has not seen that many ticks for the case of a negative index and EP will not see that many ticks for the case of a positive one.
- **_START_TIME** - The query start time. If the "Apply times daily" flag is set, then this refers to the start time for a query for a given day.
- **_END_TIME** - The query end time. If the "Apply times daily" flag is set, then this refers to the end time for a query for a given day.
- **_SYMBOL_NAME** - The current symbol name.
- **_SYMBOL_PARAM.<column name>** - The value of the specified symbol parameter. The value of this parameter is extracted from the <param_name> column of the previous stage of the query for the row where the value of the SYMBOL_NAME column was equal to the current symbol name.
- **_PARENT_SYMBOL_NAME** - Name of the parent (associator) symbol of the current (associated) symbol. Parent or associator symbols are those in multistage queries, that are used to generate symbols for the next stage through special eval() statements with SYMBOL_NAME=_SYMBOL_NAME or SYMBOL_NAME=_SYMBOL_PARAM.<PARAM_NAME>specified (see [Multistage Queries](../MULTISTAGE_QUERIES.md) section).
- **_PARENT_SYMBOL_PARAM.<column name>** - The value of the specified symbol parameter of the parent (associator) symbol of the current (associated) symbol. Parent or associator symbols are those in multistage queries, that are used to generate symbols for the next stage through special eval() statements with SYMBOL_NAME=_SYMBOL_NAME or SYMBOL_NAME=_SYMBOL_PARAM.<PARAM_NAME> specified (see [Multistage Queries](../MULTISTAGE_QUERIES.md) section).
- _SYMBOL_TIME - Time, in milliseconds since 1970/01/01 GMT, at which queried security was known to have the current symbol name. This value corresponds to the query's symbol date, with time 00:00:00 in GMT timezone on that date.
- **_TOP_LEVEL_SYMBOL_NAME** - Name of the current unbound symbol (the one current replica of the graph is executed, if the graph has unbound symbols at all) of the query graph.
- **_TOP_LEVEL_SYMBOL_PARAM.<column name>** - The value of the specified symbol parameter of the current unbound symbol (the one current replica of the graph is executed, if the graph has unbound symbols at all) of the query graph.
- **_TIMEZONE** - Timezone of the query.
- **_DBNAME** - The current database name extracted from symbol name and tick type.
- **_TICK_TYPE** - The current tick type.
- **_CEP_FLAG** - True if current query is a continuous query.

**_PARENT_SYMBOL_NAME** and **_PARENT_SYMBOL_PARAM.<column name>** may sometimes be unavailable at nodes, that belong to distributed portions of the graph. Distributed portions are subgraphs, that are cut off from the main query graph and processed separately on a different host. This happens, when the queried set of databases spans multiple hosts/servers.

OneTick supports some special fields (like _PARAM_SYMBOL_TIME or _PARAM_SYMBOL_DATE) that you can add to stage-1 query ticks to affect the execution of subsequent stages of multistage queries. See [Multistage Queries](../MULTISTAGE_QUERIES.md) for more information.

Tags: pseudo-fields, pseudo-columns
