---
name: OB_NUM_LEVELS
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_NUM_LEVELS.htm
---

# OB_NUM_LEVELS

**Type:** Aggregation

**Description:** Returns the number of levels in the order book at the end of each bucket.

Python class name: ObNumLevels

**Input:** A time series of order book ticks.

**Output:** A time series of ticks with a field named VALUE if the SIDE parameter is specified, or fields named ASK_VALUE and BID_VALUE otherwise.

**Parameters:** See [parameters common to many order book aggregations](_reference/OBAggregationParams.md) and [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**SIDE**](_reference/OBAggregationParams.md) (ASK|BID)
- [**MAX_INITIALIZATION_DAYS**](_reference/OBAggregationParams.md) (integer)
- [**BOOK_UNCROSS_METHOD**](_reference/OBAggregationParams.md) (enumerated)
- [**DQ_EVENTS_THAT_CLEAR_BOOK**](_reference/OBAggregationParams.md) (string)

**Notes:** See the [notes on order book aggregations](_reference/Aggregations.md).

**Examples:** Every 10 minutes output a tick with the total number of ask levels at that time.

OB_NUM_LEVELS (600, false, ASK, false)

See the OB_NUM_LEVELS example in OB_AGGREGATION_EXAMPLES.otq.

[Aggregations specific to Order Books](_reference/OBAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: book, order, levels, number of levels
