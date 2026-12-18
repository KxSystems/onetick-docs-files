---
name: ADD_FIELD
kind: event_processor
category: Transformer
source: ep_guide/EP/ADD_FIELD.htm
---

# ADD_FIELD

**Type:** Transformer

**Description:** Modifies the input tick series by adding a new field to each tick. It uses [logical expressions](_reference/LogicalExpressions.md) to set the value of the field(s).

Python class name: AddField

**Input:** A time series of ticks

**Output:** A modified time series of ticks with one output tick for each input tick

**Parameters:**

- **FIELD** (field_name [*type specification*] )

Specifies the name of the field to be created. The name of the new field must be different from the existing field names of the input tick series, and cannot be an empty string. Supported data types are listed [here](_reference/FieldTypeDeclarations.md). If the type specification is omitted, then the type will be detected automatically. When the type of the added field is automatically detected to be string, the size of this field is assumed to be 64 bytes, unless the expression is wrapped into [DECLARE_STRING_SIZE](_reference/BuiltIn.md) built-in function, which allows to override the size of the automatically detected string type of the result.

- **VALUE** (expression)

Result of a [logical expression](_reference/LogicalExpressions.md). 

**Examples:**

ADD_FIELD (DOLLAR_SIZE, SIZE*PRICE)

Adds a field called DOLLAR_SIZE, calculated from SIZE and PRICE.

ADD_FIELD (LARGE_TRADE, DOLLAR_SIZE > 100000)

Adds a field called LARGE_TRADE -- the value will be 1 (true) if DOLLAR_SIZE is greater than 10,000, else it will be 0 (false).

ADD_FIELD (PRIMARY_EXCHANGE, EXCHANGE = 'N' OR EXCHANGE = 'A' OR EXCHANGE ='Q')

Adds a field called PRIMARY_EXCHANGE; the value will be 1 (true) if EXCHANGE = N, A, or Q; otherwise 0 (false).

ADD_FIELD (STRING1, "MyString")

Adds a field called STRING1, with string value "MyString".

**Examples:**

See ADD_FIELD_EXAMPLES in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
