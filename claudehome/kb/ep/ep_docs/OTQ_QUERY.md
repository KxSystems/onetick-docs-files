---
name: OTQ_QUERY
kind: event_processor
category: Other
source: ep_guide/EP/OTQ_QUERY.htm
---

# OTQ_QUERY

**Type:** Other

**Description:** Returns a time series of ticks resulted after the execution of an OTQ query. While the inner query, when compared to the hosting query, can generally have a different start/end times, symbol date, and "apply times daily" flag value; its symbols are still dependent on those of the outer query in the following way:
 The inner query can have at most 1 (non-bound) symbol, which, if it exists, can be overridden either by that of the hosting query, or by the symbols, bound to some destination node of that OTQ_QUERY node (1 for each replica OTQ_QUERY node). If the OTQ_QUERY node itself has bound symbols, they will be used to override the bound symbol lists of the inner query, assuming all these lists are equal.

Note, that being a replacement for the CEP simulation feature of the OTQ_QUERY EP, [CEP_SIMULATOR](CEP_SIMULATOR.md) EP replaced by itself (in a backward-incompatible manner) that logic in OTQ_QUERY EP. However, the old (and deprecated, due to scalability issues) behavior can be restored by specifying OTQ_QUERY_CEP_SIMULATION_OLD_MODE=true in the OneTick main configuration file.

While designing the query, please take into consideration that if the inner query has a wider range, this EP extends the range of the outer query.

This EP is OBSOLETE! Although this EP was obviated by the advent of CEP_SIMULATOR and MODIFY_QUERY_TIMES EPs, you might still consider using it to handle cases where the inner query has apply_times_daily=true and the outer query has apply_times_daily=false.

Python class name: OtqQuery

**Input:** None.

**Output:** A time series of ticks.

**Parameters:**

- **OTQ_FILE_PATH** (string)

The path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>), the latter being needed if the specified .otq file contains multiple queries. The parameter OTQ_FILE_PATH in the OneTick configuration file specifies the set of directories where OTQ_QUERY looks for the file if the value of this parameter is a relative path. The .otq file is searched first on the client host using OTQ_FILE_PATH from the client configuration, and if it's not found it searches the server host using OTQ_FILE_PATH from the server configuration (a server can potentially act as a client for another server, so multiple hops are possible). The last host in such a chain (on which OTQ_QUERY is processed locally) will break execution if the target .otq file is not found.

- **START_DATE** (date as YYYYMMDD)

Overrides the query start date, if not empty. If empty, the query start date defaults to that of the hosting query. Note, that in GUI, start date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: EMPTY

- **START_TIME** (time as hhmmss.mmm)

Overrides the query start time, if not empty. If empty, the query start time defaults to that of the hosting query. It must be specified only in conjunction with the START_DATE parameter. Note, that in GUI, start time must be specified in accordance with the time input format (a hint is displayed next to this parameter).
 Default: EMPTY

- **END_DATE** (date as YYYYMMDD)

Overrides the query end date, if not empty. If empty, the query end date defaults to that of the hosting query. Note, that in GUI, end date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: EMPTY

- **END_TIME** (time as hhmmss.mmm)

Overrides the query end time, if not empty. If empty, the query end time defaults to that of the hosting query. It must be specified only in conjunction with the END_DATE parameter. Note, that in GUI, end time must be specified in accordance with the time input format (a hint is displayed next to this parameter).
 Default: EMPTY

- **SYMBOL_DATE** (date as YYYYMMDD)

Overrides query symbol date if not empty. If empty, the query symbol date defaults to either that of the specified .otq file if the inner query external symbol is not overridden, or else to that of the hosting query. Note, that in GUI, symbol date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: EMPTY

- **TIMEZONE** (string)

The time zone used to form a query interval from non-default start/end date times.
 Default: Local time zone

- **APPLY_TIMES_DAILY** (Boolean)

Overrides "apply times daily" query flag, if not empty. If empty, "apply times daily" defaults to that of the hosting query.
 Default: EMPTY

- **OTQ_PARAMS** (string)

A comma-separated list of <param_name>=<value> pairs, used to override default values of .otq parameters in a specified .otq file.
 Default: EMPTY

- **RESULT_CACHE_NAME** (string)

A non-empty value of this parameter serves as an instruction to cache an inner query execution result (output time series) under specified name so that subsequent executions of the same inner query make use of cached data as long as the inner query file remains unchanged. Results of different inner queries cannot be cached under the same name.
 Default: EMPTY

- **CEP_SIMULATION** (Boolean)

Causes OTQ_QUERY to simulate CEP processing by continuously querying a database for new ticks (added by memory loaders).
 Default: false

- **CEP_SIMULATION_INTERVAL** (numeric)

Specifies checking period in seconds for the CEP simulator.
 Default: 0

- **MAX_INTER_SYMBOL_DELAY** (numeric)

Used only in case if **CEP_SIMULATION** is set to true. Specifies maximum amount of time (in milliseconds) by which timestamps of new ticks from a particular symbol can be less, than those of already arrived ticks from another. Helps to generate heartbeats for symbols, that do not tick, as long as there is some other symbol, that does.
 Default: 0

- **MIN_DB_DELAY** (numeric)

Specifies minimum amount of time (in milliseconds) by which ticks in the memory database may be delayed.
 Default: 0

- **GO_BACK_ONCE** (Boolean)

Specifies, whether only the first, if set to true, or every, if set to false, attempt to query the memory database will have initialization phase.
 Default: false

- **LOG_DETAILS_PER_ITERATION** (Boolean)

If set to true, logs the time when each iteration begins, together with the time up until which ticks are queried (query end time), the time when each iteration ends, as well as latest tick timestamp (and hence start time of the next iteration) for each queried symbol.
 Default: false

**Access control:** By default, all users are allowed to use this event processor for executing queries from any directories. Limitations can be applied using access control. If OTQ_QUERY is present in the access control event processor list, then only the specified roles can use this event processor. Additionally, for each role, allowed directories can be specified. If some directory is allowed, all of its subdirectories are allowed. Omitting this parameter means that all directories are allowed. If a user has several roles, she has access to a directory if it is allowed for at least one of her roles. Also, extra search paths for .otq files (in addition to OTQ_FILE_PATH) can be specified for roles and in event processor level. One can also specify allowed directories list in the event processor level (not only role level). This means that directories listed in the event processor level are allowed for all users (whose roles aren't mentioned under the section for this event processor, or user does not have any role in the access control file). Role level permissions override event processor level permissions for the users whose roles are mentioned in access control for this ep.

Directories are specified using any separator symbol (comma is the default). Here is an example how to specify role level permissions:

<allow role="developers" directories="/home/developer;/work" extra_search_path="/home/developer/otqs" path_separator=";"/>

Here is an example how to specify item level permissions:

<ep id="OTQ_QUERY" directories="/home/developer/otqs" path_separator=";">

**Examples:**

OTQ_QUERY(".\AGGREGATION_COMPUTE_EXAMPLES.otq,,0,,0,,,,)

See the OTQ_QUERY example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, sharing queries, otq, get, data, inner query, outer query
