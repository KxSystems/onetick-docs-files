---
name: MERGE_NONBOUND_SYMBOLS
kind: event_processor
category: Union
source: ep_guide/EP/MERGE_NONBOUND_SYMBOLS.htm
---

# MERGE_NONBOUND_SYMBOLS

**Type:** Union

**Description:** Merges ticks from multiple input streams into a single output stream.

This EP is now considered obsolete, since dynamic symbol discovery is now supported for bound symbol lists. MERGE_NONBOUND_SYMBOLS EP came into existence mainly due to the lack of support, at that time, for dynamic symbol discovery for bound symbols.

Unlike with MERGE EP, MERGE_NONBOUND_SYMBOLS EP merges non-bound symbols. The primary objective of such behavior is to allow merged symbols to be processed in different CEP threads before they reach this EP when then serializes all its input messages into a single stream of output ticks. One additional benefit of this behavior is that symbols merged by this EP can be discovered dynamically, as CEP query is proceeding. 

Also, unlike MERGE EP, currently this event processor does not add any fields to input ticks. This is to avoid any performance penalty when merging multiple streams in the CEP query. If needed, ADD_FIELD(s) EP or MERGE EP without any symbols bound to it could be used on inputs of MERGE_NONBOUND_SYMBOLS EP to add fields such as SYMBOL_NAME, TICK_TYPE, and DB_NAME.

A disadvantage of MERGE_NONBOUND_SYMBOLS EP is that it changes the primary timestamp of the input ticks to the current time. This is to preserve chronological order of ticks it produces without adding any latency. 

Notice that this EP should not be used at all in the historical queries, since this EP expects that ticks from different symbols arrive from any given thread in a strictly chronological sequence, and across threads in nearly chronological sequence (such that this EP would reorder ticks in a not significant way). When issuing queries in historical mode, please use MERGE EP in place of MERGE_NONBOUND_SYMBOLS EP, using non-bound symbol list as one bound to MERGE.

Python class name: MergeNonboundSymbols

**Input:** Multiple time series of ticks.

**Output:** A single, merged time series of ticks.

**Parameters:**

Currently, all input ticks must have the same schema.

[Unions](_reference/Unions.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tick.Edit, merge, combine, series, gaps, fill, composite, multiple streams
