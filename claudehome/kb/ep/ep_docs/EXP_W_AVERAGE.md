---
name: EXP_W_AVERAGE
kind: event_processor
category: Aggregation
source: ep_guide/EP/EXP_W_AVERAGE.htm
---

# EXP_W_AVERAGE

**Type:** Aggregation

**Description:** For each bucket, computes the **exponentially weighted average** value of the specified numeric attribute. Weights of data points in a bucket decrease exponentially in the direction from the most recent tick to the most aged one, being equal to exp(-Lambda * N) for a fixed weight decay value **Lambda**, where **N** ranges over **0, 1, 2, …** as ticks in reverse order of their arrival are treated. Once the weights are known, the average is found using the formula sum(weight*value)/sum(weight), where the sum is computed across all data points.

Python class name: ExpWAverage

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each bucket, with the field containing averages.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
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
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- **TIME_SERIES_TYPE** (enumerated type)
 If set to STATE_TS, the value from the input field from the latest tick before the current bucket will be used as the initial value of the current bucket (unless the current bucket has a tick at its start time) in the computation of the average value. If set to EVENT_TS, only ticks from the current bucket will be used in the computation of the average value.
 Default: STATE_TS
- **DECAY** (double)
 This is a mandatory parameter, specifying weight decay. If **DECAY_VALUE_TYPE** is set to **LAMBDA**, **DECAY** provides the value of the **Lambda** variable in the aforementioned formula. If **DECAY_VALUE_TYPE** is set to **HALF_LIFE_INDEX**, **DECAY** specifies the necessary number of consecutive ticks, the first one of which would have twice less the weight of the last one. The **Lambda** value is then calculated using this number. If **DECAY_VALUE_TYPE** is set to **NUM_LOOKBACK_PERIODS**, **DECAY** specifies the EMA period **N**, matching the conventional smoothing-factor formula alpha = 2/(N+1) used by common EMA implementations (e.g. pandas ewm(span=N, adjust=False), QuestDB avg(value,'period',N)).
- **DECAY_VALUE_TYPE** (enumerated type)
 The decay value can be specified either directly or indirectly, controlled respectively by the **LAMBDA**, **HALF_LIFE_INDEX**, and **NUM_LOOKBACK_PERIODS** values of this parameter.
 **LAMBDA** and **HALF_LIFE_INDEX** are two equivalent ways of specifying the same normalized weighted-average computation (sum(weight*value)/sum(weight), as described above).
 **NUM_LOOKBACK_PERIODS** selects a different, unnormalized accumulation instead: a plain recursive exponential moving average, value = alpha*price + (1-alpha)*value, matching the adjust=False behavior of pandas' ewm and of QuestDB's EMA window function. This is not just a different unit for **Lambda** - unlike **LAMBDA**/**HALF_LIFE_INDEX**, which always agree bit-for-bit with each other, **NUM_LOOKBACK_PERIODS** can produce different values during the "warm-up" period right after a bucket reset, converging to the same values only asymptotically.
 Default: LAMBDA

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:** See EXP_W_AVERAGE in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, weighted average, exponentially weighted, weighted, exponential
