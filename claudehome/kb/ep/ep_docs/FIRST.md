---
name: FIRST
kind: event_processor
category: Aggregation
source: ep_guide/EP/FIRST.htm
---

# FIRST

**Type:** Aggregation

**Description:** For each bucket, outputs a tick that contains the first value of a specified field in that bucket.

Python class name: First

**Input:** A time series of ticks.

**Output:** A time series of ticks, one tick for each bucket.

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

If set to STATE_TS, the value from the input field from the latest tick before the current bucket will be used as the initial value of the current bucket (unless the current bucket has a tick at its start time) in the computation of FIRST.
 If set to EVENT_TS, only ticks from the current bucket will be used in the computation of FIRST.
 Default: EVENT_TS

- **EXPECT_LARGE_INTS** (enumerated type)

 This parameter should be set to true if the input field of this EP may contain integer values that consist of 15 digits or more. Such large integer values cannot be represented by double without precision errors and thus require special handling. If set to *true*, the input field is expected to be a 64-bit integer type (long, nsectime, msectime). The output field will also have a 64-bit integer type. When no tick belongs to a given time bucket, the output value is set to the value of NULL_INT_VAL.

 When this parameter is set to **IF_INPUT_VAL_IS_LONG_INTEGER**, the EP behaves the same way as when this parameter is set to true when the input field is a 64-bit integer type, and the same way as when it is set to false when the input field is not a 64-bit integer type. If the input field type changes during execution (e.g., from DOUBLE to LONG or from LONG to DOUBLE), the output field type is switched accordingly. Switching from LONG to DOUBLE may result in loss of precision.

 **Note:** **EXPECT_LARGE_INTS** can be used simultaneously with EXPECT_DECIMALS **only if** EXPECT_DECIMALS is set to **IF_INPUT_VAL_IS_DECIMAL** and **EXPECT_LARGE_INTS** is set to **IF_INPUT_VAL_IS_LONG_INTEGER**. In this mode, each parameter adapts to the detected input type. If the input becomes a 64-bit integer, **EXPECT_LARGE_INTS** applies its logic. If the input becomes DECIMAL128, EXPECT_DECIMALS applies its logic. If the input becomes DOUBLE, both parameters revert to false behavior.
 Default: false

- **EXPECT_DECIMALS** (enumerated type)

 This parameter should be set to true if the input field of this EP may contain high-precision decimal values. Such values require special handling and are represented using the DECIMAL128 type. If set to true, the output field will have the DECIMAL128 type.

 When this parameter is set to **IF_INPUT_VAL_IS_DECIMAL**, the EP behaves the same way as when it is set to true for input fields of type DECIMAL128, and the same way as when it is set to false for other input types. When set to **IF_INPUT_VAL_IS_DECIMAL** and the input field type changes during execution (e.g., from DOUBLE to DECIMAL128 or from DECIMAL128 to DOUBLE), the output field type is switched accordingly. Switching from DECIMAL128 to DOUBLE may result in loss of precision.

 **Note:** **EXPECT_DECIMALS** can be used simultaneously with EXPECT_LARGE_INTS **only if** EXPECT_DECIMALS is set to **IF_INPUT_VAL_IS_DECIMAL** and EXPECT_LARGE_INTS is set to **IF_INPUT_VAL_IS_LONG_INTEGER**. In this mode, each parameter adapts to the detected input type. If the input becomes DECIMAL128, **EXPECT_DECIMALS** applies its logic. If the input becomes a 64-bit integer, EXPECT_LARGE_INTS applies its logic. If the input becomes DOUBLE, both parameters revert to false behavior.
 Default: false

- **NULL_INT_VAL** (int64)

The value of this parameter is considered to be the equivalent of NaN when EXPECT_LARGE_INTS is set to true or when [EXPECT_LARGE_INTS](HIGH.md) is set to IF_INPUT_VAL_IS_LONG_INTEGER and the input field is a 64-bit integer type.
 Default: 0

- SKIP_TICK_IF (number)

If value of the input field is equal to the value in this parameter, this tick is ignored in the computation of FIRST. This parameter is currently only supported for numeric fields.
 Default: <none>

**Notes:** See [notes on generic aggregations](_reference/Aggregations.md).

Only the field specified is propagated, and only one field can be specified. Also see [FIRST_TICK](FIRST_TICK.md).

**Example:** See the FIRST example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Data, first, data, sample, output, first value, specified field
