---
name: SHOW_FUNCTION_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_FUNCTION_LIST.htm
---

# SHOW_FUNCTION_LIST

**Type:** Other

**Description:** Returns the list of functions and their descriptions.

Python class name: ShowFunctionList

**Input:** None

**Output:** A single tick for every parameter of each event processor.

The PARAMETER_TYPE field takes its values from the omd::DataType::data_type_t enumeration.

If a function does not have parameters, only one tick is propagated with HAS_PARAMETERS=false. In this case, numeric fields that are describing parameters, take the value 0 (except for PARAMETER_TYPE, which takes -1) and string fields take empty string.

**Parameters:** None

See the SHOW_FUNCTION_LIST example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
