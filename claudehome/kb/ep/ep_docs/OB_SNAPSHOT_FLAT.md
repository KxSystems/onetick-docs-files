---
name: OB_SNAPSHOT_FLAT
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_SNAPSHOT_FLAT.htm
---

# OB_SNAPSHOT_FLAT

**Type:** Aggregation

**Description:** Returns the snapshot for a specified number of book levels as a single tick with multiple field groups corresponding to book levels.

Python class name: ObSnapshotFlat

**Input:** A time series of order book ticks.

**Output:** A time series of ticks, one for each bucket, with fields named:

BID_PRICE1, BID_SIZE1, BID_UPDATE_TIME1,

ASK_PRICE1, ASK_SIZE1, ASK_UPDATE_TIME1,

BID_PRICEN, BID_SIZEN, BID_UPDATE_TIMEN,

ASK_PRICEN, ASK_SIZEN, ASK_UPDATE_TIMEN

**Parameters:** See [Parameters common to many order book aggregations](_reference/OBAggregationParams.md) and [Parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**MAX_LEVELS**](_reference/OBAggregationParams.md) (integer)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (Boolean)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**BOOK_UNCROSS_METHOD**](_reference/OBAggregationParams.md) (enumerated)
- [**DQ_EVENTS_THAT_CLEAR_BOOK**](_reference/OBAggregationParams.md) (string)
- [**INCLUDE_MARKET_ORDER_TICKS**](_reference/OBAggregationParams.md) (Boolean)
- **SHOW_FULL_DETAIL** (Boolean)

When set to true, output ticks will contain all fields, except BUY_SELL_FLAG, from the input ticks, for each price level.
 Note: setting this flag to "true" has no effect on a time series that does not have a state key
 Note: setting this flag to "false" aggregates positional books by price level
 Default: false

-

**MAX_INITIALIZATION_DAYS** (integer)

 Specifies up to how many days to go back in order to find initial book state. If this value is greater than 0, one additional day is automatically added. The query will not go back resulting number of days if it finds initial book state earlier.
 Default: 1

-

**STATE_KEY_MAX_INACTIVITY_SEC** (integer)

 If set, specifies in how many seconds after it was added a given state key should be automatically removed from the book
 Default: None

-

**SIZE_MAX_FRACTIONAL_DIGITS** (integer)

 Specifies maximum number of digits after dot in SIZE, if SIZE can be fractional,
 Default: 0

- **PRIORITY_FIELD** (integer)

Set in combination with SHOW_FULL_DETAIL, specifies the order (lower value reflects higher priority) in which entries for the same price level are displayed.
 Default: none

- **SHOW_NUM_ORDERS_AT_LEVEL** (Boolean)

When set to true, additional fields **BID_NUM_ORDERS1…BID_NUM_ORDERSN** and **ASK_NUM_ORDERS1…ASK_NUM_ORDERSN** are added to the output tick. The values are computed by counting individual orders as they arrive and depart: incremented when a new order appears at a price level and decremented when an order is removed.
 Default: false

See also, [notes on order book aggregations](_reference/OBAggregations.md).

**Examples:** On every tick recompute the snapshot for the top 10 levels on each side. For running queries, such as this one, the output will only be generated for a tick that changes one of the levels requested by the user.

OB_SNAPSHOT_FLAT (0, true, 10, AS_SEPARATE_BUCKET,,false)

See the OB_SNAPSHOT_FLAT example in OB_AGGREGATION_EXAMPLES.otq.

[Aggregations specific to Order Books](_reference/OBAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: book, snapshot, number of books
