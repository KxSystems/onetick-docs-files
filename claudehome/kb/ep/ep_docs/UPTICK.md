---
name: UPTICK
kind: event_processor
category: Filter
source: ep_guide/EP/UPTICK.htm
---

# UPTICK

**Type:** Filter

**Description:** Propagates ticks based on its price being strictly greater than that of the previous tick.

Python class name: Uptick

**Input:** A time series of ticks containing a field named PRICE.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)

**Examples:**

UPTICK (false)

See the UPTICK example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, price, greater, compare
