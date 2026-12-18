---
name: OB_SIZE
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_SIZE.htm
---

# OB_SIZE

**Type:** Aggregation

**Description:** Returns the total size for a specified number of order book levels at the end of each bucket interval.

Python class name: ObSize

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
- [**MAX_DEPTH_FOR_PRICE**](_reference/OBAggregationParams.md) (double)
- [**MAX_SPREAD**](_reference/OBAggregationParams.md) (double)
- [**MIN_LEVELS**](_reference/OBAggregationParams.md)(integer)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (Boolean)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**MAX_INITIALIZATION_DAYS**](_reference/OBAggregationParams.md) (integer)
- [**BOOK_UNCROSS_METHOD**](_reference/OBAggregationParams.md) (enumerated)
- [**DQ_EVENTS_THAT_CLEAR_BOOK**](_reference/OBAggregationParams.md) (string)
- **BEST_ASK_PRICE_FIELD** (string)

If specified, this parameter represents the name of the field value of which represents the lowest ask price starting from which the book ask size is to be computed. This value would also be used as the top price, relative to which MAX_DEPTH_FOR_PRICE would be computed.

-

**BEST_BID_PRICE_FIELD** (string)
 If specified, this parameter represents the name of the field value of which represents the highest bid price starting from which the book bid size is to be computed. This value would also be used as the top price, relative to which MAX_DEPTH_FOR_PRICE would be computed.

**Notes:** See the [notes on order book aggregations](_reference/Aggregations.md).

**Examples:** Output size of ASK side of the Order Book, computed to 10 levels, in 5 minute buckets.

OB_SIZE (300, false, ASK, 10)

See the OB_SIZE example in OB_AGGREGATION_EXAMPLES.otq.

[Aggregations specific to Order Books](_reference/OBAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: book, levels, total size, size
