---
name: DISTINCT
kind: event_processor
category: Aggregation
source: ep_guide/EP/DISTINCT.htm
---

# DISTINCT

**Type:** Aggregation

 **Description:** Outputs all distinct values for a specified set of key fields.

 Python class name: Distinct

**Input:** A time series of ticks.

 **Output:** A time series of ticks, one tick for each distinct value found.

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
-

**KEYS** (string) Specifies a list of tick attributes for which unique values are found. The ticks in the input time series must contain those attributes.
- **KEY_ATTRS_ONLY** (Boolean)

 If set to true, output ticks will contain only key fields. Otherwise, output ticks will contain all fields of an input tick in which a given distinct combination of key values was first encountered.
 Default: true

- **SELECTION** (enumerated type)

 The two allowed values, FIRST and LAST, of this parameter determine whether distinct values will be selected from the beginning or from the end of the bucket.
 Default: FIRST

- **SHOW_ONLY_CHANGES** (Boolean)

 If set to true, only the first occurrence of specific values of keys will be reported when IS_RUNNING_AGGR=true. SELECTION must be set to FIRST when this flag is set to true.
 Default: false

- **ADD_TICK_TIME** (Boolean)

 If set to true, add TICK_TIME field to the output.
 Default: false

- **PRODUCE_ONE_TICK_FOR_ALL_KEY_VALUES** (Boolean)

 When set to true, it produces a single tick containing all unique values for the specified key field. These values will be pipe-separated (|). The output type for this field is varstring. This parameter requires that the KEYS parameter specifies exactly one field. Additionally, it only works when KEY_ATTRS_ONLY is also set.
 Default: false

 **Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:**

 Find all exchanges that reported trades for a given symbol within every 5 minute bucket:

DISTINCT (BUCKET_INTERVAL="300",KEYS="EXCHANGE");TRD

 See the DISTINCT example in AGGREGATION_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

 [Catalog of built-in event processors](_reference/EventProcessors.md)

 Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

 Tags: Tick.Data, output, unique, values, find, search, filter, key string
