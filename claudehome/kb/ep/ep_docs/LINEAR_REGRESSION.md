---
name: LINEAR_REGRESSION
kind: event_processor
category: Aggregation
source: ep_guide/EP/LINEAR_REGRESSION.htm
---

# LINEAR_REGRESSION

**Type:** Aggregation

**Description:** For each bucket, computes the linear regression parameters slope and intercept of specified input fields DEPENDENT_VARIABLE_FIELD_NAME and INDEPENDENT_VARIABLE_FIELD_NAME. Adds computed parameters as SLOPE and INTERCEPT fields in output time series. The relationship between the dependent variable (Y) and the independent variable (X) is defined by the formula: Y = SLOPE * X + INTERCEPT, where SLOPE and INTERCEPT are the calculated output parameters.

**Input:** A time series of ticks.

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
-

**DEPENDENT_VARIABLE_FIELD_NAME** (string) Specifies the attribute used as the dependent variable in the calculation of the slope and intercept. The ticks in the input time series must contain this attribute.
-

**INDEPENDENT_VARIABLE_FIELD_NAME** (string) Specifies the attribute used as the independent variable in the calculation of the slope and intercept. The ticks in the input time series must contain this attribute.

**Examples:** Calculate the SLOPE and INTERCEPT for the whole input time series.

LINEAR_REGRESSION(0,SECONDS,,SECONDS,false,BUCKET_END,,NEW,false,AS_SEPERATE_BUCKET,SIZE,PRICE)

See the LINEAR_REGRESSION example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, regression, linear, slope, intercept, regression parameters
