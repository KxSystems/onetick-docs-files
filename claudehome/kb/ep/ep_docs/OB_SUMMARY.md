---
name: OB_SUMMARY
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_SUMMARY.htm
---

# OB_SUMMARY

**Type:** Aggregation

**Description:** Computes summary statistics, such as VWAP, best and worst price, total size, and number of levels, for one or both sides of an order book. The number of levels used in computation of the summary can be controlled by setting maximum depth in terms of both size and price, as well as through explicit setting of the maximum and minimum number of levels.

Python class name: ObSummary

**Input:** A time series of order book ticks.

**Output:** A time series of ticks with fields ASK_SIZE,BID_SIZE,ASK_VWAP,BID_VWAP,BEST_ASK_PRICE,BEST_BID_PRICE,WORST_ASK_PRICE,WORST_BID_SIZE,NUM_ASK_LEVELS,NUM_BID_LEVELS

**Parameters:** See [parameters common to many order book aggregations](_reference/OBAggregationParams.md) and [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**SIDE**](_reference/OBAggregationParams.md) (ASK|BID)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (Boolean)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**MAX_DEPTH_SHARES**](_reference/OBAggregationParams.md) (integer)
- [**MAX_NOTIONAL_VALUE**](_reference/OBAggregationParams.md) (double)
- [**MAX_DEPTH_FOR_PRICE**](_reference/OBAggregationParams.md) (double)
- [**MAX_SPREAD**](_reference/OBAggregationParams.md) (double)
- [**MAX_INITIALIZATION_DAYS**](_reference/OBAggregationParams.md) (integer)
- [**MAX_LEVELS**](_reference/OBAggregationParams.md) (integer)
- [**MIN_LEVELS**](_reference/OBAggregationParams.md) (integer)
- [**BOOK_UNCROSS_METHOD**](_reference/OBAggregationParams.md) (enumerated)
- [**DQ_EVENTS_THAT_CLEAR_BOOK**](_reference/OBAggregationParams.md) (string)
- [**INCLUDE_MARKET_ORDER_TICKS**](_reference/OBAggregationParams.md) (Boolean)
- [**SIZE_MAX_FRACTIONAL_DIGITS**](_reference/OBAggregationParams.md) (integer)
- [**STATE_KEY_MAX_INACTIVITY_SEC**](_reference/OBAggregationParams.md) (integer)

**Notes:** See the [notes on order book aggregations](_reference/Aggregations.md).

[Aggregations specific to Order Books](_reference/OBAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: algo, order, book, price, size-weighted, SUMMARY, levels
