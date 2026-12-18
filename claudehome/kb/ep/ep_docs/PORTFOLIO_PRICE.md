---
name: PORTFOLIO_PRICE
kind: event_processor
category: Aggregation
source: ep_guide/EP/PORTFOLIO_PRICE.htm
---

# PORTFOLIO_PRICE

**Type:** Aggregation

**Description:** For each bucket, computes weighted portfolio price.

Python class name: PortfolioPrice

**Input:** Multiple time series of ticks, each time series having an attribute specified in INPUT_FIELD_NAME parameter. Each tick has an associated weight property, value of which is either carried in the field specified in WEIGHT_FIELD_NAME parameter or in symbol parameter WEIGHT.

**Output:** A time series of ticks, one tick for each bucket interval.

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
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- **WEIGHT_FIELD_NAME**

The name of the field that contains the current value of weight for a member of the portfolio that contributed the tick. If WEIGHT_FIELD_NAME is not specified, the symbol should have the WEIGHT parameter and the value of this parameter is used as the weight. If WEIGHT_FIELD_NAME is specified, all ticks should have the field pointed by this parameter and the value of this field is used as the weight.

- **SIDE** (enumerated type)

When set to LONG, the price of the portfolio is computed only for the input time series with weight > 0. When set to SHORT, the price of the portfolio is computed only for the input time series with weight < 0. When set to BOTH, the price of the portfolio is computed for all input time series.
 Default: BOTH

- **WEIGHT_TYPE** (enumerated type)

When set to ABSOLUTE, the portfolio price is computed as the sum of input_field_value*weight across all members of the portfolio. When set to RELATIVE, the portfolio price is computed as the sum of input_field_value*weight/sum_of_all_weights across all members of the portfolio.
 Default: ABSOLUTE

**Notes:**

If WEIGHT_FIELD_NAME is not set, weights for the computation of portfolio price are provided by the previous stage of a multistage query. The previous stage is expected to produce ticks that would include columns SYMBOL_NAME and WEIGHT.

If WEIGHT_FIELD_NAME is not set and PORTFOLIO_PRICE is used in a single-stage query, the weights take the default value 1 for the purposes of calculating PORTFOLIO_PRICE.

See also the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:** Compute the portfolio price with 1-minute buckets for the portfolio files specified as input symbols and symbol date for all the symbols in the portfolio files set to 20050103:

```
CSV_FILE_LISTING()QUERY_SYMBOLS(20050103)PORTFOLIO_PRICE(60, SECONDS, , false, AS_SEPARATE_BUCKET, , BOTH)
```

See the examples in PORTFOLIO_EXAMPLES.otq.

See also [CSV_FILE_LISTING](CSV_FILE_LISTING.md) and [QUERY_SYMBOLS](QUERY_SYMBOLS.md).

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: price, portfolio, weighted portfolio, weighted price, weighted
