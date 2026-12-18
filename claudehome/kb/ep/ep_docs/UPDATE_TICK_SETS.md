---
name: UPDATE_TICK_SETS
kind: event_processor
category: Transformer
source: ep_guide/EP/UPDATE_TICK_SETS.htm
---

# UPDATE_TICK_SETS

**Type:** Transformer

**Description:** Inserts each input tick that is matching a selection criterion to the specified **TICK SET**.

Python class name: UpdateTickSets

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **TICK_SETS** (string)

A mandatory parameter that specifies a comma-separated list of **TICK SET**s to be updated. **TICK SET**s should be specified by full name including the STATE:: prefix.

- **WHERE** (expression)

Specifies a [logical expression](_reference/LogicalExpressions.md) for tick selection to insert into the given **TICK SET**s. .

- **VALUE_FIELDS** (string)

Comma-separated list of value fields to be inserted into tick sets (if param is empty, all fields of input tick are inserted). Note that this applies only to non-key fields (key-fields are always included).

- **ERASE_CONDITION** (expression)

The **ERASE_CONDITION** specifies a criterion for ticks to be erased from the given **TICK SET**s. The same rules of constructing a **WHERE** expression apply also for **ERASE_CONDITION** expression. In case for a particular tick both **WHERE** and **ERASE_CONDITION** evaluate to true, **ERASE_CONDITION** takes precedence, i.e. the tick is effectively erased from the given sets.

**Examples:**

```
UPDATE_TICK_SETS(TICK_SETS='STATE::S1,STATE::S2',WHERE='SIZE<=100',ERASE_CONDITION='SIZE>50')UPDATE_TICK_SETS(TICK_SETS='STATE::S1,STATE::S2',WHERE='SIZE<=100')UPDATE_TICK_SETS(TICK_SETS='STATE::S1')
```

See the tick_set_1 example in TICK_SETS_AND_LISTS.otq.

[State variables](_reference/StateVariables.md)

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
