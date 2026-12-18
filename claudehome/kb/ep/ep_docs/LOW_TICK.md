---
name: LOW_TICK
kind: event_processor
category: Aggregation
source: ep_guide/EP/LOW_TICK.htm
---

# LOW_TICK

**Type:** Aggregation

**Description:** For each bucket, propagates at the most *n* ticks in it with top lowest values of the input field, adding original timestamps of ticks in the field LOW_TIME. Thus, the bucket output generally contains all ticks with up to the *k*-th lowest value of the input field and part of the ticks with the *k*+1-th lowest value of the input field for some *k* > 0. The ticks with NaN as an input field's value are skipped by this event processor. 

When used outside of COMPUTE EP, LOW_TICK EP produces no ticks if its input contains no ticks or only ticks with NaN input field's vallues. 

When used inside of COMPUTE EP,  when there are no input ticks and the input schema is not known, LOW_TICK EP contributes two fields to the output ticks: VALUE and LOW_TIME, both set to their default values.

When used inside of COMPUTE EP,  when an input schema is known but there are no input ticks that have non-NaN input field's values, all output fields contributed by LOW_TICK EP to the output ticks  have their default values.

Python class name: LowTick

**Input:** A time series of ticks.

**Output:** A time series of ticks, *n* ticks for each bucket.

**Parameters:** See section [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **NUM_TICKS** (integer)

The number of input ticks with the top lowest values of the input field that are to be propagated for each bucket.
 Default: 1

- **NUM_DISTINCT_LOWEST_VALUES** (integer)

The number of distinct values of the input field to collect per bucket. When specified, LOW_TICK propagates all ticks whose input field value ranks among the top *n* distinct lowest values in the bucket. The output may contain more than *n* ticks, but the number of distinct values of the input field in the output will not exceed *n*. This parameter takes effect only when **NUM_TICKS** is at its default value; if **NUM_DISTINCT_LOWEST_VALUES** and a non-default **NUM_TICKS** are both specified, an exception is thrown.
 Default: (empty)

- **SELECTION** (enumerated type)

The two allowed values, FIRST and LAST, of this parameter control the selection of the respective beginning or trailing part of ticks with a *k*+1-th lowest value (see above) of the input field.
 Default: FIRST

- **TIME_SERIES_TYPE** (enumerated type)

If set to STATE_TS, the value of the input field from the latest tick before the current bucket will be used as the initial input value the for current bucket (unless the current bucket has a tick at its start time) in the computation of LOW_TICK. If set to EVENT_TS, only ticks from current bucket will be used in the computation of LOW_TICK.
 Default: EVENT_TS

- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- **KEEP_INITIAL_SCHEMA** (Boolean)

If set to true, and if the input schema changes, all input ticks after that change will be converted to have the initial input schema .
 Default: false

**Example**: For compute 5 lowest tick in 5 minutes buckets:

LOW_TICK(BUCKET_INTERVAL=300,NUM_TICKS=5)

See the LOW_TICK example in AGGREGATION_BASIC_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)

Tags: Tick.Data, outputs, lowest, min, minimum, value, add, timestamp
