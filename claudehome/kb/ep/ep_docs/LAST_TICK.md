---
name: LAST_TICK
kind: event_processor
category: Aggregation
source: ep_guide/EP/LAST_TICK.htm
---

# LAST_TICK

**Type:** Aggregation

**Description:** For each bucket, propagates only its last tick (or last *n* ticks), adding the field with the timestamp of the tick. If a bucket is empty, no tick is sent to the output stream.

Python class name: LastTick

**Input:** A time series of ticks.

**Output:** A time series of ticks, *n* ticks for each bucket.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- **NUM_TICKS** (integer)

Specifies the number (*n*) of ticks (from the last tick) to propagate.

Setting it to 1 will propagate only the last tick; 2 will propagate the last 2 ticks.

- **DEFAULT_TICK** (field_name type specification [,field_name type specification] )

A comma-separated list of fields that should match to schema of the input stream.
 When DEFAULT_TICK is set, exactly one tick with default values will be created for each empty bucket.
 If no default value is specified for a missing field in the list, then *double/decimal* fields will be initialized to NaN, *integer* fields (of all sizes) and *timestamp* fields will be initialized to 0, and *string* fields will be initialized to an empty string.
 Supported types are listed [here](_reference/FieldTypeDeclarations.md).
 Default: empty

- **TIME_SERIES_TYPE** (enumerated type)

If set to STATE_TS, the latest ticks before the current bucket will be used as initial ticks for the current bucket in the computation of LAST_TICK. If set to EVENT_TS, only ticks from the current bucket will be used in the computation of LAST_TICK.
 Default: EVENT_TS

- **KEEP_INITIAL_SCHEMA** (Boolean)

If set to true, and if the input schema changes, all input ticks after that change will be converted to have the initial input schema.
 Default: false

- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- **ORDER_BY_TICK_TIME** (Boolean)

If set to true, order output ticks chronologically, according to the values of TICK_TIME field, across all GROUP_BY keys. The value of parameter GROUP_BY must be non-empty for this parameter to be set.
 Default: false

**Note:** Running PASSTHROUGH along with LAST_TICK would produce the same desired results ordinarily obtained from the [IS_RUNNING_AGGR](_reference/AggregationParams.md) parameter.

**Note:** Presence of DEFAULT_TICK is mandatory when LAST_TICK is used inside COMPUTE EP.

**Examples:** See the LAST_TICK example in AGGREGATION_EXAMPLES.otq and FIRST_LAST_TICK in AGGREGATION_FIRST_LAST_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Tags: Tick.Data, outputs, last, add, timestamp, empty
