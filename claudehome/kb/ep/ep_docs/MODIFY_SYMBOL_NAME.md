---
name: MODIFY_SYMBOL_NAME
kind: event_processor
category: Other
source: ep_guide/EP/MODIFY_SYMBOL_NAME.htm
---

# MODIFY_SYMBOL_NAME

**Type:** Other

**Description:** Modifies the name of the symbol that provides input ticks for this node. The value of the new name must be a string. This event processor (EP) also modifies the value of _SYMBOL_NAME by setting it to compute the new symbol name. The modified value of _SYMBOL_NAME applies to all EPs that are the sources of this EP. It does not apply to its outputs (sinks).

Python class name: ModifySymbolName

**Input:** A single series of ticks.

**Output:** An unchanged series of input ticks.

**Parameters:**

- **SYMBOL_NAME** (expression)

A [logical expression](_reference/LogicalExpressions.md). 

**Note:** The resulting symbol cannot override the DB name portion of the symbol. Overriding the DB name can only be done by specifying
 <DB name>::<Tick type> in the "Tick type" field of an EP.

**Examples:** A modified symbol name to end with an .N suffix:

MODIFY_SYMBOL_NAME(SYMBOL_NAME=_SYMBOL_NAME+'.N')

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)

Tags: Data.Edit, name, change, modify, SYMBOL_NAME
