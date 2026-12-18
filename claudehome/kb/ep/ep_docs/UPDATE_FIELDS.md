---
name: UPDATE_FIELDS
kind: event_processor
category: Transformer
source: ep_guide/EP/UPDATE_FIELDS.htm
---

# UPDATE_FIELDS

**Type:** Transformer

Description: Modifies a group of fields in each input tick, choosing target fields and respective expressions to evaluate new values for those fields either from SET or ELSE_SET parameters, based on matching criteria specified via the WHERE parameter.

Python class name: UpdateFields

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **SET** (string)

A mandatory parameter of the following form: **FIELD_1=EXPR_1,…,FIELD_N=EXPR_N**, where **FIELD_1,…,FIELD_N** are either input tick fields or [state variables](_reference/StateVariables.md). They also can specify a field from a tick set using the same syntax as in the [UPDATE_FIELD](UPDATE_FIELD.md) EP. **EXPR_1,…,EXPR_N** are [logical expressions](_reference/LogicalExpressions.md).

- **ELSE_SET** (string)

An optional parameter of the same form as **SET**.

- **WHERE** (expression)

A [logical expression](_reference/LogicalExpressions.md) which specifies matching criteria for input ticks: matching ticks are updated according to the **SET** parameter's value, and those that do not match are updated according to the value of the **ELSE_SET** parameter, whenever it is not empty.

- **USE_REGEX** (Boolean)

If true, then **FIELD**=**EXPR** pairs in the **SET** and **ELSE_SET** parameters are treated as regular expressions. This allows bulk updating of fields. Matched parts of **FIELD** can be used in **EXPR**. Notice that regular expressions for field names are treated as if both their prefix and their suffix are .*, i.e. the prefix and suffix match any substring. As a result, field name XX will match all of aXX, aXXB, and XXb, when USE_REGEX=true. You can have a field name begin from ^ to indicate that .* prefix does not apply, and you can have a field name end at $ to indicate that .* suffix does not apply.
 Default: false

- **FIELDS_FILTER** (string)

An expression whose value is a string containing a comma-separated list of tick descriptor field names. If this parameter is specified, it will further limit the list of fields to be updated. Specifically, the list of fields to be updated specified in **SET**, whether explicitly listed or specified via a regex, will further be intersected with the list of fields returned by this expression. A useful function to use in this expression is [SELECT_MATCHING_FIELDS](_reference/BuiltIn.md), which allows for filtering fields by their names and types.

**Examples:**

UPDATE_FIELDS (SET="SIZE=SIZE+1,STATE::D=STATE::I+1",ELSE_SET="SIZE=SIZE-1",WHERE= 'SIZE=1')

Updating fields with name NOTIONAL_(.*) with the product of corresponding PRICEs and SIZEs.

UPDATE_FIELDS (SET="NOTIONAL_(.*)=PRICE_\1*SIZE_\1",USE_REGEX="TRUE")

Doing the same as above but this time filtering fields also by their types.

UPDATE_FIELDS (SET="NOTIONAL_(.*)=PRICE_\1*SIZE_\1",USE_REGEX="TRUE", FIELDS_FILTER="SELECT_MATCHING_FIELDS(\".*\",\"double,int\")")

Updating a field from a **TICK_SET**

UPDATE_FIELDS (SET="STATE::S1.SEQ_NUM(PRICE,SIZE)=SEQ_NUM-1")

See the UPDATE_FIELDS_EXAMPLE in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
