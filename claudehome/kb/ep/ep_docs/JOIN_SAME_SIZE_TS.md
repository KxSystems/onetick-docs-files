---
name: JOIN_SAME_SIZE_TS
kind: event_processor
category: Guide
source: ep_guide/EP/JOIN_SAME_SIZE_TS.htm
---

# JOIN_SAME_SIZE_TS

**Type**: Join

**Description:** Joins multiple time series that have the same size.
 The order of the ticks in the output time series can be represented as follows:

```
1st tick in series 1, 1st tick in series 22nd tick in series 1, 2nd tick in series 2...last tick in series 1, last tick in series 2
```

If the time series differ in size an exception will be thrown.

The fields in the output time series will be represented as <source_time_series>.<field_name>.

Python class name: JoinSameSizeTs

**Input:** Multiple time series that have equal number of ticks

**Output:** A time series of ticks

**Parameters:**

- **SOURCE_ORDER**

A comma-separated list of source names, which controls the order of fields in the output ticks. Tick fields of listed sources will be placed at the start of the output tick in the listed order. If two or more source nodes share the same source name, that source name is not allowed to be listed in the SOURCE_ORDER list.
 Default: empty

- **LEADING_SOURCE**

If specified, timestamp of the tick from the leading source will be assigned to the output tick. Otherwise, the last tick that forms an output tick will be used to determine the timestamp.

- **CREATE_MATRIX**

If set to **TRUE**, tick descriptors from all sources are expected to have the same number of fields and corresponding fields in tick descriptors from different sources should have same types. In that case, they are grouped into one matrix field. It is not necessary that fields of both inputs have the same name, only types should be the same. Let's say we have two input time series, PRICE1 is the first field of the first time series and its type is DOUBLE, PRICE2 is the first field of the second time series and its type is also DOUBLE, then the output's first field is going to be a matrix of two doubles.
 Default: **FALSE**

- **ADD_SOURCE_PREFIX** (Boolean)

If set to **FALSE**, table names of sources (i.e. **<table_name>.** prefixes) are not prepended to field names of joined ticks. However, field names for timestamps of joined ticks still have the form **<table_name>.TIMESTAMP**.
 Default: **TRUE**

**Examples:**

```
FIND_DB_SYMBOLS(PATTERN="%A") , QUERY_SYMBOLS() , LAST_TICK(BUCKET_INTERVAL=100000,BUCKET_INTERVAL_UNITS=TICKS) , JOIN_SAME_SIZE_TS()
```

See the JOIN_SAME_SIZE_TS example in JOIN_EXAMPLES.otq.

[Joins](_reference/Joins.md)

See also [JOIN_BY_TIME](JOIN_BY_TIME.md).

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
