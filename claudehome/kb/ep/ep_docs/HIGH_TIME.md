---
name: HIGH_TIME
kind: event_processor
category: Aggregation
source: ep_guide/EP/HIGH_TIME.htm
---

# HIGH_TIME

**Type:** Aggregation

**Description:** For each bucket, gets the timestamp of first/last tick in it with the highest value of the input field.

Python class name: HighTime

**Input:** A time series of ticks.

**Output:** A time series of ticks, one tick for each bucket interval.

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
- **TIME_SERIES_TYPE** (enumerated type)

If set to STATE_TS, the value of the input field from the latest tick before the current bucket will be used as the initial input value for the current bucket (unless the current bucket has a tick at its start time) in the computation of HIGH_TIME. If set to EVENT_TS, only ticks from the current bucket will be used in the computation of HIGH_TIME.
 Default: EVENT_TS

- **SELECTION** (enumerated type)

Two allowed values, FIRST and LAST, of this parameter control the timestamp selection of the respective first and last tick in the bucket, having the input field's highest value.
 Default: FIRST

 

**Example:** See the HIGH_TIME example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Tags: Tick.Data, gets, timestamp, first, last, highest, max
