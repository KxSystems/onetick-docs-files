---
name: SHOW_CONFIGURED_TIME_RANGES
kind: event_processor
category: Other
source: ep_guide/EP/DB/SHOW_CONFIGURED_TIME_RANGES.htm
---

# SHOW_CONFIGURED_TIME_RANGES

**Type:** Other

**Description:** Returns the configured time ranges for the database, without truncating them to the query start/end times (see [DB/SHOW_LOADED_TIME_RANGES](SHOW_LOADED_TIME_RANGES.md)).

Python class name: DbShowConfiguredTimeRanges

**Input:** None

**Output:** For each configured database time range, a single tick is returned specifying the time range by start_date and end_date, represented in milliseconds since epoch, location, initial_location, access_method, archive_duration, growable_archive, day_boundary_tz, day_boundary_offset, alternative_locations specified in LOCATION section of locator files.

**Parameters:**

- **DB_NAME**

Specifies the database name to get the configuration for. If not specified, the database name is extracted from the bound symbol.

See the DB_SHOW_CONFIGURED_TIME_RANGES example in OTHER_EXAMPLES.otq.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: database
