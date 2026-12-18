---
name: VALUE_COMPARE
kind: event_processor
category: Filter
source: ep_guide/EP/VALUE_COMPARE.htm
---

# VALUE_COMPARE

**Type:** Filter

**Description:** Propagates ticks based on whether the value in the field specified by **FIELD** is in the specified relationship to the value specified by the parameter **VALUE**.

Python class name: ValueCompare

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- [**FIELD**](_reference/FilterParams.md) (string)
- **VALUE** (numeric or string)
- **RELATIONSHIP_TO_CONST** (LT|LE|EQ|NE|GE|GT)

Where:

 - LT denotes "is less than"
 - LE denotes "is less than or equal to"
 - EQ denotes "is equal to"
 - NE denotes "is not equal to"
 - GE denotes "is greater than or equal to"
 - GT denotes "is greater than"

 Default: GE

**Examples:**

VALUE_COMPARE (EXCHANGE, N, EQ, false)

See the VALUE_COMPARE example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, values, character, compare
