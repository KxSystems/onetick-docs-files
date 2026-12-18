---
name: OB_SNAPSHOT
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_SNAPSHOT.htm
---

# OB_SNAPSHOT

**Type:** Aggregation

**Description:** Returns the order book state at the end of each bucket interval: the price, the size, the side, and the time of the last update for a specified number of order book levels.

Python class name: ObSnapshot

**Input:** A time series of order book ticks.

**Output:** A time series of ticks, one for each bucket, with fields named **PRICE, UPDATE_TIME, SIZE, LEVEL,** and **BUY_SELL_FLAG**.

**Parameters:** See [Parameters common to many order book aggregations](_reference/OBAggregationParams.md) and [Parameters common to generic aggregations](_reference/AggregationParams.md).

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
- [**MAX_DEPTH_FOR_PRICE**](_reference/OBAggregationParams.md) (double)
- [**MAX_SPREAD**](_reference/OBAggregationParams.md) (double)
- [**MAX_INITIALIZATION_DAYS**](_reference/OBAggregationParams.md) (integer)
- [**SIZE_MAX_FRACTIONAL_DIGITS**](_reference/OBAggregationParams.md) (integer)
- [**STATE_KEY_MAX_INACTIVITY_SEC**](_reference/OBAggregationParams.md) (integer)
- [**BOOK_UNCROSS_METHOD**](_reference/OBAggregationParams.md) (enumerated)
- [**DQ_EVENTS_THAT_CLEAR_BOOK**](_reference/OBAggregationParams.md) (string)
- [**INCLUDE_MARKET_ORDER_TICKS**](_reference/OBAggregationParams.md) (Boolean)
- **IDENTIFY_SOURCE** (Boolean)

When this parameter is set to true, input ticks must have field SOURCE, and the EP will produce a separate output tick for each value of SOURCE field.
 Default: false

- **SHOW_FULL_DETAIL** (Boolean)

When set to "true" and if the state key of the input ticks consists of some fields besides PRICE, output ticks will contain all fields from the input ticks for each price level. When set to "false," only PRICE, UPDATE_TIME, SIZE, LEVEL, and BUY_SELL_FLAG fields will be populated.
 Note: setting this flag to "true" has no effect on a time series that does not have a state key
 Note: setting this flag to "false" aggregates positional books by price level
 Default: false

- **SHOW_ONLY_CHANGES** (Boolean)

When set to true, the output stream carries only changes to the book. The representation is as follows:

 - Changed and added levels are represented by themselves.
 - Deleted levels are shown with a size and level of zero.

As with other modes, correct detection of update boundaries may require setting the BOOK_DELIMITERS option.
 Default: false

- **BOOK_DELIMITERS** (enumerated)

When set to "D," an extra tick is created after each book. Also, an additional column, called DELIMITER, is added to output ticks. The extra tick has values of all fields set to the defaults (0,NaN,""), except the delimiter field, which is set to "D." All other ticks have the DELIMITER set to zero (0).
 Default: none

- LEVEL_ASSIGNMENT_METHOD (enumerated)

Possible values of this parameter are PRICE_LEVEL and BOOK_POSITION. When set to PRICE_LEVEL (default), book entries with the same price are assigned the same level number. When set to BOOK_POSITION, each entry in the book has its own level number.
 Default: PRICE_LEVEL

- **SHOW_LAST_UPDATE_TIME** (Boolean)

If set, keep the timestamp of the last event that affected the book in UPDATE_TIME field of a delimiter tick. Notice that this could be the timestamp of an event that did not affect displayed book levels, and it could be the timestamp of an event that caused a deletion of a level from the book.
 Default: false

- **PRIORITY_FIELD** (integer)

Set in combination with SHOW_FULL_DETAIL, specifies the order (lower value reflects higher priority) in which entries for the same price level are displayed.
 Default: none

- **SHOW_NUM_ORDERS_AT_LEVEL** (Boolean)

When set to true, an additional field **NUM_ORDERS** is added to each output tick. The value is computed by counting individual orders as they arrive and depart: it is incremented when a new order appears at a price level and decremented when an order is removed.
 Default: false

See also,

 [notes on order book aggregations](_reference/OBAggregations.md)

.

**Examples:** Every 10 minutes output a complete snapshot for the bid side.

OB_SNAPSHOT(600, false, BID, AS_SEPARATE_BUCKET, false, false)

See the OB_SNAPSHOT example in OB_AGGREGATION_EXAMPLES.otq.

[Aggregations specific to Order Books](_reference/OBAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: book, order book state, state, specified levels
