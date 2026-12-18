---
name: EXPORTING_CORES_INFO
kind: event_processor
category: Other
source: ep_guide/EP/LICENSE/EXPORTING_CORES_INFO.htm
---

# EXPORTING_CORES_INFO

**Type:** Other

**Description:** Shows information about exporting cores from license server. This EP is currenbtly not supported (an exception is thrown) by the license servers used in the Kubernetes setup (e.g. short-term license grant setup)

This EP must be run REMOTE-ly on a license server.

Python class name: LicenseExportingCoresInfo

**Input:** None.

**Output:** A tick with EXPORTED_TS_LICENSE_MAX_CORES and EXPORTED_TS_LICENSE_CORES_IN_USE fields. 

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: license
