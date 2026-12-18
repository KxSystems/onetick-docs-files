---
name: VOLUME_LIMIT
kind: event_processor
category: Filter
source: ep_guide/EP/VOLUME_LIMIT.htm
---

# VOLUME_LIMIT

**Type:** Filter

**Description:** Propagates ticks based on the comparison of their total trading volume to the value specified by the parameter **MAX_VOLUME**.

Python class name: VolumeLimit

**Input:** A time series of ticks containing a field named SIZE.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- **[DISCARD_ON_MATCH](_reference/FilterParams.md)** (Boolean)
- **MAX_VOLUME** (numeric)
- **TICK_HANDLING_AT_CROSSED_BOUNDARY** (enum)

The possible values are DISCARD and PROPAGATE. If the handling mode is PROPAGATE, tick, for which total trading volume will become larger than MAX_VOLUME, will be propagated,otherwise it will not.
 Default: DISCARD

**Examples:** Filter out ticks after the cumulative volume exceeds 1 million shares.

VOLUME_LIMIT (1000000, false)

See the VOLUME_LIMIT example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, volume
