---
name: FIND_VALUES_FOR_PERCENTILES
kind: event_processor
category: Aggregation
source: ep_guide/EP/FIND_VALUES_FOR_PERCENTILES.htm
---

# FIND_VALUES_FOR_PERCENTILES

**Type:** Aggregation

 **Description:** For each aggregation bucket, finds the values which have percentile rank closest to PERCENTILES parameter. For more details, see Percentile rank. See also [FIND_VALUE_FOR_PERCENTILE](FIND_VALUE_FOR_PERCENTILE.md).

 Python class name: FindValuesForPercentiles

**Input:** A time series of ticks.

**Output:** A time series of ticks.

 **Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md) and [parameters common with FIND_VALUE_FOR_PERCENTILE aggregation](FIND_VALUE_FOR_PERCENTILE.md).

- **PERCENTILES** (numeric [, numeric])

 Specifies the percentile(s) in 0-100 % range for which find the values of input field that has percentile rank close to it. 
 Default: None

- **OUTPUT_FIELD_NAMES** (field_name,[field_name])

 OUTPUT_FIELD_NAMES and PERCENTILES must have the same number of fields.
 Default: None

- [**COMPUTE_VALUE_AS**](FIND_VALUE_FOR_PERCENTILE.md) (enumerated type)
- [**ORDER**](FIND_VALUE_FOR_PERCENTILE.md) (enumerated type)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)

[Generic aggregations](_reference/GenericAggregations.md)

 [Catalog of built-in event processors](_reference/EventProcessors.md)

 Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
