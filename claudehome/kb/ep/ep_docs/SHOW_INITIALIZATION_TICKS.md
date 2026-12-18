---
name: SHOW_INITIALIZATION_TICKS
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_INITIALIZATION_TICKS.htm
---

# SHOW_INITIALIZATION_TICKS

**Type:** Filter

**Description:** Propagates only the ticks that arrived before start time of the query (initialization ticks) and makes them visible. Normally such ticks are not visible. The ticks are output in the order opposite to the order of their original timestamps. The timestamp of the ticks is set to the start time of the query. To see the original timestamp, add another field to the tick and assign original timestamp to it using the ADD_FIELD(s) EP.

To avoid affecting results of the EPs which require initialization ticks, while observing the initialization ticks they are receiving, this EP should be created on a separate branch, as shown in the example.

Python class name: ShowInitializationTicks

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each tick.

**Parameters:** None

**Examples:**

See SHOW_INITIALIZATION_TICKS_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Show, show, all, everything, unhide
