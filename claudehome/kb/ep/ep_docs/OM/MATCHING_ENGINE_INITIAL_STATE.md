---
name: MATCHING_ENGINE_INITIAL_STATE
kind: event_processor
category: Transformer
source: ep_guide/EP/OM/MATCHING_ENGINE_INITIAL_STATE.htm
---

# MATCHING_ENGINE_INITIAL_STATE

**Type:** Transformer

**Description:**  This EP is used, under the hood, by [OM::MATCHING_ENGINE_SIMPLE](MATCHING_ENGINE_SIMPLE.md) EP in order to recover its initial state when a query that includes [OM::MATCHING_ENGINE_SIMPLE](MATCHING_ENGINE_SIMPLE.md) EP is starting.  

Based on a specified set of fields (referred below as state key fields) for which every unique combination of their values has an associated state, this EP outputs the latest tick before the start time for each unique combination of values of those fields, followed by the last atomic group of ticks prior to the query's start time. In other words, this EP produces the time series state at the start time of the query, followed by the last, possibly incomplete, atomic group of ticks. The time series state, if not empty, is surrounded by a tick with TICK_STATUS=32 (beginning of the atomic group) and a tick with TICK_STATUS=33 (end of the atomic group). The atomic group that follows it consists of a single tick or of a group of ticks that begins with a tick with TICK_STATUS=32 (beginning of the atomic group). The latter group is incomplete if it does not end by a tick with TICK_STATUS=33 (end of the atomic group). If the last atomic group of ticks is incomplete, the time series state does not account for this atomic tick group.

While searching for all unique combinations of values of state key fields, this EP inspects ticks from the start time back into the past, until one of the following occurs:

1. A group of ticks that represent the current state of a time series (state ticks) are found. The EP stops at the last tick from this group going backward. The TICK_STATUS=16 is used to identify state ticks.
2. A tick that indicates that the state is empty is found. The TICK_STATUS=31 is used to identify such ticks.
3. The EP goes back MAX_GO_BACK_SECONDS. In this case, an exception is thrown because the initial state of the time series was not found.

Python class name: Om_matchingEngineInitialState

**Input:** A time series of ticks.

**Output:** A time series of ticks, starting from the ticks that represent a state of the input time series at the start time and followed by the last atomic group of ticks prior to the query's start time.

**Parameters:**

- **MAX_GO_BACK_SECONDS** (integer)

The number of seconds to go back in search of the full state of a time series, which could be an empty state.
 Default: 86400 (one day)

- **STATE_KEY_FIELD_NAMES** (string)

A comma-separated list of state key fields (that is, fields for which every unique combination of their values has associated state). Default value: automatically discovered state key fields of input time series, associated with its tick descriptor. If an input time series includes the BUY_SELL_FLAG field, this field is added to automatically discovered state key fields.

[Transformers](../_reference/Transformers.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)
