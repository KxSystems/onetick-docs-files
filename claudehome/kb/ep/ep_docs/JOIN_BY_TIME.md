---
name: JOIN_BY_TIME
kind: event_processor
category: Guide
source: ep_guide/EP/JOIN_BY_TIME.htm
---

# JOIN_BY_TIME

**Type**: Join

**Description**: Joins ticks from multiple input time series, based on input tick timestamps.

Output ticks are formed by joining ticks from one or more input time series at a time, based on a particular logic, controlled mainly by the **SAME_TIMESTAMP_JOIN_POLICY** parameter. To remove possible ambiguity, resulting from input time series having fields with the same name, field names of output ticks are formed from those of input ticks by prepending some *table name* (see below), associated with the respective source, and a dot sign — **<table_name>.<field_name>**. An output tick has the timestamp of the latest input tick forming it. Unless output ticks are formed by joining input ticks of the same timestamp only (**MATCH_IF_IDENTICAL_TIMES** is set to **FALSE**), they also contain timestamps of joined ticks, with the naming convention **<table_name>.TIMESTAMP**.

Table names for sources are determined using source names and symbol names. If all sources have unique names, then source names are used as table names. Otherwise, it's assumed that part of the sources (possibly none) will have unique names and the other part (possibly all) will share the same (possibly empty) name. In this case mixed table names are used: table name will be equal to source name, if the latter is unique, and equal to symbol name otherwise. For those sources where symbol name is used as table name, symbol names must be non-empty and unique.

Python class name: JoinByTime

**Input**: Multiple time series of ticks.

**Output**: A time series of ticks.

**Parameters**:

- **JOIN_TYPE** (enumerated)

Possible values are **INNER** and **OUTER,** with the former one prohibiting an output tick from being formed, unless every source has participated in forming it, while the latter one allows such ticks to be propagated.
 Default: OUTER

- **KEEP_ZERO_DURATION_TICKS** (Boolean)

Used for backward compatibility only, in order to determine the correct default for the **SAME_TIMESTAMP_JOIN_POLICY** parameter. **SAME_TIMESTAMP_JOIN_POLICY** is set to **ARRIVAL_ORDER**, if this parameter is set to **TRUE,** and is set to **LATEST_TICKS** otherwise.
 Default: TRUE

- **SOURCE_ORDER** (string)

A list of comma-separated source names, which controls the order of fields in output ticks. Tick fields of listed sources will be placed at the start of the output tick in listed order. If two or more source nodes share the same source name, that source name is not allowed to be listed in the **SOURCE_ORDER** list.
 Default: empty

- **LEADING_SOURCES** (string)

A list of comma-separated source names, implying every source with a source name, belonging to that list, is called a *leading source*. If this parameter is empty, every source is considered to be leading. A source name listed in **LEADING_SOURCES** is allowed to be shared by two or more source nodes, implying that all those source nodes are considered to be leading sources.
 Usage depends on the value of the **SAME_TIMESTAMP_JOIN_POLICY** parameter. If that parameter is set to **ARRIVAL_ORDER**, an output tick is propagated only if it is formed after arrival of a tick from a leading source. If it is set to **LATEST_TICKS**, an output tick is propagated only if a tick from a leading source with the timestamp of that output tick has arrived. If the parameter is set to either **EACH_FOR_LEADER_WITH_FIRST** or **EACH_FOR_LEADER_WITH_LATEST**, only one source is allowed to be leading, and an output tick is formed as long as a tick from that source has arrived.
 Default: empty

- **MATCH_IF_IDENTICAL_TIMES** (Boolean)

A **TRUE** value of this parameter causes an output tick to be formed from input ticks with identical timestamps only. If **JOIN_TYPE** is set to **OUTER,** default values of fields (NaN, 0, empty string) are propagated for sources that did not tick at a given timestamp. If this parameter is set to **TRUE**, the default value of **SAME_TIMESTAMP_JOIN_POLICY** parameter is set to **LATEST_TICKS**, regardless of the value of **KEEP_ZERO_DURATION_TICKS** parameter.
 Default: FALSE

- **JOIN_KEYS** (string)

A list of comma-separated names of attributes. A non-empty list causes every new tick to be joined with ticks from other sources that have matching values for all specified attributes.
 Default: empty

- **SAME_TIMESTAMP_JOIN_POLICY** (enumerated)

Drives the process of joining input ticks. Possible values are:

 - **ARRIVAL_ORDER** — An output tick is formed at the time of arrival of a particular input tick, by joining the latest arrived input ticks from each source.
 - **LATEST_TICKS** — An output tick is formed at the time of expiration of a particular timestamp (i.e., after the last input tick of that timestamp arrives), by joining the latest arrived input ticks from each source.
 - **EACH_FOR_LEADER_WITH_FIRST** — An output tick is formed at the time of arrival of a particular tick from (the only) leading source, by joining it with the first ticks to arrive of the same timestamp from every other source. If a particular source does not have a tick of that timestamp, the tick first to arrive of the previous timestamp is chosen (if any).
 - **EACH_FOR_LEADER_WITH_LATEST** — An output tick is formed at the time of arrival of a particular tick from (the only) leading source, by joining it with the ticks last to arrive of the same timestamp from every other source. If a particular source does not have a tick of that timestamp, the tick last to arrive of the previous timestamp is chosen (if any).

Default: Depends on the value of KEEP_ZERO_DURATION_TICKS and MATCH_IF_IDENTICAL_TIMES parameters.

- **ADD_SOURCE_PREFIX** (Boolean)

If set to **FALSE**, table names of sources (i.e. **<table_name>.** prefixes) are not prepended to field names of joined ticks. However, field names for timestamps of joined ticks still have the form **<table_name>.TIMESTAMP**.
 Default: **TRUE**

- **USE_FULL_SYMBOL_NAME_AS_SOURCE_PREFIX** (Boolean)

By default, whenever a symbol name is taken as a source name, only the pure symbol name part, without the database name, is used. When this parameter is set to **TRUE**, database name is also prepended to the symbol name. Instead of usual colons (e.g. **TAQ::MSFT**), however, underscores are used (**TAQ__MSFT**), since subsequent double colons are not permitted in a field name.
 Default: **FALSE**

**Examples:** Join trade ticks with quotes:

JOIN_BY_TIME(SOURCE_ORDER="TRD,QTE");TRD+QTE

See the JOIN_BY_TIME example in JOIN_EXAMPLES.otq.

See also this knowledge base article (requires JIRA access).

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
