---
name: REF_DATA
kind: event_processor
category: Other
source: ep_guide/EP/REF_DATA.htm
---

# REF_DATA

**Type:** Other

**Description:** Shows reference data for the specified security and reference data type. It can be used to view corporation actions, symbol name changes, primary exchange info and symbology mapping for a security(ies), as well as the list of symbologies, names of custom adjustment types for corporate actions present in a reference database as well as names of continuous contracts in database symbology.

This event processor must be an input node of the graph, since it generates ticks.

Python class name: RefData

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **REF_DATA_TYPE** (enumerated type)

Type of reference data to be queried. Possible values are:

 - **CORP_ACTIONS**
 - **SYMBOL_NAME_HISTORY**
 - **PRIMARY_EXCHANGE**
 - **SYMBOL_CALENDAR**
 - **SYMBOL_CURRENCY**
 - **SYMBOLOGY_MAPPING**
 - **SYMBOLOGY_LIST**
 - **CUSTOM_ADJUSTMENT_TYPE_LIST**
 - **ALL_CALENDARS**
 - **ALL_CONTINUOUS_CONTRACT_NAMES**

**Examples:** Show corporate actions for a given security:

REF_DATA (REF_DATA_TYPE='CORP_ACTIONS')

See the REF_DATA example in OTHER_EXAMPLES.otq.

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, reference data, ref data, data type
