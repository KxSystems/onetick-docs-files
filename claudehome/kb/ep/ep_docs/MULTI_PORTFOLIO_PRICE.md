---
name: MULTI_PORTFOLIO_PRICE
kind: event_processor
category: Aggregation
source: ep_guide/EP/MULTI_PORTFOLIO_PRICE.htm
---

# MULTI_PORTFOLIO_PRICE

**Type:** Aggregation

**Description:** For each bucket, computes weighted portfolio price for multiple portfolios.

Python class name: MultiPortfolioPrice

**Input:** Multiple time series of ticks, each having the attribute **PRICE.** Each time series has an associated set of portfolios and weight in each associated portfolio. Portfolios for each input time series are provided using a server-side query that is specified in the PORTFOLIOS_QUERY parameter.

**Output:** A time series of ticks, one tick per portfolio for each bucket interval.

**Parameters:** See the [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **INPUT_FIELD_NAME**

A comma-separated list of the names of the input fields for which portfolio value is computed.
 Default: PRICE. If there is only one available field in the input, the default is the name of the available field.

- **WEIGHT_FIELD_NAME**

The name of the field in the input ticks that contains current value of weight for a member of the portfolio that contributed the tick.

- **WEIGHT_MULTIPLIER_FIELD_NAME** (string)
- **SIDE** (enumerated type)

When set to LONG, the price of the portfolio is computed only for the input time series with weight > 0. When set to SHORT, the price of the portfolio is computed only for the input time series with weight < 0.
 When set to BOTH, the price of the portfolio is computed for all input time series.
 Default: BOTH

- **WEIGHT_TYPE** (enumerated type)

When set to ABSOLUTE, portfolio price is computed as the sum of input_field_value*weight across all members of the portfolio.
 When set to RELATIVE, portfolio price is computed as the sum of input_field_value*weight/sum_of_all_weights across all members of the portfolio.
 Default: ABSOLUTE

- **PORTFOLIOS_QUERY**

A mandatory parameter that the specifies server-side .otq file that is expected to return mandatory columns PORTFOLIO_NAME and SYMBOL_NAME, as well as an optional columns WEIGHT, FX_SYMBOL_NAMEand FX_MULTIPLY

- **PORTFOLIOS_QUERY_PARAMS**

An optional parameter that specifies parameters of the query specified in PORTFOLIOS_QUERY.

- **PORTFOLIO_VALUE_FIELD_NAME**

A comma-separated list of the names of the output fields which contain computed values of the portfolio. The number of the field names must match the number of the field names listed in the INPUT_FIELD_NAME parameter.
 Default: VALUE

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

If WEIGHT_FIELD_NAME is not set, weights for the computation of portfolio price are provided by the WEIGHT column produced by PORTFOLIOS_QUERY.

If WEIGHT_FIELD_NAME is not set and PORTFOLIOS_QUERY does not return the WEIGHT column, the weights take the default value 1 for the purposes of portfolio price calculation.

This event processor should have both portfolio constituent time series and FX symbol time series, if FX_SYMBOL_NAME field has non-empty values, as its inputs.

If [PORTFOLIOS_QUERY](MULTI_PORTFOLIO_PRICE.md) produces field FX_MULTIPLY, its value 1 (default) means that the value of an input field for a portfolio constituent is multiplied by the current PRICE of the FX symbol (specified via field FX_SYMBOL_NAME) when added to the portfolio price. Its value 0 means that the value of an input field for a portfolio constituent is divided by the current PRICE of the FX symbol.

**Examples:** See MULTIPLE_PORTFOLIO_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: price, portfolio, group, weighted portfolio, weighted price, multiple, weighted
