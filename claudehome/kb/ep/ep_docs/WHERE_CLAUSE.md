---
name: WHERE_CLAUSE
kind: event_processor
category: Filter
source: ep_guide/EP/WHERE_CLAUSE.htm
---

# WHERE_CLAUSE

**Type:** Filter

**Description:** Propagates only those ticks which satisfy the clause specified by the parameter **WHERE.**

Python class name: WhereClause

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **WHERE** (Boolean expression)

A [logical expression](_reference/LogicalExpressions.md). 

- **STOP_ON_FIRST_MISMATCH**

If set, no ticks will be propagated after the first tick that does not match the WHERE parameter. If no other branch of the query requires additional ticks, the query will stop.

**Example:** Only keep ticks that are not from NYSE whose dollar volume is over $500,000:

(PRICE*SIZE >= 500000) AND (NOT (EXCHANGE = 'N'))

See the WHERE_CLAUSE examples in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)

**Tags:** Tick.Edit, logical, where, edit, filter, screen, timestamp, start, end, symbol
