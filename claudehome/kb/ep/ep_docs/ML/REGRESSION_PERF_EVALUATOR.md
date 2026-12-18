---
name: REGRESSION_PERF_EVALUATOR
kind: event_processor
category: Aggregation
source: ep_guide/EP/ML/REGRESSION_PERF_EVALUATOR.htm
---

# REGRESSION_PERF_EVALUATOR

**Type:** Aggregation

**Description:** For each bucket, computes and outputs the specified prediction performance metrics.

Python class name: Ml_regressionPerfEvaluator

**Input:** A time series of ticks containing a filed representing predicted value and a field representing the actual (expected) value.

**Output:**The set of [regression performance metrics](../_reference/MLAlgorithmsInOneTick.md) computed over each bucket.

**Parameters:** See [parameters common to generic aggregations](../_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](../_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](../_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](../_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](../_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](../_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](../_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](../_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](../_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**ALL_FIELDS_FOR_SLIDING**](../_reference/AggregationParams.md) (Boolean)
- [**PARTIAL_BUCKET_HANDLING**](../_reference/AggregationParams.md) (enumerated type)
- **FIELD_NAME_OF_EXPECTED_VALUE** (string) - the field name where the actual value (post-factum evaluated label) is recorded.
- **FIELD_NAME_OF_PREDICTED_VALUE**(string) - the field name where predicted value is recorded.
- [**GROUP_BY**](../_reference/AggregationParams.md) (string)

**Notes:** See the [notes on generic aggregations](../_reference/Aggregations.md).

**Examples:** See the evaluate example in ml_dlib_regression.otq.

[Generic aggregations](../_reference/GenericAggregations.md)

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
