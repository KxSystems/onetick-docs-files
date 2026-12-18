---
name: WRITE_TO_FIX
kind: event_processor
category: Output Adapter
source: ep_guide/EP/OMD/WRITE_TO_FIX.htm
---

# WRITE_TO_FIX

**Type:** Output Adapter

**Description:** Publishes incoming ticks to a FIX acceptor.

To be able to run it, the following entry needs to be added to the main configuration file:

LOAD_FIX=true

**Input:** A time series of ticks

**Output:** A time series of ticks or none

**Parameters:**

- **FIX_CONFIG_FILE** (string)

Quickfix configuration file path that contains the details on how to connect to acceptor. For more details check here.

- **FIELD_FID_MAP** (string)

Dictionary of additional fileds to map OMD fileds to FIX. See here for details.

[OutputAdapters](../_reference/OutputAdapters.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
