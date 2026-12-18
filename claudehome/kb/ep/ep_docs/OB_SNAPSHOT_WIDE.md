---
name: OB_SNAPSHOT_WIDE
kind: event_processor
category: Aggregation
source: ep_guide/EP/OB_SNAPSHOT_WIDE.htm
---

# OB_SNAPSHOT_WIDE

**Type:** Aggregation

**Description:** Returns a side by side order book state at the end of each interval: the price, the size, and the time of the last update for a specified number of order book levels.

Python class name: ObSnapshotWide

**Input:** A time series of order book ticks.

**Output:** A time series of ticks with fields named ASK_PRICE, ASK_SIZE, ASK_UPDATE_TIME, BID_PRICE, BID_SIZE, BID_UPDATE_TIME, LEVEL.

**Parameters:** See [parameters common to many order book aggregations](_reference/OBAggregationParams.md) and [parameters common to generic aggregations](_reference/AggregationParams.md).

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
- **SHOW_FULL_DETAIL** (Boolean)

When set to true, output ticks will contain all fields from the input ticks.

 Note: setting this flag to "false" aggregates positional books by price level

- **BOOK_DELIMITERS** (enumerated)

When set to "D", an extra tick is created after each book. Also, an additional column, called DELIMITER, is added to output ticks. The extra tick has values of all fields set to the defaults (0,NaN,""), except the delimiter field, which is set to "D". All other ticks have DELIMITER set to zero (0).
 Default: NONE

- **PRIORITY_FIELD** (integer)

Set in combination with SHOW_FULL_DETAIL, specifies the order (lower value reflects higher priority) in which entries for the same price level are displayed.
 Default: none

- **SHOW_NUM_ORDERS_AT_LEVEL** (Boolean)

When set to true, two additional fields **BID_NUM_ORDERS** and **ASK_NUM_ORDERS** are added to each output tick. The values are computed by counting individual orders as they arrive and depart: incremented when a new order appears at a price level and decremented when an order is removed.
 Default: false

See also, [notes on order book aggregations](_reference/OBAggregations.md).

**Examples:** On every tick recompute the snapshot for the top 10 levels on each side. For running queries, such as this one, the output will only be generated for a tick that changes one of the levels requested by the user.

OB_SNAPSHOT_WIDE (0, true, 10, , AS_SEPARATE_BUCKET,)

 

See the OB_SNAPSHOT_WIDE example in OB_AGGREGATION_EXAMPLES.otq.

Aggregations specific to Order Books

Catalog of built-in event processors

Alphabetical list of built-in event processors

Catalog of Built-in Functions

Tags: book, size-weighted price, size-weighted, size, weighted, levels
