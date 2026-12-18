---
name: UPDATE_FIELD
kind: event_processor
category: Transformer
source: ep_guide/EP/UPDATE_FIELD.htm
---

# UPDATE_FIELD

**Type:** Transformer

**Description:** Modifies a field of each input tick that matches the selection criteria, setting its value to the result of an expression.

Python class name: UpdateField

**Input:** A time series of ticks.

**Output:** A time series of ticks.

A common source of unexpected behavior for UPDATE_FIELD, especially if compared to [UPDATE_FIELDS](UPDATE_FIELDS.md), is the (by default) false value of PRESERVE_FIELD_TYPE parameter. This is done for backward compatibility, since UPDATE_FIELD used to deduce updated field type itself, rather than merely preserve it. As a result, the deduced type may be different from the original one.
 The need to deduce updated field type particularly means, that UPDATE_FIELD may analyze input tick descriptors upon their arrival, while UPDATE_FIELDS always defers analysis of input tick descriptors until the update condition is met. When update condition uses the [UNDEFINED](_reference/BuiltIn.md) built-in function to filter unnecessary tick descriptors out, an error about missing attribute may be thrown. To work this issue around, PRESERVE_FIELD_TYPE must be set to true.

Currently, UPDATE_FIELD does not change the place of the updated field in tick descriptors. To revert back to the old behavior, when the updated field was being placed at the end of the output tick descriptor, set the main configuration variable COMPATIBILITY.UPDATE_FIELD.AS_OF_1_15 to a true value.

**Parameters:**

- **FIELD** (string)

Specifies the name of the field to be modified. A special field, TIMESTAMP, can be used to update the tick's timestamp.

The UPDATE_FIELD event processor can also be used to initialize or modify the value of a state variable. State variables are those starting with prefix "STATE::" and can have two types: namely, double precision number and string. State variables have a branch scope in queries. The built-in function UNDEFINED (see [Catalog of Built-in functions](_reference/BuiltIn.md)) can be used to test whether a state variable with a given name is defined and initialized or not (e.g., UNDEFINED("STATE::BEST_PRICE")).

To update the value of a field from a tick set, one of the following syntaxes can be used:

STATE::SET_NAME.FIELD_NAME
 STATE::SET_NAME.FIELD_NAME(KEY_1_VALUE,KEY_2_VALUE,...,KEY_N_VALUE)

Where FIELD_NAME specifies a field to be updated. KEY_1_VALUE,KEY_2_VALUE,...,KEY_N_VALUE are expressions evaluating to key values. If key values are not specified (as in the first case), they are taken from current tick fields with corresponding names. The sequence of key values should be the same as in the **TICK_SET**'s declaration (see [DECLARE_STATE_VARIABLES](DECLARE_STATE_VARIABLES.md)). The following syntax allows specifying values for key fields in arbitrary order.

STATE::SET_NAME.FIELD_NAME(KEY_FIELD_1_NAME=KEY_1_VALUE,KEY_FIELD_2_NAME=KEY_2_VALUE,...,KEY_FIELD_N_NAME=KEY_N_VALUE)

- **VALUE** (expression)

A [logical expression](_reference/LogicalExpressions.md). 

- **WHERE** (expression)

Specifies a l[ogical expression](_reference/LogicalExpressions.md) criteria for a selection of ticks to modify. 

- **PREV_VALUE_ON_MISMATCH** (Boolean)

If set to true and the WHERE expression is not matched, the previous value of FIELD is propagated. If the WHERE expression is not matched for the first tick in the input time series, and **PREV_VALUE_ON_MISMATCH** is set to true, NaN is propagated if FIELD is numeric, an empty string is propagated if FIELD is a string, and the current timestamp is propagated if the tick timestamp is updated.

- **PRESERVE_FIELD_TYPE** (Boolean)

If set to true, types of fields will be preserved and no type conversion will be done.

See the important notes at the beginning of this document to determine the value of this option (you will probably need to set it to 'true').
 Default: false

- **ALLOW_UNORDERED_OUTPUT_TIMES** (Boolean)

If set to true, tick timestamp can be updated by out of order values.
 Default: false

**Examples:**

```
UPDATE_FIELD (FIELD=SIZE,VALUE='SIZE*10',WHERE='SIZE =1')UPDATE_FIELD (FIELD=TIMESTAMP,VALUE='TIMESTAMP + 5000',WHERE='1',)
```

An alternative (to SUM event processor) way to compute total volume in a state variable:

```
UPDATE_FIELD (FIELD=STATE::VOL,VALUE='0',WHERE='UNDEFINED("STATE::VOL")',)'UPDATE_FIELD (FIELD= STATE::VOL,VALUE=' STATE::VOL+SIZE',,)
```

Updating a field from a **TICK_SET**

UPDATE_FIELD (FIELD=STATE::S1.SEQ_NUM(PRICE,SIZE),VALUE='SEQ_NUM-1',WHERE='SIZE!=125')

See the UPDATE_FIELD_TABLE_EXAMPLE example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
