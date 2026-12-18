---
name: DATA_SNAPSHOT
kind: event_processor
category: Aggregation
source: ep_guide/EP/DATA_SNAPSHOT.htm
---

# DATA_SNAPSHOT

**Type:** Aggregation

**Description:** Returns time series state at the end of each bucket interval. Based on a specified set of fields (referred below as state key fields), this EP outputs the latest tick in effect at the end of the bucket interval, for each unique combination of values of those fields. This EP does not search back from the start time for the initial state, and thus is expected to be used after the [PREPEND_INITIAL_STATE](PREPEND_INITIAL_STATE.md) EP.

Python class name: DataSnapshot

**Input:** A time series of ticks.

**Output:** A time series of time series states, a time series state for each bucket.

**Parameters:** See [Parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (Boolean)
- **SHOW_ONLY_CHANGES** (Boolean)

When set to true, the output stream carries only changes to the state of the time series. The representation is as follows:

 - Changed and added levels are represented by themselves.
 - Deleted levels are shown with the value of field specified by DELETE_STATE_KEY_INDICATOR_FIELD_NAME set to the value specified by DELETE_STATE_KEY_INDICATOR_FIELD_VALUE.

Correct detection of update boundaries may require setting the BOOK_DELIMITERS option.
 Default: false

- **BOOK_DELIMITERS** (enumerated)

When set to "D," an extra tick is created at the end of each time series state. Also, an additional column, called DELIMITER, is added to output ticks. The extra tick has values of all fields set to the defaults (0,NaN,""), except the delimiter field, which is set to "D." All other ticks have the DELIMITER set to zero (0).
 Default: NONE

- **EMPTY_STATE_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that the state of a time series is empty.
 Default: TICK_STATUS

- **EMPTY_STATE_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by parameter EMPTY_STATE_INDICATOR_FIELD_NAME that indicates that the state of a time series is empty.
 Default: 31

- **DELETE_STATE_KEY_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that the state key of a given tick is no longer a part of the state of a time series.

- **DELETE_STATE_KEY_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by the DELETE_STATE_KEY_INDICATOR_FIELD_NAME parameter, which indicates that the state key of a given tick is no longer a part of the state of a time series.

**Examples:** See the book_snapshot_show_only_changes, book_snapshot_running, and book_snapshot_running_show_only_changes examples in data_snapshot.otq.

[Aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
