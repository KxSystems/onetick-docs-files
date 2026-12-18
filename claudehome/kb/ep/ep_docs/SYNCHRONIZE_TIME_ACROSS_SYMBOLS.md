---
name: SYNCHRONIZE_TIME_ACROSS_SYMBOLS
kind: event_processor
category: Sort
source: ep_guide/EP/SYNCHRONIZE_TIME_ACROSS_SYMBOLS.htm
---

# SYNCHRONIZE_TIME_ACROSS_SYMBOLS

**Type:** Sort

**Description:** Propagates sorted time series of ticks.

This event processor was designed to be used in load transformers. Generally, ticks flow to the output, sorted per symbol. However, there is no guarantee that sorting will be done across symbols.
 Thus, if for instance the event processor [WRITE_TO_RAW](WRITE_TO_RAW.md) is used as the output node of the transformer, it overrides out of order timestamps consequently yielding data loss. To overcome such kind of problems, you can insert **SYNCHRONIZE_TIME_ACROSS_SYMBOLS** just above these kind of event processors.

Nevertheless, **SYNCHRONIZE_TIME_ACROSS_SYMBOLS** can be also used in ordinary queries. When used in a query, it sorts per symbol batch.

Python class name: SynchronizeTimeAcrossSymbols

**Input:** A time series of ticks

**Output:** A sorted time series of ticks

**Parameters:**

- **EXPECTED_INPUT_PATTERN**

**SYNCHRONIZE_TIME_ACROSS_SYMBOLS** can perform better if it has information about its input pattern.
 Currently supported input patterns are GENERIC, AGGR_BUCKETS, and AGGR_BUCKETS_WITH_INFREQ_HRTBTS. While GENERIC mode is supposed to handle all possible input patterns, AGGR_BUCKETS and AGGR_BUCKETS_WITH_INFREQ_HRTBTS are designed to handle aggregations having their BUCKET_TIME=BUCKET_END more optimally.

AGGR_BUCKETS should be used when heartbeat interval is less than or equal to bucket time interval.

AGGR_BUCKETS_WITH_INFREQ_HRTBTS can be always used instead of AGGR_BUCKETS, though it may perform a little bit worse.

Incorrectly setting an expected input pattern will yield undefined behavior.
 Default: GENERIC

**Examples:**

EXPECTED_INPUT_PATTERN()

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, values, character, compare, match
