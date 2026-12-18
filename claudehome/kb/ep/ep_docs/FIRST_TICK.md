---
name: FIRST_TICK
kind: event_processor
category: Aggregation
source: ep_guide/EP/FIRST_TICK.htm
---

# FIRST_TICK

**Type:** Aggregation

**Description:** For each bucket, propagates only its first tick (or first *n* ticks), adding the field with the timestamp of the tick. If a bucket is empty, no tick is sent to the output stream.

Python class name: FirstTick

**Input:** A time series of ticks.

**Output:** A time series of ticks, *n* ticks for each bucket.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **NUM_TICKS** (integer)

Specifies the *n* number of ticks (from the first tick) to propagate. Setting it to 1 will propagate only the first tick, while 2 will propagate the first 2 ticks.

- **DEFAULT_TICK** ( field_name [type specification] [(default value)] [,field_name [type specification] [(default value)]] )

A comma-separated list of fields that should match to schema of the input stream.
 When DEFAULT_TICK is set, exactly one tick with default values will be created for each empty bucket. If no default value is specified for a field in the list, then double/decimal fields will be initialized to NaN, integer fields (of all sizes) and timestamp fields will be initialized to 0 and string fields will be initialized to an empty string.
 The list of supported types are listed [here](_reference/FieldTypeDeclarations.md).
 Default: empty

- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- **KEEP_INITIAL_SCHEMA** (Boolean)

If set to true, and if the input schema changes, all input ticks after that change will be converted to have the initial input schema .
 Default: false

- **ORDER_BY_TICK_TIME** (Boolean)

If set to true, order output ticks chronologically, according to the values of TICK_TIME field, across all GROUP_BY keys. The value of parameter GROUP_BY must be non-empty for this parameter to be set.
 Default: false

**Examples**: See the FIRST_LAST_TICK example in AGGREGATION_FIRST_LAST_EXAMPLES.otq and FIRST_TICK in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Data, first, data, sample, set, output, first tick
