---
name: VALUE_PRESENT
kind: event_processor
category: Filter
source: ep_guide/EP/VALUE_PRESENT.htm
---

# VALUE_PRESENT

**Type:** Filter

**Description:** Propagates ticks based on whether the value in the attribute specified by **FIELD** is in the comma-separated set of values specified by the parameter **VALUES.**

Python class name: ValuePresent

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See section [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- [**FIELD**](_reference/FilterParams.md) (string)
- **VALUES** (numeric or string)

**Examples:**

Propagate only ticks where **EXCHANGE** is equal to **N** or **B**.

VALUE_PRESENT (EXCHANGE, "N,B", false)

See the VALUE_PRESENT example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, values, character, compare
