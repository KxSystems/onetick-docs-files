---
name: ORDER_BY_AGGR
kind: event_processor
category: Aggregation
source: ep_guide/EP/ORDER_BY_AGGR.htm
---

# ORDER_BY_AGGR

**Type:** Aggregation

**Description:** For each bucket propagates at most *N* sorted ticks, where sorting is done using the specified set of tick fields.

Python class name: OrderByAggr

**Input:** A time series of ticks.

**Output:** A time series of ticks, *N* ticks for each bucket.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (string)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **NUM_TICKS** (integer)

The number of sorted ticks to be propagated for each bucket.

 Special value ALL will propagate every tick in each bucket.
 Default: 1

- **ORDER_BY** (string [DESC|ASC], [string [DESC|ASC]])

A comma-separated list of field name/sorting direction pairs. TIMESTAMP can be used as a field name. When some ticks have the same values for all listed fields, they are propagated in the same order in which they arrived.
 Default: DESC

- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)

 

**Example:** See the ORDER_BY_AGGR example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)

Tags: Tick.Data, gets, timestamp, first, last, highest, max
