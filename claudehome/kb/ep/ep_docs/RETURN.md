---
name: RETURN
kind: event_processor
category: Aggregation
source: ep_guide/EP/RETURN.htm
---

# RETURN

**Type:** Aggregation

**Description:** Computes the ratio between the value of the input field at the end of a bucket interval and the value of this field at the start of a bucket interval. If IS_RUNNING_AGGR is set to true, then RETURN is calculated as the ratio between latest tick and the first tick from the start time. Below, the input field is referred to as 'price'.

Return for an interval = ending price for the interval / starting price for the interval

where

- ending price for the interval is taken from the last tick observed in the stream up to the end of the interval.
- starting price for the interval is taken from the first tick in the interval for the first bucket interval that has any ticks. For all other intervals, it is the price of the first tick with timestamp of the start of interval or, if no such tick is present, the ending price of the previous interval. The ending price for the interval is taken from the last tick observed in the stream up to the end of the interval.

Python class name: Return

**Input:** A time series of ticks.

**Output:** A time series of ticks.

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

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:** Breaks ticks into 10-minute buckets and computes the return in the end of each bucket:

RETURN (600, SECONDS, , false, false, AS_SEPARATE_BUCKET, RETURN, PRICE, , )

See the RETURN example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, ratio, change, percentage, increase, decrease
