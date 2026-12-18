---
name: CREATE_MATRIX_FROM_TICKS
kind: event_processor
category: Aggregation
source: ep_guide/EP/CREATE_MATRIX_FROM_TICKS.htm
---

# CREATE_MATRIX_FROM_TICKS

**Type:** Aggregation

**Description:** Creates a matrix field from specified input fields for each bucket.

Python class name: CreateMatrixFromTicks

**Input:** Time series of ticks

**Output:** A time series of ticks, one for each bucket, with specified matrix fields and propagated fields

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (BUCKET_START/BUCKET_END)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **OUTPUT_FIELD_NAMES** (a list of output fields)

The list of fields should be specified in the following format:

<INPUT_FIELD_NAME_1>,<MATRIX_FIELD_NAME_1>(<INPUT_FIELD_NAME_1>,<INPUT_FIELD_NAME_3>),<INPUT_FIELD_NAME_2>,<MATRIX_FIELD_NAME_2>(<INPUT_FIELD_NAME_3>)

Output field names should be one of the following:

 1. One of the input field names, in which case the input field will be propagated (like <INPUT_FIELD_NAME_1>,<INPUT_FIELD_NAME_2>,... above).
 2. A new name (that will define a matrix field, like <MATRIX_FIELD_NAME_1>,<MATRIX_FIELD_NAME_2> above) along input field name/names(like <INPUT_FIELD_NAME_1>,<INPUT_FIELD_NAME_2>,... above) specified in brackets. In this case, a matrix will be constructed from the specified field/fields.

- **TICK_IN_A_ROW** (Boolean)

In case if specified value is true, input tick's fields going to be written in same row, otherwise in same column.

Default: true

**Note:** All specified matrix output fields must be of the same type.

**Example:**

See MATRICES_EXAMPLES.otq.
