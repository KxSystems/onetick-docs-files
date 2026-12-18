---
name: SHOW_EP_INFO
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_EP_INFO.htm
---

# SHOW_EP_INFO

**Type:** Other

**Description:** Shows description for requested event processor searching all accessible tick servers.

Python class name: ShowEpInfo

**Input:** None

**Output:** A tick describing event processor.

**Note:** To define the properties of a UDEP (for example; category, parameter dependencies, and so on), specify the UDEP_GUI_DESCRIPTOR_FILES variable in the config file.

**Parameters:**

- **EP_NAME** (string)

Event processor name to retrieve description for.

- **PREFER_LOCAL_INFO** (boolean)

If set to true and local description is present, no attempt is performed to retrieve description from accessible tick servers.

 Default value is false.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors
