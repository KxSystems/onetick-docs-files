---
name: Aggregations
kind: reference
category: Guide
source: ep_guide/EP/Aggregations.htm
---

# Aggregations

﻿

Aggregations are event processors (EPs) that group streaming input ticks into buckets and output a single tick per bucket. The output tick may represent the result of a calculation or a selection that is performed on bucket ticks. For example:

- [VWAP](../VWAP.md) outputs a tick (for each bucket) that comprises the volume-weighted average price, calculated for all ticks in the bucket.
- [FIRST_TICK](../FIRST_TICK.md) outputs the first tick of each bucket.

See OMD/one_market_data/one_tick/docs/otqs/AGGREGATION_BUCKET_SPECIFICATIONS_EXAMPLES.otq for various ways of specifying bucketing.

See OMD/one_market_data/one_tick/docs/otqs/AGGREGATION_PARAMETER_EXAMPLES.otq for examples demonstrating the use of other parameters.

- [Generic aggregations](GenericAggregations.md)

Unless noted otherwise, when the parameter [IS_RUNNING_AGGR](AggregationParams.md) is set to true, corrections and cancellations ARE NOT taken into account and the aggregation is not recomputed—this functionality will be added in the future. When multiple ticks are output simultaneously by an aggregation EP and its GROUP_BY parameter is not empty, these ticks are sorted according to their values for the fields used in GROUP_BY parameter.

- [Aggregations specific to Order Books](OBAggregations.md)

When [IS_RUNNING_AGGR](AggregationParams.md) is set to true, [BUCKET_INTERVAL](AggregationParams.md) must be 0 for all [OB_](OBAggregations.md) EPs. Otherwise, BUCKET_INTERVAL is used to determine the times when the recalculation (such as book snapshot) is performed.

- [Meta Aggregations](MetaAggregations.md)

Multiple aggregations can be grouped together using a special EP called [COMPUTE](../COMPUTE.md). This allows multiple aggregating EPs to be computed in a single node.

- [External language interpreters](Interpreters.md)

These event processors evaluate expressions in external languages.
