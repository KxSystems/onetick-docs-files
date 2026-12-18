---
name: SHOW_HIDDEN_TICKS
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_HIDDEN_TICKS.htm
---

# SHOW_HIDDEN_TICKS

**Type:** Filter

**Description:** Propagates all of a tick's fields without changing their values. Propagates all ticks, even those with a status not equal to 0, which are normally hidden.

Use this EP to display all original ticks and correction ticks in the same time series in the same time sequence in which they were originally sent with a filter to remove unneeded TICK_STATUS values.

Python class name: ShowHiddenTicks

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each input tick.

**Parameters:** None

**Examples:**

SHOW_HIDDEN_TICKS()

See the SHOW_HIDDEN_TICKS example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Show, show, all, everything, unhide
