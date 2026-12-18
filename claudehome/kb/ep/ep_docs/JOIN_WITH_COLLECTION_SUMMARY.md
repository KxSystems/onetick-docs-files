---
name: JOIN_WITH_COLLECTION_SUMMARY
kind: event_processor
category: Guide
source: ep_guide/EP/JOIN_WITH_COLLECTION_SUMMARY.htm
---

# JOIN_WITH_COLLECTION_SUMMARY

**Type**: Join

**Description**: Upon the arrival of an input tick executes a sub-query on a collection [state variables](_reference/StateVariables.md) and joins resulting ticks with an input tick. The sub-query name as well as query parameters are subject to being reevaluated dynamically each time an input tick arrives.

An output tick is formed by joining the respective input tick with the successive resulting tick of the respective query. To avoid name collisions, field names of resulting ticks are optionally prefixed with the value of the **PREFIX_FOR_OUTPUT_TICKS** parameter (see below). An output tick carries the timestamp of the respective input tick. Timestamps of joined ticks are propagated in the special field **TIMESTAMP**, prefixed accordingly.

Python class name: JoinWithCollectionSummary

**Input**: A time series of ticks.

**Output**: A time series of ticks.

**Parameters**:

- **COLLECTION_NAME**

Specifies the name of collection state variable on which sub-query will be executed (ticks of collection will be passed to sub-query as input ticks).
 **TICK_SET**, **TICK_SET_UNORDERED**, **TICK_LIST** and **TICK_DEQUE** tick collection state variable types are supported.

- **OTQ_QUERY** (expression)

Specifies the sub-query to be executed as a path to an .otq file, possibly followed by the query name
 (<otq_file_path>::<query_name>)--the latter is needed if the specified .otq file contains multiple queries. The parameter OTQ_FILE_PATH in the OneTick main configuration file specifies the set of directories, where JOIN_WITH_COLLECTION_SUMMARY looks for the file if the value of this parameter is a relative path. This parameter is reevaluated upon the arrival of each tick, generally resulting in different queries to be executed for different input ticks.

- **START_TIMESTAMP** (expression)

Start time in milliseconds, if specified only ticks in collection that have higher or equal timestamp will be processed. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **END_TIMESTAMP** (expression)

End time in milliseconds, if specified only ticks in collection that have lower timestamp will be processed. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **OTQ_QUERY_PARAMS** (expression)

Expression that evaluates to a string containing comma-separated list of <name>=<value> pairs, specifying OTQ parameters of the query to be executed. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **JOIN_TYPE** (enumerated)

Possible values are **INNER** and **OUTER**, with the former one prohibiting output ticks from being formed, unless query execution has resulted in a non-empty set of ticks. An **OUTER** join allows such unmatched ticks to still be propagated, joining them with ticks formed from the fields and values specified in the **DEFAULT_FIELDS_FOR_OUTER_JOIN** parameter.
 Default: OUTER

- **DEFAULT_FIELDS_FOR_OUTER_JOIN** (expression)

A comma-separated list of <name>=<value> pairs, specifying names and values of the fields, used to form ticks to be joined with unmatched input ticks for the **OUTER** join. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **PREFIX_FOR_OUTPUT_TICKS** (string)

The prefix for the names of joined tick fields.
 Default: empty

- **CACHING_SCOPE** (string)

Possible values are:

 - **NONE**: caching is disabled
 - **PER_SYMBOL**: cache is different for each symbol

Note that if tick collection changes during execution of main query, output of JOIN_WITH_COLLECTION_SUMMARY ep might differ depending on value of **CACHING_SCOPE** parameter.

Default: NONE

- **CACHE_EXPIRATION_INTERVAL** (integer)

Specifies the cache expiration interval in seconds. This parameter is supported only in CEP mode. It forces to re-execute the query (even if there is a corresponding entry in cache), if cache data is older than the specified interval.
 Default: empty

All of the expressions above are built from Boolean operators (AND, OR, NOT), relationship operators (<, <=, >, >=, =, !=), and arithmetic operators (+, -, *, /, +, also serve as string concatenation operators) according to the usual rules of precedence, parentheses being available to resolve ambiguities. Along with constant numeric and string literals (both single and double-quoted), tick attributes and [state variables](_reference/StateVariables.md), it is possible to use OneTick functions like MIN, MAX, MOD, DIV, etc. (see the [Catalog of built-in functions](_reference/BuiltIn.md) for the full list).

The fields of preceding ticks (those that already arrived) can also be involved in computations. In this case, field names are followed by a negative index in square brackets, specifying how far to look (e.g., PRICE[-1], SIZE[-3], PRICE[2] etc.).

[Pseudo-fields](_reference/Pseudo-fields.md), such as TIMESTAMP, _START_TIME, and _END_TIME, can also be used.

**Examples:** Join input ticks with collection:

```
JOIN_WITH_COLLECTION_SUMMARY(COLLECTION_NAME=STATE::tick_collection,OTQ_QUERY="\"./join_with_collection_summary_queries.otq::query_example\"",START_TIMESTAMP=TIMESTAMP,OTQ_QUERY_PARAMS="'FIELD_VAL='+TOSTRING(SIZE)+',FIELD_NAME=SIZE'",PREFIX_FOR_OUTPUT_TICKS="QUERY.")
```

See the join_with_collection_summary examples in JOIN_EXAMPLES.otq.

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
