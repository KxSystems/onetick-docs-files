---
name: UPDATE_FROM_TICK_SET
kind: event_processor
category: Transformer
source: ep_guide/EP/UPDATE_FROM_TICK_SET.htm
---

# UPDATE_FROM_TICK_SET

**Type:** Transformer

**Description:** Updates each input tick, that is matching a selection criteria, with values received from tick set's tick, which matches input tick with it's key fields.

Python class name: UpdateFromTickSet

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **TICK_SET** (string)

A mandatory parameter that specifies a **TICK SET**, whose ticks will be used to modify the values of input ticks. **TICK SET** should be specified by full name including the STATE:: prefix.

- **WHERE** (expression)

Specifies a [logical expression](_reference/LogicalExpressions.md) for tick selection to get values from the given **TICK SET**s. 

**Examples:**

```
UPDATE_FROM_TICK_SET(TICK_SET='STATE::S1',WHERE='SIZE<=100')UPDATE_FROM_TICK_SET(TICK_SET='STATE::S1')
```

See the tick_set_3 example in TICK_SETS.otq.

[State variables](_reference/StateVariables.md)

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
