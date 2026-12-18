---
name: SHOW_COMPRESSED_FILE_CONTENT
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_COMPRESSED_FILE_CONTENT.htm
---

# SHOW_COMPRESSED_FILE_CONTENT

**Type:** Other

**Description:** Shows the content of the specified compressed file/archive. Timestamps of the ticks created by SHOW_COMPRESSED_FILE_CONTENT are set to the start time of the query.

When this function is invoked on the remote server, symbol names for the graph must name the files (absolute path) on the remote file system. To see the file content of the client's local box, the database of the input symbols should be specified as LOCAL.

Python class name: ShowCompressedFileContent

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **RECURSIVE_LISTING** (Boolean)

If set, the EP returns all available paths inside compressed files.
 Default value: false

**Examples:**

Shows the content of the compressed file or archive, the path to which is specified in symbols:

SHOW_COMPRESSED_FILE_CONTENT ()

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, directory, listing, absolute path, timestamp, reset, query start time, time
