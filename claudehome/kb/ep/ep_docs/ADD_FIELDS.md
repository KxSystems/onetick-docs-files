---
name: ADD_FIELDS
kind: event_processor
category: Transformer
source: ep_guide/EP/ADD_FIELDS.htm
---

# ADD_FIELDS

**Type:** Transformer

**Description:** Modifies the input time series adding a group of new fields to each tick by specifying field names, field types, and expressions used to compute their values.

Python class name: AddFields

**Input:** A time series of ticks

**Output:** A modified time series of ticks with one output tick for each input tick

**Parameters**:

- **FIELDS** (string)

A mandatory parameter with the following form:

```
FIELD_1 [TYPE_1]=EXPR_1, FIELD_2 [TYPE_2]=EXPR_2, … ,FIELD_N [TYPE_N]=EXPR_N
```

The name of the new field must be different from the existing field names of the input tick series and it cannot be an empty string. Supported types are listed [here](_reference/FieldTypeDeclarations.md). If the type specification is omitted, then the type will be detected automatically (long, ulong, double, decimal, string, varstring or matrix). When the type of the added field is automatically detected to be string, the size of this field is assumed to be 64 bytes, unless the expression is wrapped into [DECLARE_STRING_SIZE](_reference/BuiltIn.md) built-in function, which allows to override the size of the automatically detected string type of the result. When the type of the added field is nsectime, the expression assigned to this field should be wrapped into [NSECTIME](_reference/BuiltIn.md) funciton. 

 The value of each fiield is the result of its [logical expression](_reference/LogicalExpressions.md).

- **USE_REGEX** (Boolean)

If true, then expressions in **FIELD** parameter treated as regular expressions. This allows creation of multiple fields. Every field at the input of this EP is matched against the part of the regex expression specified to the left of the equal sign, and for each matching input field name, a corresponding output field name is determined based on the part of regex expression after equal sign. Notice that regular expressions for field names are treated as if both their prefix and their suffix are .*, i.e. the prefix and suffix match any substring. As a result, field name XX will match all of aXX, aXXB, and XXb, when USE_REGEX=true. You can have a field name begin from ^ to indicate that .* prefix does not apply, and you can have a field name end at $ to indicate that .* suffix does not apply.
 Default: false

- **EXISTING_FIELDS_HANDLING** (THROW/OVERRIDE)

If set to THROW. an exception is thrown if the names of some or all of the added fields are present in the input ticks. If set to KEEP_EXISTING existing values are kept and if set to OVERRIDE existing values are overridden by the values provided in **FIELD** parameter.
 Default: THROW

**Examples:** Adds fields called STRING, STRING10, BYTE, SHORT, INT, LONG, DOUBLE, and MSECTIME, calculated from SIZE and PRICE.

ADD_FIELDS(FIELDS="string STRING=\"HELLO WORLD\",STRING10 string[10]=\"0123456789\",byte BYTE=10,short SHORT=20,INT int=30,long LONG=40,double DOUBLE=40.5*PRICE[-1], msectime MSECTIME=1070289034001")

ADD_FIELDS (FIELDS="NOTIONAL_(.*)=\1*250",USE_REGEX="TRUE")

See ADD_FIELDS_EXAMPLE in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
