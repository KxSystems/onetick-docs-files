---
name: TW_AVERAGE
kind: event_processor
category: Aggregation
source: ep_guide/EP/TW_AVERAGE.htm
---

# TW_AVERAGE

**Type:** Aggregation

**Description:** For each bucket, computes the time-weighted average value of a specified numeric attribute.

Use the following formula to compute TW_AVERAGE:

sum( value * (next_timestamp - current_timestamp)) / sum(next_timestamp - current_timestamp)

where:

*value* = the specific numeric attribute

*current_timestamp* = the timestamp of the tick carrying non-NaN value

*next_timestamp* = the timestamp of the next tick or the end of interval

In other words, each value is weighted by the time it was "active" before being overtaken by the next value.

Only non-NaN values are used in the computation. If value NaN persists during full bucket, computed value of time-weighted average will be NaN

Python class name: TwAverage

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See section [parameters common to generic aggregations](_reference/AggregationParams.md).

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
- **TIME_SERIES_TYPE** (enumerated type)

 - If set to **STATE_TS**, the value from the input field from the latest tick before the current bucket will be used as the initial value of the current bucket (unless the current bucket has a tick at its start time) in the computation of time-weighted average.
 - If set to **EVENT_TS**, only ticks from the current bucket will be used in the computation of time-weighted average.

Default: STATE_TS

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:**

See the TW_AVERAGE example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, weighted average, weighted, average, time-weighted, TW
