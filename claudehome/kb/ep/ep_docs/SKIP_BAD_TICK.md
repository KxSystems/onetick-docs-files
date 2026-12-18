---
name: SKIP_BAD_TICK
kind: event_processor
category: Filter
source: ep_guide/EP/SKIP_BAD_TICK.htm
---

# SKIP_BAD_TICK

**Type:** Filter

**Description:** Discards ticks based on whether the value of the attribute specified by FIELD differs from the value of the same attribute in the surrounding ticks more times than a given threshold.

Although this EP removes a bad tick from the time series, it still uses the bad tick's value when determining whether subsequent ticks are bad or not.

Also, when the query is running in CEP mode only the previous 5 ticks are compared against (because future ticks are not available yet).

Python class name: SkipBadTick

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **JUMP_THRESHOLD** (numeric)

A threshold to determine if a tick is "good" or "bad."

Good ticks are the ticks whose FIELD value differs less than JUMP_THRESHOLD times from the FIELD's value of less than or half of the surrounding *n* ticks.

A tick would be "bad" even if a simple majority of comparisons determines as such (by default that would be 6 comparisons [10/2 + 1]).
 Default: 2

- [**FIELD**](_reference/FilterParams.md) (string)
- **NUM_NEIGHBOR_TICKS** (integer)

The number of ticks before this tick and after this tick to compare a tick against. By default, 5 ticks before the tick (if available) and 5 ticks after the tick (if available) are compared to the tick.
 Default: 5

- **USE_ABSOLUTE_VALUES** (Boolean)

When set to true, use absolute values of numbers when checking whether they are within the jump threshold.
 Default: false

**Examples:** Only keep ticks whose price did not jump by more than 5% relative to the surrounding ticks.

SKIP_BAD_TICK (1.05, PRICE, false)

See the SKIP_BAD_TICK example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, discard, threshold
