---
name: SHOW_OTQ_LIST
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_OTQ_LIST.htm
---

# SHOW_OTQ_LIST

**Type:** Other

**Description:** This EP lists local or remote OTQs depending on OTQ_LOCALITY parameter. Search is performed in folders provided by OTQ_FILE_PATH config variable.

Note that OTQ_LOCALITY is relative to host where the query gets executed. Use of LOCAL:: for symbol name will trigger local execution.

It must be the first (source) EP on the graph.

Python class name: ShowOtqList

**Input:** None.

**Output:** List of OTQs.

**Parameters:**

- **OTQ_LOCALITY** (enumerated type)

Specifies locality of OTQs to list. Possible values are:

 - **LOCAL** - List only local OTQs.
 - **REMOTE** - List only remote OTQs.

Default: LOCAL

- **SHOW_INDIVIDUAL_QUERIES** (Boolean)

Specifies if all individual queries in otq files must be shown.
 Default: FALSE

- **REMOTE_SERVERS_AND_DBS** (string)

A comma-separated list of remote servers and DB names to populate OTQs from, in addition to all servers configured in the locator file. This parameter has its effect only when OTQ_LOCALITY is set to REMOTE.
 Default: EMPTY

**Examples:** List all local OTQs (LOCAL:: symbol name must be provided):

SHOW_OTQ_LIST(LOCAL , FALSE)

See the SHOW_OTQ_LIST in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: OTQ, list
