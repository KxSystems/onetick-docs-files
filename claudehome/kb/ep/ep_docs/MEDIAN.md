---
name: MEDIAN
kind: event_processor
category: Aggregation
source: ep_guide/EP/MEDIAN.htm
---

# MEDIAN

**Type:** Aggregation

**Description:** For each bucket computes the median value of a specified numeric field.

Python class name: Median

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each bucket.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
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
- **EXPECT_DECIMALS** (enumerated type)

This parameter should be set to true if the input field of this EP may contain high-precision decimal values. Such values require special handling and are represented using the DECIMAL128 type. If set to true, the output field will have the DECIMAL128 type. When this parameter is set to IF_INPUT_VAL_IS_DECIMAL, the EP behaves the same way as when this parameter is set to true when the input field is of type DECIMAL128, and the same way as when it is set to false when the input field is not of type DECIMAL128.
 When set to IF_INPUT_VAL_IS_DECIMAL and the input field type changes during execution (e.g., from DOUBLE to DECIMAL128 or from DECIMAL128 to DOUBLE), the output field type is switched accordingly. Switching from DECIMAL128 to DOUBLE may result in loss of precision.
 Default: false

**Example:** See MEDIAN in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, median, evenly divided, moving median, moving medians
