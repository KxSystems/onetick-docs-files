---
name: HIDE_TICKS_WITH_STATUS
kind: event_processor
category: Other
source: ep_guide/EP/HIDE_TICKS_WITH_STATUS.htm
---

# HIDE_TICKS_WITH_STATUS

**Type:** Other

**Description:** This EP has effect that is opposite to the effect of [SHOW_HIDDEN_TICKS](SHOW_HIDDEN_TICKS.md) EP. It makes visible ticks with TICK_STATUS not equal to 0 or 8 (which stands for INSERT) become invisible and treated the same way all invisible ticks are treated. It can be used to construct or fix order books, as well as to inject or modify correction/cancellation ticks.

Python class name: HideTicksWithStatus

**Input:** A time series of ticks.

**Output:** A time series of ticks, with ticks having TICK_STATUS not equal to 0 or 8 made invisible.

**Parameters:** None

**Examples:**

HIDE_TICKS_WITH_STATUS()

See HIDE_TICKS_WITH_STATUS in OTHER_EXAMPLES.otq.

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Show, show, all, everything, unhide
