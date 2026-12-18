---
name: SHOW_EP_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_EP_LIST.htm
---

# SHOW_EP_LIST

**Type:** Other

**Description:** Shows available event processors from all tick servers accessible from the process (it could be a client process, or could be a tick server, depending on where a queried symbol resides) where the query containing this event processor is executed.

Python class name: ShowEpList

**Input:** None

**Output:** One tick for each parameter of every event processor.

**Note:** To define the properties of a UDEP (for example; category, parameter dependencies, and so on), specify the UDEP_GUI_DESCRIPTOR_FILES variable in the config file.

**Parameters:**

- **LEVEL_OF_DETAIL** string

Specifies the level of detail to show. Supported values are PER_EP_PARAMETER and PER_EP.
 Default value is PER_EP_PARAMETER.

- **SHOW_DOCUMENTATION** boolean

Must be set to false if LEVEL_OF_DETAIL is PER_EP_PARAMETER. When set to true, field DESCRIPTION will be added, with contents of the document for this EP saved in it.
 Default value is false.

-

For PER_EP_PARAMETER, if an event processor does not have parameters, only ticks are propagated with HAS_PARAMETERS=false. In this case, numeric fields describing parameters take the value 0 (except for PARAMETER_PROPERTY_FLAGS that takes -1) and all string fields take empty string. Each propagated tick contains the following fields:

TIMESTAMP, EVENT_PROCESSOR_NAME, EP_CATEGORY, EP_IS_SOURCE, HAS_PARAMETERS, PARAMETER_NAME, PARAMETER_DEFAULT_VALUE, PARAMETER_DESCRIPTION, PARAMETER_PROPERTY_FLAGS, PARAMETER_CHOICES, IS_ADVANCED, DEPENDS_EXPR, VALIDATOR_EXPR, TYPE_EXPR

For PER_EP, a tick per event processor is propagated. Each propagated tick contains the fields below, with field DESCRIPTION added to the tick if SHOW_DOCUMENTATION parameter is set to true

TIMESTAMP, EVENT_PROCESSOR_NAME, CATEGORY, IS_SOURCE

**Example**:

See the SHOW_EP_LIST example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
