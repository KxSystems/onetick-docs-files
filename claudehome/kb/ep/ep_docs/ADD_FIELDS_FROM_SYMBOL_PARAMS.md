---
name: ADD_FIELDS_FROM_SYMBOL_PARAMS
kind: event_processor
category: Transformer
source: ep_guide/EP/ADD_FIELDS_FROM_SYMBOL_PARAMS.htm
---

# ADD_FIELDS_FROM_SYMBOL_PARAMS

**Type:** Transformer

**Description:** Modifies the input time series by adding all symbol parameters (preserving original value types) as new fields to each tick.

Python class name: AddFieldsFromSymbolParams

**Input:** A time series of ticks

**Output:** A modified time series of ticks with one output tick for each input tick

**Parameters**:

- **PREFIX** (string)

If the prefix is specified, it will be appended to each added tick field name with the following form:

```
PREFIX.SYMBOL_PARAM_NAME_1, PREFIX.SYMBOL_PARAM_NAME_2, … , PREFIX.SYMBOL_PARAM_NAME_N
```

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
