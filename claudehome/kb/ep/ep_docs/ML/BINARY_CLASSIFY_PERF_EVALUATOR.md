---
name: BINARY_CLASSIFY_PERF_EVALUATOR
kind: event_processor
category: Aggregation
source: ep_guide/EP/ML/BINARY_CLASSIFY_PERF_EVALUATOR.htm
---

# BINARY_CLASSIFY_PERF_EVALUATOR

**Type:** Aggregation

**Description:** For each bucket, computes and outputs the specified prediction performance metrics.

Python class name: Ml_binaryClassifyPerfEvaluator

**Input:** A time series of ticks containing a filed representing predicted probability and a field representing the actual (expected) value (-1 or +1).

**Output:** The set of [binary performance metrics](../_reference/MLAlgorithmsInOneTick.md) computed over each bucket.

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
- **FIELD_NAME_OF_PREDICTED_VALUE**(string) - the field name where the predicted probability is recorded.
- **PROBABILITY_THRESHOLD** - the double value from (0, 1) interval which will be used to classify predicted probabilities into positive and negative classes. If not specified then the best threshold computed from ROC Curve will be used.
- **PROBABILITY_THRESHOLD_GRANULARITY** - is used to compute the [Area under ROC Curve](../_reference/MLAlgorithmsInOneTick.md) metric. The ROC Curve is plotted according to different threshold values from [0, 1] interval, and this option defines the iteration step. The value should be in (0, 0.5] range. Default: 0.05
- [**GROUP_BY**](../_reference/AggregationParams.md) (string)

**Notes:** See the [notes on generic aggregations](../_reference/Aggregations.md).

**Examples:** See the predict and stream examples in ml_dlib_classify.otq.

[Generic aggregations](../_reference/GenericAggregations.md)

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
