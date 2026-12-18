---
name: TW_SPREAD
kind: event_processor
category: Aggregation
source: ep_guide/EP/TW_SPREAD.htm
---

# TW_SPREAD

**Type:** Aggregation

**Description:** For each bucket, computes the time-weighted spread between the bid price and the ask price.

Essentially, TW_SPREAD is [TW_AVERAGE](TW_AVERAGE.md) as applied to the (ask - bid) value (which changes every time either bid or ask change), when IN_BASIS_POINTS is false (otherwise it is the TW_AVERAGE applied to the spread computed as a percentage of mid-quote).

However, if the time series contains ticks with non-positive spread and the POSITIVE_SPREAD_ONLY is set to true (which is the default), TW_SPREAD will behave as follows.

When the POSITIVE_SPREAD_ONLY parameter is set to true, not only does it exclude the ticks with zero or negative spread from contributing to the numerator of the TW_SPREAD formula, but also from the denominator.

For example, given the following input time series:

 ****

```
Index Symbol Time ASK_PRICE BID_PRICE SPREAD
1 DEMO_L1::AAPL 2003/12/01 16:04:52.000 22.280000 20.740000 1.540000
2 DEMO_L1::AAPL 2003/12/01 16:04:52.000 21.830000 20.740000 1.090000
3 DEMO_L1::AAPL 2003/12/01 16:04:52.000 21.800000 21.270000 0.530000
4 DEMO_L1::AAPL 2003/12/01 16:04:53.000 21.800000 21.270000 0.530000
5 DEMO_L1::AAPL 2003/12/01 16:04:58.000 21.820000 21.690000 0.130000
```

and executing the query from 16:04:50 till 16:05:09 (excluding the end time, as we always do in OneTick!), the TW_SPREAD with POSITIVE_SPREAD_ONLY=true and IN_BASIS_POINTS=false will be computed according to the following formula:

(1.54*0 + 1.09*0 + 0.53*1 + 0.53*5 + 0.13*11 ) / (query end time 16:05:09 - timestamp of the first tick 16:04:52) = 4.61 / 17 sec = 0.271176

However, if we extend the end time of the query by one more second, and assume that this would make one more tick visible to the query:

```
6 DEMO_L1::AAPL 2003/12/01 16:05:09.000 0.000000 0.000000 0.000000
```

the calculation will change.

The numerator will not include spread*duration for the very last tick because it's a zero spread tick. The duration of tick #5 will remain the same as before (because at time 16:05:09 a new, invalid, tick arrives which doesn't make the previous spread, 0.13, valid any longer than before). The denominator will be the full duration of the query, as before starting from the timestamp of the first arriving tick at 16:04:52 and ending at the new query end time of 16:05:10; however, we will have to exclude from the denominator the length of time that an invalid tick with spread zero was active, namely 1 second. In this example there is just one tick with non-positive spread, but if there are more ticks like that, all their durations need to be subtracted from the denominator. So the final calculation will look like this:

(1.54*0 + 1.09*0 + 0.53*1 + 0.53*5 + 0.13*11 ) / (duration minus the time that the tick with the invalid spread was active) = 4.61 / 17 sec = 0.271176

Python class name: TwSpread

**Input:** A time series of ticks containing numeric fields named BID_PRICE and ASK_PRICE.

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
- **IN_BASIS_POINTS** (Boolean)

Determines if the spread is to be converted to basis points (percentage of mid-quote) or absolute monetary units.
 Default: true

- **POSITIVE_SPREAD_ONLY** (Boolean)

When set to true, only ticks where **ASK** > **BID** will be used in the computation.
 Default: true

**Note:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:** See the TW_SPREAD example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, spread, time-weighted, TW, bid, ask, price
