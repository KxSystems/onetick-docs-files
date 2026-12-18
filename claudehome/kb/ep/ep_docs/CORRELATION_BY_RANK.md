---
name: CORRELATION_BY_RANK
kind: event_processor
category: Aggregation
source: ep_guide/EP/CORRELATION_BY_RANK.htm
---

# CORRELATION_BY_RANK

**Type:** Aggregation

**Description:** Computes the Spearman rank correlation value between two numeric fields in the aggregation bucket.

Python class name: CorrelationByRank

**Input:** Two time series of ticks with a numeric field in each one.

**Output:** A time series of ticks, one for each bucket, with the field containing rank correlations.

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
- **INPUT_IS_RANKS** (Boolean)

See also [RANKING](RANKING.md).

- [**INPUT_FIELD1_NAME**](_reference/AggregationParams.md) (string)
- [**INPUT_FIELD2_NAME**](_reference/AggregationParams.md) (string)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, rank correlation, nonparametric correlation, Spearman, corr, rank
