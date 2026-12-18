---
name: TS_ADD
kind: event_processor
category: Aggregation
source: ep_guide/EP/TS_ADD.htm
---

# TS_ADD

**Type:** Aggregation

**Description:** Computes the sum of fields' latest values across multiple series.

Python class name: TsAdd

**Input:** N time series of ticks, where N > 1.

**Output:** A time series of ticks with the sum field and the field named NUM_SYMBOLS containing the number of values that went into computing the sum.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**ALL_FIELDS_FOR_SLIDING**](_reference/AggregationParams.md) (Boolean)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)

**Examples:** Compute 5 minute buckets of total trading volumes across multiple securities (see AGGREGATION_EXAMPLES.otq):

```
SUM (600, SECONDS, , false, false, AS_SEPARATE_BUCKET, VOLUME, , )TS_ADD(600, SECONDS, , true, AS_SEPARATE_BUCKET,)
```

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, time series, sum, total, fields, amount, plus, multiple
