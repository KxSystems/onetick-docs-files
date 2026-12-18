---
name: TRD_OB_JOIN
kind: event_processor
category: Join
source: ep_guide/EP/TRD_OB_JOIN.htm
---

# TRD_OB_JOIN

**Type:** Join

**Description:** Joins trades with the prevailing order book statistic. Appends the trade tick with size-weighted price and total size computed over a specified number of order book levels prevailing at the time and sends the extended trade tick to the output stream.

Python class name: TrdObJoin

**Input:** A time series of ticks of type TRD; a time series of ticks of type OB.

**Output:** A time series of ticks.

**Parameters:**

- **ORDER_BOOK_DELAY** (seconds)

The minimum number of seconds that needs to elapse between the trade and quote before the quote can be considered for a join with the trade.

- **MAX_LEVELS** (integer)

The number of levels of the prevailing order book to join to the trade tick.

- [**MAX_INITIALIZATION_DAYS**](_reference/OBAggregationParams.md) (integer)

**Examples:** Join to each trade tick size-weighted price and total size computed for 3 levels as it was at least 5 seconds ago:

TRD_OB_JOIN (5, 3)

See the TRD_OB_JOIN example in JOIN_TICK_TYPES.otq.

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Book.Edit, orders, merge, join, combine, restructure
