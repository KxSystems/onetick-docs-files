---
name: JOIN_WITH_AGGREGATED_WINDOW
kind: event_processor
category: Aggregation
source: ep_guide/EP/JOIN_WITH_AGGREGATED_WINDOW.htm
---

# JOIN_WITH_AGGREGATED_WINDOW

**Type:** Aggregation

**Description:** Computes one or more aggregations on AGGREGATION_INPUT time series and joins the result with each incoming tick from PASS_INPUT time series.

Python class name: JoinWithAggregatedWindow

**Input:** Two time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- **AGGREGATION** (A list of aggregations)

The list of aggregations should be specified in the following format:

<aggregation1>(<param1>='<value1>',<param2>='<value2>',...) label1, <aggregation2>(<param1>='<value1>',<param2>='<value2>',...) label2

Labels are optional: if the label is omitted, the aggregation name is used as the label. Output attributes of each aggregation in the AGGREGATION parameter are named <label>.<output attribute name> or just <label>, if APPEND_OUTPUT_FIELD_NAME is set to false.

You can use an extra parameter REGEX with each aggregation in AGGREGATION. For each field from the tick descriptor that matches the provided regex, a new aggregation is added to the list. Matched parts can be used to specify parameters and labels (see examples). Note that aggregations are created only when the first tick descriptor arrives, otherwise the operation is ignored.

For each aggregation in AGGREGATION, parameters are optional: aggregation-specific defaults are used for omitted parameters. Parameter names are the same as the ones used by the aggregation when it is run outside of AGGREGATION.

Note that AGGREGATION does not work with [aggregation EPs](_reference/Aggregations.md) that return multiple ticks per bucket interval.

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)

When BUCKET_INTERVAL is set to 0, the computation of the aggregation is performed for all ticks starting from the query's start time and until PASS_INPUT tick's timestamp - PASS_SOURCE_DELAY_MSEC, regardless of the value of BUCKET_INTERVAL_UNITS

- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- **BOUNDARY_AGGR_TICK_BEHAVIOR** (NEXT_WINDOW/PREV_WINDOW)

Similar to [BOUNDARY_TICK_BUCKET](_reference/AggregationParams.md).
 If set to NEXT_WINDOW, ticks from AGGREGATION_INPUT with the same timestamp (+PASS_SOURCE_DELAY_MSEC) as the latest ticks from PASS_INPUT will not be included in that tick's joined aggregation.

 Example:
 If a some amount of ticks coming from AGGREGATION_INPUT (A) and PASS_INPUT (P) arrive in the configuration APAPAP_P', where only the P' has an effective timestamp different from the rest, when this parameter is set to :

 - PREV_WINDOW, all P ticks will be joined and passed forward with the aggregation result that includes all A ticks - P3P3P3_P'3
 - NEXT_WINDOW, all P ticks will be joined and passed forward before any A ticks are processed - P0P0P0_P'3

- **APPEND_OUTPUT_FIELD_NAME** (Boolean)

If true (default), output attributes of each aggregation in the COMPUTE parameter are named as <aggregation label>.<output attribute name>.
 If false, output attributes of each aggregation in the COMPUTE parameter are named as <aggregation label>. When set to false, there can be only one output attribute for each aggregation.

- **AGGREGATION_SOURCE** (string)

Name of the input time series that will be fed into the aggregation.

- **PASS_SOURCE** (string)

Name of the input time series that will be joined with the aggregation result.

- **PASS_SOURCE_DELAY_MSEC ** (msecs)

Specifies by how much any incoming tick from the PASS_INPUT is delayed.
 The effective timestamp of a tick from the PASS_INPUT with timestamp T is T - PASS_SOURCE_DELAY_MSEC. This parameter may be negative, in which case ticks from PASS_INPUT will be joined with the aggregation result of a later timestamp

**Examples:**

The following example computes the average price of TRD ticks within one minute of each QTE tick.

JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="AVERAGE(INPUT_FIELD_NAME = 'PRICE')",BUCKET_INTERVAL=60,AGGREGATION_SOURCE='TRD',PASS_SOURCE='QTE')

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: batch, aggregations, multiple, compute, show all
