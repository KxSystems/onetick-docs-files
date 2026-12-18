---
name: VWAP
kind: event_processor
category: Aggregation
source: ep_guide/EP/VWAP.htm
---

# VWAP

**Type:** Aggregation

**Description:** For each bucket, computes the volume-weighted average price.

Python class name: Vwap

**Input:** A time series of ticks containing numeric fields named **PRICE** and **SIZE.**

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
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- **PRICE_FIELD_NAME** (string)

The name of the field carrying the price value.
 Default: PRICE

- **SIZE_FIELD_NAME** (string)

The name of the field carrying the size value.
 Default: SIZE

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:**

See the VWAP_and_Running_VWAP example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: algo, volume-weighted, price, size, weighted, average price
