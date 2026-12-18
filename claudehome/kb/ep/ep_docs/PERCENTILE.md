---
name: PERCENTILE
kind: event_processor
category: Transformer
source: ep_guide/EP/PERCENTILE.htm
---

# PERCENTILE

**Type:** Transformer

**Description:** For each bucket, propagates its *n*-1 *n*-quantiles where a comparison between ticks is done using a specified set of tick fields. A new field (QUANTILE) with the quantile number is added. For more details, see Quantile. See Estimating the quantiles of a population *R-7, Excel* row for the precise formula used.

Python class name: Percentile

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- **NUMBER_OF_QUANTILES** (integer)

Specifies the number *n* of quantiles. Setting it to 2 will propagate only one tick - the median.
 Default: 2

- **INPUT_FIELD_NAMES** (field_name [DESC|ASC], [field_name [DESC|ASC]],…)

INPUT_FIELD_NAMES should contain numeric field names.
 Unless otherwise specified, DESC will be used as the default comparison order for all fields in INPUT_FIELD_NAMES.

- **OUTPUT_FIELD_NAMES** (field_name,[field_name],…)

OUTPUT_FIELD_NAMES and INPUT_FIELD_NAMES must have the same number of fields.
 If not set, OUTPUT_FIELD_NAMES will be equal to INPUT_FIELD_NAMES.

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
