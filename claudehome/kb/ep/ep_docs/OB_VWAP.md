---
name: OB_VWAP
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_VWAP.htm
---

# OB_VWAP

**Type:** Aggregation

**Description:** Returns the size-weighted price computed over a specified number of order book levels at the end of each interval.

Python class name: ObVwap

**Input:** A time series of order book ticks.

**Output:** A time series of ticks with a field named VALUE, if the SIDE parameter is specified, or fields named ASK_VALUE and BID_VALUE otherwise.

**Parameters:** See [parameters common to many order book aggregations](_reference/OBAggregationParams.md) and [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**SIDE**](_reference/OBAggregationParams.md) (ASK|BID)
- [**MAX_LEVELS**](_reference/OBAggregationParams.md) (integer)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (Boolean)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**MAX_DEPTH_SHARES**](_reference/OBAggregationParams.md) (integer)
- [**MAX_NOTIONAL_VALUE**](_reference/OBAggregationParams.md) (double)
- [**MAX_INITIALIZATION_DAYS**](_reference/OBAggregationParams.md) (integer)
- [**BOOK_UNCROSS_METHOD**](_reference/OBAggregationParams.md) (enumerated)
- [**DQ_EVENTS_THAT_CLEAR_BOOK**](_reference/OBAggregationParams.md) (string)

**Notes:** See the [notes on order book aggregations](_reference/Aggregations.md).

**Examples:** Every 10 minutes output a VWAP for the top 5 levels on each side.

OB_VWAP (300, false, ,5, false)

 

See the OB_VWAP example in OB_AGGREGATION_EXAMPLES.otq.

[Aggregations specific to Order Books](_reference/OBAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: algo, order, book, price, size-weighted, VWAP, levels
