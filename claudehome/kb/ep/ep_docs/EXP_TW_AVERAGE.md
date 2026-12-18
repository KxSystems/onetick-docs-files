---
name: EXP_TW_AVERAGE
kind: event_processor
category: Aggregation
source: ep_guide/EP/EXP_TW_AVERAGE.htm
---

# EXP_TW_AVERAGE

**Type:** Aggregation

**Description:** For each bucket, computes the **exponentially time-weighted average** value of a specified numeric field. The weight of each point in the time series is computed relative to the end time of the bucket, so that the value which is in effect during some infinitely small time interval *delta t* has weight **(delta *t*)*exp(-Lambda*(end_time - *t*))**, where *Lambda* is a constant, *end_time* represents end time of the bucket, and *t* represents the timestamp of that infinitely small time interval.

Python class name: ExpTwAverage

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each bucket, with the field containing averages.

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
- **DECAY** (double)

The value must be provided. If DECAY_VALUE_TYPE is HALF_LIFE_SECONDS, DECAY specifies the duration of time interval between T(N-1) and T(N), where the weight of data point T(N-1) is two times less than the weight of data point T(N). If DECAY_TYPE is LAMBDA, DECAY provides the value of the LAMBDA variable in the above-mentioned formula for weight decay.

- **DECAY_VALUE_TYPE** (enumerated type)

Possible values are HALF_LIFE_SECONDS and LAMBDA.
 Default: HALF_LIFE_SECONDS

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Example:** See the EXP_TW_AVERAGE example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, weighted average, exponentially time-weighted, weighted, exponential
