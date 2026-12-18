---
name: COMPUTE
kind: event_processor
category: Aggregation
source: ep_guide/EP/COMPUTE.htm
---

# COMPUTE

**Type:** Aggregation

**Description:** For each bucket computes multiple aggregations, all of which take the same parameters and input series.

Python class name: ComputeEp

**Input:** A time series of ticks

**Output:** Multiple time series of modified ticks: one time series for each aggregation, one tick for each bucket period

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- **COMPUTE** (A list of aggregations)

The list of aggregations should be specified in the following format:

<aggregation1>(<param1>='<value1>',<param2>='<value2>',...) label1, <aggregation2>(<param1>='<value1>',<param2>='<value2>',...) label12

Labels are optional: if the label is omitted, the aggregation name is used as the label. Output attributes of each aggregation in the COMPUTE parameter are named <label>.<output attribute name> or just <label>, if APPEND_OUTPUT_FIELD_NAME is set to false.

You can use an extra parameter REGEX with each aggregation in COMPUTE. For each field from the tick descriptor that matches the provided regex, a new aggregation is added to the list. Matched parts can be used to specify parameters and labels (see examples). Note that aggregations are created only when the first tick descriptor arrives, otherwise the operation is ignored.

For each aggregation in COMPUTE, parameters are optional: aggregation-specific defaults are used for omitted parameters. Parameter names are the same as the ones used by the aggregation when it is run outside of COMPUTE.

Note that COMPUTE does not work with [aggregation EPs](_reference/Aggregations.md) that return multiple ticks per bucket interval.

- **SHOW_ALL_FIELDS** (Boolean)

If both IS_RUNNING_AGGR and SHOW_ALL_FIELDS are set to true, output ticks include all fields from the input ticks. Also, in this case, output ticks are created only when a tick enters  the sliding window.
 If [IS_RUNNING_AGGR](COMPUTE.md) is set to true and SHOW_ALL_FIELDS are set to WHEN_TICKS_EXIT_WINDOW, output ticks include all fields from the input ticks. Also, in this case, output ticks are created only when a tick leaves the sliding window.
 If IS_RUNNING_AGGR is set to true but SHOW_ALL_FIELDS is set to false, an output tick is created both when a tick enters and when a tick exits  the sliding window.

 Default: false

- **SHOW_INTERVALS_WITHOUT_TICKS** (Boolean)

If set to false,  and BUCKET_INTERVAL > 0, output ticks are not produced for the bucket intervals during which no input tick arrived.
 If set to false,  and OUTPUT_INTERVAL > 0, output ticks are not produced for the output intervals during which no input tick arrived.

 Default: true

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- **APPEND_OUTPUT_FIELD_NAME** (Boolean)

If true (default), output attributes of each aggregation in the COMPUTE parameter are named as <aggregation label>.<output attribute name>.
 If false, output attributes of each aggregation in the COMPUTE parameter are named as <aggregation label>. When set to false, there can be only one output attribute for each aggregation.

**Examples:**

The following example computes the 1-minute price HLOC (high-low-open-close).

COMPUTE(COMPUTE="HIGH,LOW,LAST,FIRST",BUCKET_INTERVAL=60)

The following example computes the 1-minute bid and ask volume (high-low-open-close)

COMPUTE(COMPUTE=" SUM(INPUT_FIELD_NAME='ASK_SIZE') ask_volume, SUM(INPUT_FIELD_NAME='BID_SIZE') bid_volume",BUCKET_INTERVAL=60)

The following example computes the average for each field that has the _PRICE suffix.

COMPUTE(COMPUTE="AVERAGE(REGEX='(.*)_PRICE', INPUT_FIELD_NAME='\0') avg_price_for_\1", BUCKET_INTERVAL=3600)

See the STAT1 example in AGGREGATION_COMPUTE_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: batch, aggregations, multiple, compute, show all
