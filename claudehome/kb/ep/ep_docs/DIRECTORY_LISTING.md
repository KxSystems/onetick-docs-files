---
name: DIRECTORY_LISTING
kind: event_processor
category: Other
source: ep_guide/EP/DIRECTORY_LISTING.htm
---

# DIRECTORY_LISTING

**Type:** Other

**Description:** Shows the hierarchy of the server's file system. Timestamps of the ticks created by DIRECTORY_LISTING are set to the start time of the query.

When this function is invoked on the remote server, symbol names for the graph must name the directories (absolute path) on the remote file system. In order to see the file system hierarchy of the client's local box, the database of the input symbols should be specified as LOCAL.

Python class name: DirectoryListing

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **RECURSIVE_LISTING** (Boolean)

If set the EP returns all available paths in the OS file system with a prefix specified in the symbol names path.
 Default value: false

- **GET_ABSOLUTE_PATH** (Boolean)

If set, the output of the EP carries the absolute paths of files. Otherwise, it carries file paths starting with those specified in the symbol names path.
 Default value: false

**Access control:** By default, all users are allowed to use this event processor for listing any directories. Limitations can be applied using access control. If DIRECTORY_LISTING is present in the access control event processor list, then only the specified roles can use this event processor. Additionally, for each role allowed directories can be specified. If some directory is allowed, all of its subdirectories are allowed. Omitting this parameter means that all directories are allowed. If a user has several roles, she has access to a directory, if allowed, for at least one of her roles. One can also specify allowed directories list in the event processor level (not only role level). This means that directories listed in the event processor level are allowed for all users (whose roles aren't mentioned under the section for this event processor, or user does not have any role in the access control file). Role level permissions override event processor level permissions for the users whose roles are mentioned in access control for this ep.

Directories are specified using any separator symbol (colon is the default). Here is an example how to specify role level permissions:

<allow role="developers" directories="/home/developer;/work" path_separator=";"/>

Here is an example how to specify item level permissions:

<ep id="DIRECTORY_LISTING" directories="/home/developer;/work" path_separator=";">

**Examples:**

Shows the content of the directory, the path to which is specified in symbols:

DIRECTORY_LISTING ()

See the DIRECTORY_LISTING in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, directory, listing, absolute path, timestamp, reset, query start time, time
