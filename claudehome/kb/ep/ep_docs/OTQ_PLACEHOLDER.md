---
name: OTQ_PLACEHOLDER
kind: event_processor
category: Guide
source: ep_guide/EP/OTQ_PLACEHOLDER.htm
---

# OTQ_PLACEHOLDER

**Description:** This EP can be used only in graph queries constructed by an API. Has the same functionality as _OTQ_PLACEHOLDER EP.

**Parameters:**

- **OTQ_PATH**

Nested OTQ query name.
 Default: an OTQ parameter *$OTQ_PATH*

- **OTQ_PARAMETERS**

Space-separated list of names of OTQ parameters of the nested OTQ.
 Default: *$PARAM1 $PARAM2*

- **INPUT_PIN_NAMES**

Space-separated list of names of input pins of the nested OTQ query.
 Default: *IN*

- **OUTPUT_PIN_NAMES**

Space-separated list of names of output pins of the nested OTQ query.
 Default: *OUT*

- **COMMENT_OUT**

If set to *true*, *yes*, or *1*, the OTQ_PLACEHOLDER is treated as commented out; that is, the nested OTQ query specified in the OTQ_PATH parameter is ignored. eval and expr are also supported, assuming the resulted value is numeric.
