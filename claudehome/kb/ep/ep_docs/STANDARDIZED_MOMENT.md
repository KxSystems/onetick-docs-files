---
name: STANDARDIZED_MOMENT
kind: event_processor
category: Aggregation
source: ep_guide/EP/STANDARDIZED_MOMENT.htm
---

# STANDARDIZED_MOMENT

**Type:** Aggregation

**Description:** Computes the standardized statistical moment of degree k of the INPUT_FIELD over the specified bucket interval. The standardized moment of degree k is defined as the expected value of the expression ((X - mean) / stddev)^k.

Python class name: StandardizedMoment

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each bucket.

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
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- **DEGREE** (Integer)

The order (degree) of the standardized moment to compute, denoted as k in the description above.
 Default: 3

**Examples:** Calculate the 3rd standardized moment (skewness) of PRICE over 1 hour buckets.

STANDARDIZED_MOMENT(3600, SECONDS,,false,false,AS_SEPARATE_BUCKET,STANDARDIZED_MOMENT_PRICE,,PRICE,3)

See the STANDARDIZED_MOMENT example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, moment, population, skewness, kurtosis
