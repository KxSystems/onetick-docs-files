---
name: TRANSPOSE
kind: event_processor
category: Transformer
source: ep_guide/EP/TRANSPOSE.htm
---

# TRANSPOSE

**Type:** Transformer

**Description:** Transposes the input time series in rows-to-columns and columns-to-rows directions by outputting certain input ticks joined with several preceding ones or disjoining ticks to several small ones. Different options suggest different ways to join (disjoin) input ticks to form output ticks as well as to form output field names.

Python class name: Transpose

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **DIRECTION** (enumerated)

This parameter specifies the transposing direction. Possible options are:

 - **ROWS_TO_COLUMNS** Joins certain input ticks with several preceding ones. After joining, suffixes are added to field names of the input to make output ones. Order and other rules of joining are defined by the **KEY_TYPE** parameter. Output ticks have the timestamp of the latest input tick forming them.
 - **COLUMNS_TO_ROWS** Disjoins each input tick to several small ones. Output ticks have the timestamp as the input tick from which they have been disconnected. Also, if the input has fields TIMESTAMP_<suffix>, then these values would be used as timestamps of output ticks. Rules of disjoining are defined by the **KEY_TYPE** parameter. The only common restriction to the input schema for all key types is that input ticks should have only NAME_<suffix> fields for each NAME and for each <suffix>. Also, all fields with the same NAME should have the same type and size (for string fields). Other restrictions to the input schema are specific for each key type.
 Examples of a forbidden input schema:

[SIZE,PRICE] (no suffix); [SIZE_1,PRICE_2] (no SIZE_2 and PRICE_1); [STR_A (string[10]), STR_B (string[20])] (STR fields have different sizes)

Examples of an allowed input schema (some of this may be forbidden -- see the **KEY_TYPE** description below):

[SIZE_1,PRICE_1]; [SIZE_2,TIMESTAMP_2,TIMESTAMP_1,SIZE_1]; [NAME1_A_B, NAME1_B, NAME2_A_B, NAME2_B] (in this case suffixes are A_B and B)

The event processor (EP) doesn't propagate default ticks.

- **KEY_TYPE** (enumerated)

This parameter specifies how to form output ticks. Possible options are:

 - **LAST_N** With a *rows-to-columns direction* for a specified positive integer **N (1≤N≤10000),** this option joins every input tick, starting from the **N**th, with preceding **N-1** ticks. In a sequence of joined input ticks, field names of **K**th**(1≤K≤N),** in *reverse* arrival order, the input tick will be suffixed with **"_K"** to form output field names. The later an input tick arrives, the earlier its fields appear in the output tick. For example, if **N** is **3** and input ticks have attributes PRICE, SIZE, then output ticks will have attributes PRICE_1, SIZE_1, PRICE_2, SIZE_2, and PRICE_3, SIZE_3, where PRICE_1 will be the PRICE of the third and PRICE_3 will be the PRICE of the first, in arrival order, with the input tick forming an output one.
 With a *columns-to-rows direction*, input ticks should have fields with suffixes from 1 to **N(1≤N≤10000).** The event processor makes N ticks from the first arrival tick (one for each field set with the same suffix), then starting from the second tick it makes one tick from each arrival using only fields with suffix 1. In other words, if the input is transposed in the rows-to-columns direction last-N key time series, the output of the event processor would be the initial time series.
 - **NUMERIC_INDEX** For a *rows-to-columns direction*, a specified numeric field, called *index*, is assumed to sequentially grow from **1** to at most **MAX_N** for a specified integer **MAX_N (1≤MAX_N≤10000)**, resetting to **1** afterwards and periodically repeating the process through the input time series (an example of such a time series would be the output of the **[OB_SNAPSHOT](OB_SNAPSHOT.md)** EP, order book level being the index). An output tick is produced once for each period of the index field (each order book snapshot, in the example above), at the time index is reset to **1**. Field names of an input tick with index **N (1≤N≤MAX_N)** are suffixed with **"_N"** to form output field names. Fields of an input tick with a lower index appear earlier in the respective output tick. Whenever index does not reach **MAX_N** for a given period, output fields for missing indexes (missing levels in order book snapshot) are filled with default values. The index field is discarded from the output.
 For a *columns-to-rows direction* for specified positive integer **MAX_N (1≤MAX_N≤10000)** (can be also empty), input ticks should have fields NAME***1***_INDEX***1***, NAME***2***_INDEX***1***,…, NAME***M***_INDEX***1***, NAME***1***_INDEX***2***, NAME***2***_INDEX***2***,…, NAME***M***_INDEX***2***,…, NAME***1***_INDEX***N***, NAME***2***_INDEX***N***,…, NAME***M***_INDEX***N*** in this exact order, where **N** (number of different suffixes) is not greater than **MAX_N**. In other words, in this case we should assume that the tick schema is not a set of fields, but a sequence of fields. Use the **[PASSTHROUGH](PASSTHROUGH.md)** EP to make the order of fields admissible for input. The EP makes **N** ticks from each arrival tick (one for each field set with the same index). **INDEX_FIELD_NAME** should be specified and a numeric field with such a name will be added to the output and will carry the number of the index (i.e., **M** for INDEX***M***). If **SUFFIX_FIELD_NAME** is specified, the string field with such a name will be added to the output and will carry the index.
 - **FIELD_VALUE**

With a *rows-to-columns direction*, the ticks in the input time series are filtered to leave only those having one of the specified *index* values **V1, V2, …, VN** in a specified input field. When *index* values are not specified, no tick will be filtered (i.e., the EP's output will be the same as if all possible values of *index* were specified).

The resulting time series is grouped by the *input timestamp* and joined within it. First, a particular timestamp produces **M** output ticks, where **M** is the maximum number of input ticks of that timestamp having index **VK** for each **K** **(1≤K≤N)**. The **J**th **(1≤J≤M)** output tick is composed of input ticks with **J**th appearances of specified values. If a particular value **VK** appears less than **M** times during a particular timestamp, output fields for missing appearances are filled with the default values. Field names of an input tick having a value **VK** are suffixed by **"_VK"** to form output field names. The order of input ticks in an output tick conforms to the order index values are specified (see below). The index field is discarded from the output. For example, if the input attributes are PRICE, SIZE, EXCHANGE, the index field is EXCHANGE and index values are T, N, then output ticks will have attributes PRICE_T**,** SIZE_T**,** PRICE_N, SIZE_N.

With the *columns-to-rows direction*, the EP works the same way as for the numeric index. But the restriction of field order is released. Also **V1, V2, …, VN** parameters can be specified, which will be used to detect a suffix of a field (i.e., if the field name contains more than one underscore). For example, for NAME_A_B, if B is one of the specified values, it will be interpreted as a suffix of the field name; otherwise, A_B will be interpreted.

Default: LAST_N

- **KEY_CONSTRAINT_VALUES** (integer)

**N** for **LAST_N** (can be empty if the direction is columns-to-rows), **MAX_N** for **NUMERIC_INDEX** (can be empty if the direction is columns-to-rows), and **V1, V2, …, VN** or empty for **FIELD_VALUE**.
 Default: empty

- **INDEX_FIELD_NAME** (string)

The index field name, used for **NUMERIC_INDEX** and **FIELD_VALUE.**
 Default: empty

- **SUFFIX_FIELD_NAME** (string)

Used only for **NUMERIC_INDEX**, this parameter specifies the name of an input field, the values of which are used as suffixes to be appended to input field names to form output ones. It can be useful in cases when more meaningful suffixes than bare **"_K"** (see above) are desired. The suffix field is discarded from the output.
 Default: empty

- **KEEP_INPUT_TIMESTAMPS** (Boolean)

When a *rows-to-columns direction* specifies whether input tick timestamps are to be added as columns to output ticks. Used for **LAST_N** and **NUMERIC_INDEX,** since the **FIELD_VALUE** output tick has the timestamp of all input ticks forming it.

The *columns-to-rows direction* is ignored, and the EP, if it can detect **TIMESTAMP_<suffix>** fields, propagates their values as timestamps of new ticks. Otherwise, it propagates a timestamp of the input tick as timestamp of each component tick.
 Default: true

- **OUTPUT_TICKS_WITH_ONLY_DFLT_VALS** (enumerated)

This parameter indicates default tick propagation in case of **DIRECTION=COLUMNS_TO_ROWS** and **KEY_TYPE=FIELD_VALUE**. Possible options are:

 - **empty**
 If input tick doesn't contain **DFLT_VALS_GENERATED_FLAGS** field then default ticks are never propagated.
 If input tick contains **DFLT_VALS_GENERATED_FLAGS** field then only those default ticks are propagated which corresponding part in input tick was not autogenerated with default values.
 - **YES**
 Default are always propagated.
 - **NO**
 Default ticks are never propagated.

Default: empty

- **ADD_DFLT_VALS_GENERATED_FLAGS** (Boolean)

If true then in case of **DIRECTION=ROWS_TO_COLUMNS** and **KEY_TYPE=FIELD_VALUE** extra column will be added to output ticks, indicating autogenerated default ticks.
 Default: empty

- **COLUMNS_TO_PRESERVE** (list of field names)

Only allowed for **DIRECTION=ROWS_TO_COLUMNS** and **KEY_TYPE=FIELD_VALUE**. A comma-separated list of one or more additional input field names to carry through to the output, each appearing once, unsuffixed — the same way the timestamp itself is implicitly carried by every output tick without being a separate output field. Specifying these fields also extends the grouping key that determines which input ticks get joined together: normally (see **KEY_TYPE**, FIELD_VALUE above), all ticks sharing the same timestamp are joined together into one group; when **COLUMNS_TO_PRESERVE** is specified, ticks are further split into independent groups by the combination of values found in these fields. Two ticks join the same group only if they share both the same timestamp *and* the same value for every field listed in **COLUMNS_TO_PRESERVE**. Ticks belonging to different value combinations are kept in separate, independent groups even when they arrive interleaved with each other within the same timestamp — there is no requirement that ticks be sorted or arrive contiguously by these field values, unlike the timestamp itself, which must still be non-decreasing. Each field's carried-through value on the output tick is the shared value of the group it belongs to.
 Default: empty (grouping is by timestamp only, and no extra fields are preserved)

**Examples:** See OB_snapshot_transposing_examples.otq and the TRANSPOSE example in transposing_examples.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
