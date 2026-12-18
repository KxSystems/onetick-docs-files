---
name: ORDER_BY
kind: event_processor
category: Sort
source: ep_guide/EP/ORDER_BY.htm
---

# ORDER_BY

**Type:** Sort

**Description:** Sorts the ticks using the specified set of tick fields.

Python class name: OrderByEp

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **ORDER_BY** (string [DESC|ASC], [string [DESC|ASC]])

A comma-separated list of field name/sorting direction pairs. TIMESTAMP can be used as a field name. When some ticks have the same values for all listed fields, they are propagated in the same order in which they arrived into the ORDER_BY EP.
 Default: DESC

**Examples:**

Sorts input trade ticks by exchange in descending order, and within each exchange by trade size in ascending order.

ORDER_BY (EXCHANGE, SIZE ASC)

See the ORDER_BY__EXAMPLE example in SORT_EXAMPLES.otq.

[Sorts](_reference/Sorts.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Sort, order by, sort, field, descending, ascending
