---
name: TS_SUBTRACT
kind: event_processor
category: Aggregation
source: ep_guide/EP/TS_SUBTRACT.htm
---

# TS_SUBTRACT

**Type:** Aggregation

**Description:** Computes the difference of the latest values of some attribute between two input time series.

Python class name: TsSubtract

**Input:** Two time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**ALL_FIELDS_FOR_SLIDING**](_reference/AggregationParams.md) (Boolean)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **INPUT_FIELD1_NAME** (string)

The name of the field of the first time series (from which we are subtracting) in the format <ts_name>.FIELD_NAME.

- **INPUT_FIELD2_NAME** (string)

The name of the field of the second time series (which we are subtracting) in the format <ts_name>.FIELD_NAME.

- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- **KEEP_ZERO_DURATION_TICKS** (Boolean)

When set to false, output ticks that last 0 time are discarded from the output.

Such ticks can result when some ticks in the first time series have the same timestamps as the ticks in the other time series. When the tick from the first time series arrives, the tick with the same timestamp from the other time series may not have arrived yet, so the computed output tick would contain the difference between the new tick from the first time series and the oldest tick from the second time series. But when the new tick from the second time series, with the same timestamp, arrives, the computed output tick will contain the difference between new ticks from the first and second time series. Timestamps of the output ticks would be the same, and the first difference would be undesirable when computing the difference between two same-sized vectors.
 Default: false

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:** Compute the difference of returns between two portfolios, where relative names of two portfolio files are specified as input symbols:

[CSV_FILE_LISTING](CSV_FILE_LISTING.md)()

[QUERY_SYMBOLS](QUERY_SYMBOLS.md)(20050103)

[PREVAILING_PRICE](PREVAILING_PRICE.md)(0,true,AS_SEPARATE_BUCKET,VALUE,,true)

[PORTFOLIO_PRICE](PORTFOLIO_PRICE.md)(60,false,AS_SEPARATE_BUCKET,BOTH)

[RETURN](RETURN.md) (0, true, false, AS_SEPARATE_BUCKET, RETURN,VALUE)

TS_SUBTRACT(0,SECONDS,,true,AS_SEPARATE_BUCKET,RETURN,RETURN,,,false)

See the TS_SUBTRACT example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, time series, subtract, difference, minus, spread
