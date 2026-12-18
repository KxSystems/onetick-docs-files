---
name: RANKING
kind: event_processor
category: Transformer
source: ep_guide/EP/RANKING.htm
---

# RANKING

**Type:** Transformer

**Description:** RANKING sorts a series of ticks over a bucket interval using a specified set of tick fields and adds a new field (RANKING) with the position of the tick in the sort order or the percentage of ticks with values less than or equal to the value of the tick.

RANKING does not affect the order of the outputted ticks.

Python class name: Ranking

**Input:** A time series of ticks.

**Output:** A time series of ticks.

 

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- **RANK_BY** (field_name [DESC|ASC], [field_name [DESC|ASC]],…)
- **SHOW_RANK_AS** (enumerated type)

 - When set to ORDER, the RANKING field contains the position of the tick in the sort order.
 - When set to PERCENT_LE_VALUES, the RANKING field contains the percentage of ticks that have higher or equal value of the position in the sort order, relative to the tick.
 - When set to PERCENT_LT_VALUES, the RANKING field contains the percentage of ticks that have higher value of the position in the sort order, relative to the tick.
 - When set to PERCENTILE_STANDARD, the RANKING field contains the percentile rank of the tick in the sort order, i.e., the percentage plus the half percentage of the ticks that have respectively higher and equal value of the position in the sort order, relative to the tick. For more details, see Percentile Rank.

 Default: ORDER
- **INCLUDE_TICK_IN_PERCENTAGE** (Boolean)

Specifies whether the current tick must be included in the set of ticks, with respect to which percentage values are calculated. If INCLUDE_TICK_IN_PERCENTAGE is not set and SHOW_RANK_AS is PERCENTILE_STANDARD, the value TRUE will be used. If INCLUDE_TICK_IN_PERCENTAGE is not set and SHOW_RANK_AS is *not* PERCENTILE_STANDARD, the value FALSE will be used.

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)

**Example**: We'll sort ticks by **SIZE** value in 5-minutes interval buckets.

See the RANKING example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
