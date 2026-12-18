---
name: GENERIC_AGGREGATION
kind: event_processor
category: Aggregation
source: ep_guide/EP/GENERIC_AGGREGATION.htm
---

# GENERIC_AGGREGATION

**Type:** Aggregation

**Description:** For each bucket, propagates the ticks to provided query and outputs the result. After each bucket, the query will be reset.

Python class name: GenericAggregation

**Input:** A time series of ticks.

**Output:** A new time series of ticks with the values computed by provided query.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **QUERY_NAME** (string)

Specifies the query that will be used for computations.
 Note that currently only EPs that support dynamic symbol change could be used in the provided query.
 Also, there is no limitation on the number of resulting ticks.
 Default: empty

- **OTQ_PARAMS** (string)

Specifies parameters that will be passed to the query.
 Default: empty

- **BUCKET_DELIMITERS** (string)

When set to D, an extra tick is created after each bucket. Also, an additional column, called DELIMITER, is added to output ticks. The extra tick has values of all fields set to the defaults (0,NaN,""), except the delimiter field, which is set to D. All other ticks have the DELIMITER set to 0 zero.
 Default: empty

- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)

 

**Note:** To be able to use GENERIC_AGGREGATION inside [COMPUTE](COMPUTE.md) EP, one should add LAST_TICK with DEFAULT_TICK set at the end of the aggregator query. This must be done to be sure that aggregator query will return exactly one tick for each bucket.

**Examples:** See the following:

GENERIC_AGGREGATION_EXAMPLE.otq

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, generic, aggregation
