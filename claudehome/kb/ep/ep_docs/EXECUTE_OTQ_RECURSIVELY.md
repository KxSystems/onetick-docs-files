---
name: EXECUTE_OTQ_RECURSIVELY
kind: event_processor
category: Other
source: ep_guide/EP/EXECUTE_OTQ_RECURSIVELY.htm
---

# EXECUTE_OTQ_RECURSIVELY

**Type:** Other

**Description:** Executes the specified non CEP OTQ on all discoverable OneTick hosts. The OTQ can be specified both by name (can be also a file path) and by file content. In the former case the OTQ should exist on all accessible hosts (error will be reported for the ones which do not have it). All output ticks have the timestamp of the query start time. The original timestamps of the output ticks are written into **TICK_TIME** special field.

The EP allows query execution on any remote host by explicitly specifying host name as a query symbol (represented as "REMOTE@server_ip:server_port").

Note that the start and end timestamps override the timestamps of the specified OTQ query.

Python class name: ExecuteOtqRecursively

**Input:** No input (this EP is a data source and should be the root of the graph).

**Output:** The combined output of the specified OTQ. Two extra fields, namely, **SERVER_ADDRESS** and **TICK_TIME** are added to all output ticks. The former contains the address of the server on which the query was executed, the latter contains the original timestamp of the output tick.

**Parameters:**

- **FILE_NAME** (string)

Specifies the query to be executed (in local or remote location) as a path to an .otq file, optionally followed by the query name.
 Default value: <empty>

- **FILE_CONTENTS** (string)

If not empty, the EP treats its value as a content of the OTQ file from which it should construct the query. The FILE_NAME can be omitted as it is not used.
 Default value: <empty>

- **OTQ_PARAMS** (string)

Comma-separated list of <name>=<value> pairs, specifying OTQ parameters for the specified query.
 Default value: <empty>

- **DEEP_SCAN** (Boolean)

If true, the EP will process a deeper scan to execute the OTQ on all accessible host.
 Default value: false

- **SKIP_LOCAL_HOST** (Boolean)

If true, the EP will not execute the query on the host initiating the query (client host or the first tick server host).
 Default value: false

**Examples:**

See the examples in execute_otq_recursively_example.otq.

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
