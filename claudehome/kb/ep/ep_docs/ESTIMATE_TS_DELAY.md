---
name: ESTIMATE_TS_DELAY
kind: event_processor
category: Aggregation
source: ep_guide/EP/ESTIMATE_TS_DELAY.htm
---

# ESTIMATE_TS_DELAY

**Type:** Aggregation

**Description:** Given two time series of ticks, computes how much delay the first input series has in relation to the second. A positive delay indicates that the first series' ticks happen later than the second series' ticks. A negative delay indicates that the second series' ticks happen later instead.

The two series do not necessarily have to be identical with respect to the delay, nor do they have to represent the same quantity (i.e. be of the same magnitude). The only requirement to get meaningful results is that the two series be (linearly) correlated.

 See also: script/verify_computation_estimate_ts_delay.py in the OneTick distribution, which can be used to see exactly what is being computed and verify that OneTick gives the same results as the script.

 Output ticks always have 2 fields:

1. DELAY_MS, which is the computed delay in milliseconds, and
2. CORRELATION, which is the Zero-Normalized Cross-Correlation of the two time series after that delay is applied.

Python class name: EstimateTsDelay

**Input:** Two time series of ticks.

**Output:** A time series of ticks, one for each bucket. Note that the output tick for the bucket is created MAX_TS_DELAY_MSEC milliseconds after the bucket end.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- **SMALLEST_TIME_GRANULARITY_MSEC** (milliseconds)

This EP works by first sampling the source tick series with a constant rate. This is the sampling interval (1 / rate). As a consequence, any computed delay will be divisible by this value. It is important to carefully choose this parameter, as this EP has a computational cost of O(N * log(N)) per bucket, where N = (duration_of_bucket_in_msec + MAX_TS_DELAY_MSEC) / SMALLEST_TIME_GRANULARITY_MSEC.
 Default: 1.

- **MAX_TS_DELAY_MSEC** (milliseconds)

The known upper bound on the delay's magnitude. The computed delay will never be greater than this value.
 Default: 1000.

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**INPUT_FIELD1_NAME**](_reference/AggregationParams.md) (string)
- [**INPUT_FIELD2_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)

**Examples:** Calculate the delay between two symbols' price for each 1-hour bucket.

ESTIMATE_TS_DELAY(BUCKET_INTERVAL=3600,INPUT_FIELD1_NAME=PRICE,INPUT_FIELD2_NAME=PRICE,MAX_TS_DELAY_MSEC=100000)

See the ESTIMATE_TS_DELAY example in ESTIMATE_TS_DELAY.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, delay, time shift, correlation, cross-correlation
