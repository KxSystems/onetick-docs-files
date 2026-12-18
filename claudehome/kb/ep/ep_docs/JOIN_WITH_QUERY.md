---
name: JOIN_WITH_QUERY
kind: event_processor
category: Guide
source: ep_guide/EP/JOIN_WITH_QUERY.htm
---

# JOIN_WITH_QUERY

**Type**: Join

**Description**: Joins every input tick with the resulting ticks of a query, executed upon the arrival of that tick. The query name as well as query parameters are subject to being reevaluated dynamically each time an input tick arrives.

An output tick is formed by joining the respective input tick with the successive resulting tick of the respective query. To avoid name collisions, field names of resulting ticks are optionally prefixed with the value of the **PREFIX_FOR_OUTPUT_TICKS** parameter (see below). An output tick carries the timestamp of the respective input tick. Timestamps of joined ticks are propagated in the special field **TIMESTAMP**, prefixed accordingly.

Python class name: JoinWithQuery

**Input**: A time series of ticks.

**Output**: A time series of ticks.

**Parameters**:

- **OTQ_QUERY** (expression)

Specifies the query to be executed as a path to an .otq file, possibly followed by the query name
 (<otq_file_path>::<query_name>)—the latter is needed if the specified .otq file contains multiple queries. The parameter OTQ_FILE_PATH in the OneTick main configuration file specifies the set of directories, where JOIN_WITH_QUERY looks for the file if the value of this parameter is a relative path. This parameter is reevaluated upon the arrival of each tick, generally resulting in different queries to be executed for different input ticks.

- **SYMBOL_NAME** (expression)

The symbol name, which is used to override the external symbol list of the executed query. This parameter is reevaluated upon the arrival of each tick.
 Default: _SYMBOL_NAME

- **START_TIMESTAMP** (expression)

The start time to override that of the executed query (up to nanosecond precision is supported). This parameter is reevaluated upon the arrival of each tick.
 Default: _START_TIME

- **END_TIMESTAMP** (expression)

The end time to override that of the executed query (up to nanosecond precision is supported). This parameter is reevaluated upon the arrival of each tick.
 Default: _END_TIME

- **OTQ_QUERY_PARAMS** (expression)

Expression that evaluates to a string containing comma-separated list of <name>=<value> pairs, specifying OTQ parameters of the query to be executed. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **SYMBOL_DATE** (expression)

The symbol date to override that of the executed query. This parameter is reevaluated upon the arrival of each tick. If not specified, the symbol date from the inner query is used.
 Default: empty

- **JOIN_TYPE** (enumerated)

Possible values are **INNER** and **OUTER**, with the former one prohibiting output ticks from being formed, unless query execution has resulted in a non-empty set of ticks. An **OUTER** join allows such unmatched ticks to still be propagated, joining them with ticks formed from the fields and values specified in the **DEFAULT_FIELDS_FOR_OUTER_JOIN** parameter.
 Default: OUTER

- **DEFAULT_FIELDS_FOR_OUTER_JOIN** (expression)

A comma-separated list of fields in the following format: FIELD_1 [TYPE_1]=EXPR_1, FIELD_2 [TYPE_2]=EXPR_1, … ,FIELD_N [TYPE_N]=EXPR_1, which specifies the names and the values of the fields (also, optionally, the field type), used to form ticks to be joined with unmatched input ticks for the **OUTER** join. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **PREFIX_FOR_OUTPUT_TICKS** (string)

The prefix for the names of joined tick fields.
 Default: empty

- **PROCESS_QUERY_ASYNCHRONOUSLY** (Boolean)

Switches between synchronous and asynchronous execution of queries. While asynchronous execution is generally much more effective, in certain cases synchronous execution may still be preferred (e.g., when there are a few input ticks, each initiating a memory-consuming query).
 In asynchronous mode typically while parallel thread is processing the query, EP accumulates some input ticks. In CEP mode maximum latency for accumulated ticks can be controlled via **JOIN_WITH_QUERY.MAX_UNPROCESSED_TICK_LATENCY** config parameter (applies to the ticks that arrived after stitching).
 Default: TRUE

- **APPLY_TIMES_DAILY** (Boolean)

The "apply times daily" flag is used to override that of the executed query. If this parameter is not specified, "apply times daily" is taken from the first executed query, assuming every successive one will have the same value — if not, an exception is thrown.
 Default: empty

- **TIMEZONE** (expression)

The "Timezone" value is used to override that of the executed query. If this parameter is not specified, "Timezone" is taken from the first executed query, assuming every successive one will have the same value — if not, an exception is thrown. Expression in this parameter can not contain tick field names.
 Default: empty

- **SYMBOL_PARAMS** (expression)

An expression that evaluates to a string containing a comma-separated list of <name>=<value> pairs, specifying symbol parameters of the security, which is used to override an external symbol list of the executed query. This parameter is reevaluated upon the arrival of each tick.
 Default: If *SYMBOL_NAME* parameter is empty and *DEFAULT_TO_VALUES_FROM_QUERY* is set to false, symbol parameters of a symbol (_SYMBOL_NAME) from the parent query are used. Otherwise, default symbol parameters are empty.

- **CACHING_SCOPE** (string)

Possible values are:

 - **NONE**: Caching is disabled
 - **CROSS_SYMBOL**: Cache is the same for all symbols (that is, all parameters except symbol-name must be identical for the cache entry to be used)
 - **PER_SYMBOL**: Cache is different for each symbol (passed through the **SYMBOL_NAME** EP parameter). Cache entry is used if all query parameters are identical.

In both **CROSS_SYMBOL** and **PER_SYMBOL** cases, cache is shared across unbound symbols of the main query.

Default: NONE

- **CACHE_EXPIRATION_INTERVAL** (integer)

Specifies the cache expiration interval in seconds. This parameter is supported only in CEP mode. It forces to re-execute the query (even if there is a corresponding entry in cache), if cache data is older than the specified interval.
 Default: empty

- **DEFAULT_TO_VALUES_FROM_QUERY** (Boolean or ONLY_FOR_SYMBOL_INFO)

If true, then default values for **SYMBOL_NAME**, **START_TIMESTAMP** and **END_TIMESTAMP** parameters are taken from executed query and values from main query are used when "false" is specified. **ONLY_FOR_SYMBOL_INFO** special value is also supported, in which case symbol is taken from inner query, while main query start/end times are used.
 Default: false

- **SHARED_THREAD_COUNT** (integer)

Specifies number of threads for asynchronous processing per unbound symbol list.
 Default: 1

- **WHERE** (expression)

A boolean expression (see below) which specifies criteria for executing sub-query, if expression evaluates to false, **OTQ_QUERY** is not executed and **DEFAULT_FIELDS_FOR_OUTER_JOIN** will be joined with input tick.
 Default: empty

- **STRIP_QUOTES_WHEN_ASSIGNING_SYMBOL_AND_OTQ_PARAMS** (expression)

When set to true, symbol and otq parameters will have the quotes around parameter values removed when assigning those parameters values. COMPATIBILITY.JOIN_WITH_QUERY.STRIP_QUOTES_AROUND_SYMBOL_AND_OTQ_PARAMS config parameter also has the same effect (when both config parameter and EP paramter are specified, the EP parameter will have higher priority).
 Default: true

All of the expressions above are built from Boolean operators (AND, OR, NOT), relationship operators (<, <=, >, >=, =, !=), and arithmetic operators (+, -, *, /, +, also serve as string concatenation operators) according to the usual rules of precedence, parentheses being available to resolve ambiguities. Along with constant numeric and string literals (both single and double-quoted), tick attributes and [state variables](_reference/StateVariables.md), it is possible to use OneTick functions like MIN, MAX, MOD, DIV, etc. (see the [Catalog of built-in functions](_reference/BuiltIn.md) for the full list).

The fields of preceding ticks (those that already arrived) can also be involved in computations, except in the **DEFAULT_FIELDS_FOR_OUTER_JOIN** parameter. In this case, field names are followed by a negative index in square brackets, specifying how far to look (e.g., PRICE[-1], SIZE[-3], PRICE[2] etc.).

[Pseudo-fields](_reference/Pseudo-fields.md), such as TIMESTAMP, _START_TIME, and _END_TIME, can also be used.

The _TIMEZONE pseudo-field value in the executed query is not overridden by default. To specify TIMEZONE for the executed query, you can use the **TIMEZONE** EP parameter or alternatively **OTQ_QUERY_PARAMS** can be used.

Following configuration variables are also for JOIN_WITH_QUERY.

- **JOIN_WITH_QUERY.MAX_UNPROCESSED_TICK_LATENCY**: Specifies max latency in CEP mode, when asynchronous processing is enabled. Not applicable for historical queries.
- **JOIN_WITH_QUERY.MAX_BATCHING_RANGE**: Specifies time range for ticks in CEP mode (in milliseconds) to process simultaneously, by default only one tick at a time is processed by asynchronous thread.

**Examples:** Join trade ticks with quotes:

```
JOIN_WITH_QUERY(OTQ_QUERY="\"./join_with_query_queries.otq::query_trd\"",SYMBOL_NAME=_SYMBOL_NAME,START_TIMESTAMP=_START_TIME,END_TIMESTAMP=_END_TIME,OTQ_QUERY_PARAMS="'FIELD_VAL='+TOSTRING(SIZE)+',FIELD_NAME=SIZE'",PREFIX_FOR_OUTPUT_TICKS="QUERY.")
```

See the join_with_query examples in JOIN_EXAMPLES.otq.

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
