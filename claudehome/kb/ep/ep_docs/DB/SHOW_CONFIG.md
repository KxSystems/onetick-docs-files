---
name: SHOW_CONFIG
kind: event_processor
category: Other
source: ep_guide/EP/DB/SHOW_CONFIG.htm
---

# SHOW_CONFIG

**Type:** Other

**Description:** Shows the specified configuration for a database.

Python class name: DbShowConfig

**Input:** None

**Output:** One or multiple ticks

**Parameters:**

- **DB_NAME**

Specifies the database name to get the configuration for. If not specified, the database name is extracted from the bound symbol.

- **CONFIG_TYPE** (DB_TIME_INTERVALS, LOCATOR_ENTRY - default)

If LOCATOR_ENTRY is specified, a string representing db's locator entry along with VDB_FLAG (this flag equals 1 when the database is virtual and 0 otherwise) will be returned.

If DB_TIME_INTERVALS is specified, then time intervals configured in the locator file will be propagated including additional information, such as LOCATION, ARCHIVE_DURATION, DAY_BOUNDARY_TZ, DAY_BOUNDARY_OFFSET, ALTERNATIVE_LOCATIONS, etc.

**Access control**:

EP shows a configuration information if user has READ_CONFIG permission or there is no READ_CONFIG category in the OneTickInstallation&AdministrationGuide.html's "Access Control File" section.

EP will not be accessible if READ_CONFIG category exists but a given user is not listed there.

See OneTickInstallation&AdministrationGuide.html's "Remote Operations" section, for additional information.

**Examples:**

```
DB/SHOW_CONFIG(CONFIG_TYPE=LOCATOR_ENTRY)
```

See the DB_SHOW_CONFIG example in OTHER_EXAMPLES.otq.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: database
