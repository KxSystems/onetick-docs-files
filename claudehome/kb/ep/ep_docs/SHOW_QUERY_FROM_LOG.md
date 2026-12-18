---
name: SHOW_QUERY_FROM_LOG
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_QUERY_FROM_LOG.htm
---

# SHOW_QUERY_FROM_LOG

**Type:** Other

**Description:** Returns the query from a given log line. If access control is enabled on the server, then corresponding permissions will be required.

Python class name: ShowQueryFromLog

**Input:** None

**Output:** Returns the log line about the query in OTQ format, or throws an exception if the query was not found.

**Parameters:**

- **LOG_FILE_NAME** (string)

Specifies the relative or absolute path to the log file.

- **LINE_IN_THE_LOG** (integer)

Specifies the line number(both actual graph and RequestStart lines can be specified)

**Access control:**

By default, all users are allowed to use this event processor for reading from any directory. Limitations can be applied using access control. If SHOW_QUERY_FROM_LOG is present in an access control event processor list, then only the specified roles can use this event processor. Additionally, for each role allowed directories can be specified. If some directory is allowed, all of its subdirectories are allowed. Omitting this parameter means that all directories are allowed. If a user has several roles, access is granted if at least one of her roles is allowed. One can also specify allowed directories list in the event processor level (not only role level). This means that directories listed in the event processor level are allowed for all users (whose roles aren't mentioned under the section for this event processor, or the user does not have any role in the access control file). Role level permissions override event processor level permissions for users whose roles are mentioned in access control for this EP. If the LOG_FILE_NAME parameter holds a relative path, then the SERVER_LOG_DIR config parameter will be used to get the absolute path to the log file. Directories are specified using any separator symbol (comma is the default).

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
