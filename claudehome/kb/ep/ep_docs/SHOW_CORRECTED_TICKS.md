---
name: SHOW_CORRECTED_TICKS
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_CORRECTED_TICKS.htm
---

# SHOW_CORRECTED_TICKS

**Type:** Filter

**Description:** This event processor shows ticks which were corrected or canceled within the interval of the query. Only corrected and correction ticks will be propagated.

A **TICK_STATUS** field is added to each tick.

For **Corrections**:

- Old tick **TICK_STATUS** = **5**
- New tick **TICK_STATUS** = **6**

For **Cancellations**:

- Old tick **TICK_STATUS** = **4**
- New tick **TICK_STATUS** = **7**

Python class name: ShowCorrectedTicks

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** There are no parameters for this event processor.

**Examples:** Show all ticks corrected within the time interval:

SHOW_CORRECTED_TICKS ()

See the SHOW_CORRECTED_TICKS example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Show, corrected, filter, screen, show
