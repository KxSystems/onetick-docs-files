---
name: NUM_DISTINCT
kind: event_processor
category: Aggregation
source: ep_guide/EP/NUM_DISTINCT.htm
---

# NUM_DISTINCT

**Type:** Aggregation

**Description:** For each bucket, counts the number of distinct ticks.

Python class name: NumDistinct

**Input:** A time series of ticks.

**Output:** A time series of ticks, one tick for each bucket.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **KEYS** (string)

Specifies a list of tick attributes for which unique values are found. The ticks in the input time series must contain those attributes.

- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**ALL_FIELDS_FOR_SLIDING**](_reference/AggregationParams.md) (Boolean)

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, count, size, observations
