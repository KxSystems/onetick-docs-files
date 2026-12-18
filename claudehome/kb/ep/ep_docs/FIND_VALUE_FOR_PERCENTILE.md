---
name: FIND_VALUE_FOR_PERCENTILE
kind: event_processor
category: Aggregation
source: ep_guide/EP/FIND_VALUE_FOR_PERCENTILE.htm
---

# FIND_VALUE_FOR_PERCENTILE

**Type:** Aggregation

**Description:** For each aggregation bucket, finds the value which has percentile rank closest to PERCENTILE parameter. For more details, see Percentile rank.

Python class name: FindValueForPercentile

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- **PERCENTILE** (numeric)

Specifies the percentile in 0-100 % range for which find the value of input field that has percentile rank close to it. 
 Default: None

- **COMPUTE_VALUE_AS** (enumerated type)

When set to INTERPOLATED_VALUE, the output field contains the value interpolated from the value that has percentile below specified and the value that has percentile above specified. 
 When set to FIRST_VALUE_WITH_GE_PERCENTILE, the output field contains the smallest value which has percentile that is greater than or equal to the one specified.
 Default: INTERPOLATED_VALUE

- **ORDER** (enumerated type)

Specifies the order in which the values are sorted before calculating the percentile.
 Default:ASC

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
