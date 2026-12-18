---
name: TABLE
kind: event_processor
category: Transformer
source: ep_guide/EP/TABLE.htm
---

# TABLE

**Type:** Transformer

**Description:** Propagates specified tick fields without changing their values. If the specified fields are not present in the tick descriptor (due to a schema change or a JOIN), the values for those fields are set to NaN for doubles/decimals, empty string for strings, or to the default value (if specified). 

Python class name: Table

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **FIELDS** (field_name [*type specification*] [(*default value*)] [,field_name [*type specification*] [(*default value*)]] )

A comma-separated list of fields to be extracted from input ticks and propagated forward.
 When a tick in the input stream does not contain one or more fields specified in the list then the field will be created in the output stream. A field is assumed to be *double*, unless its declaration includes the type specification after the field name.
 If no default value is specified for a missing field in the list, then *double/decimal* fields will be initialized to NaN, *integer* fields (of all sizes) and *timestamp* fields will be initialized to 0, and *string* fields will be initialized to an empty string.
 Supported field types are listed [here](_reference/FieldTypeDeclarations.md). The order of fields in the output schema will match the order of fields in this EP parameter if the type specification is provided for each fiield. For a field without type specification, if that field is present at the input of the TABLE EP, the type of that field at the output of the TABLE EP  will be the same as it is at the input.

- **USE_REGEX** (Boolean)

If true, then field_names in the FIELDS parameter are treated as regular expressions. Notice that regular expressions for field names are treated as if both their prefix and their suffix are .*; that is, the prefix and the suffix match any substring. As a result, the field name XX will match all of aXX, aXXB, and XXb, when USE_REGEX=true. You can have a field name begin from ^ to indicate that the .* prefix does not apply, and you can have a field name end at $ to indicate that the .* suffix does not apply.
 Default: false

- **KEEP_INPUT_FIELDS** (Boolean)

If set to true, all fields present in an input tick will be present in the output tick.
 Default: false

- **KEEP_INITIAL_SCHEMA** (Boolean)

If set to true, the output schema will be computed once, upon receipt of the first input tick descriptor, and will stay the same, despite any subsequent changes in the input tick descriptor. 
 Default: false

- **ACCUMULATE_INPUT_FIELDS** (Boolean)

If set to true, any fields that were present on any tick in the input time series will be present in the ticks of the output time series. New fields will be added to the output tick at the point they are first seen in the input time series. If any field already present in the input is not present on a given input tick and is not listed in the FIELDS parameter, then the type of this field will be determined from the type of their latest values. This parameter must not be set to true if KEEP_INITIAL_SCHEMA is set to true.
 Default: false

**Examples:**

```
FIELDS = PRICE, SIZE, COND stringFIELDS = PRICE, SIZE, COUNT int (0), COND string ("1")FIELDS = PRICE, SIZE, int COUNT (0), string[2] COND ("12")
```

See the TABLE_EXAMPLE example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
