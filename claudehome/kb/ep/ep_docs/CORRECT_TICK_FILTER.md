---
name: CORRECT_TICK_FILTER
kind: event_processor
category: Filter
source: ep_guide/EP/CORRECT_TICK_FILTER.htm
---

# CORRECT_TICK_FILTER

**Type:** Filter

**Description:** This allows one to view data as it was as of any point in time. Correction or cancellation ticks will be applied if they arrived before the time specified by AS_OF_TIME (DISCARD_ON_MATCH = False), and if they were applied to the ticks that arrived after that as_of time.

Python class name: CorrectTickFilter

**Input:** A time series of ticks.

**Output:** On IF output branch, a time series of ticks, with correction and cancelllations that arrived after the as_of_time not applied to the ticks that arrived before or at the the as_of_time. On the ELSE output branch, the correct ticks, incorrect copies of which arrived before or at the as_of_time, which were corrected after as_of_time will be propagated. The ticks propagated on IF and ELSE branches get swapped when DISCARD_ON_MATCH=true. 

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **AS_OF_TIME** (YYYYMMDDhhmmss)

The cut-off time, in the timezone of the query, for the correction tick or cancellation to be applied (the correction or cancellation must happen before or at this cut-off time, or the original (corrected or cancelled) tick must arrive after this cutoff time,  for this correction or cancellation to affect the output of this EP). The special value NOW (stands for "as of now") ensures that only the corrected ticks are being sent to the output stream. Special value 0 (stands for "beginning of time") results in the propagation of all uncorrected ticks and correction ticks as part of the stream. Default value: NOW.

**Examples:**

Filter out corrections/cancellations that happened after 20050103120000. All corrections time stamped later than that will be sent as part of the stream. The ones time stamped before it will be applied and the original tick will not be in the output stream. The returned view of data is as of 20050103120000.

CORRECT_TICK_FILTER (20050103120000, false)

See the CORRECT_TICK_FILTER example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, view, data, corrected, cancellation, as of time
