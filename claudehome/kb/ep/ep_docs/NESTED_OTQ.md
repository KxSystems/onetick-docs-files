---
name: NESTED_OTQ
kind: event_processor
category: Guide
source: ep_guide/EP/NESTED_OTQ.htm
---

# NESTED_OTQ

**Type**: Other

**Description**: Allows query nesting in graph queries.

This EP can be used only in graph queries constructed by an API. It cannot be inserted from the GUI.

To specify output and input pins in a nested query to which sinks or sources of NESTED_OTQ EP is connected, output_name and input_name(if not specified source_name will be used) can be used correspondingly (when adding a sink or source using API functions).

Python class name: NestedOtq

**Input**: A time series of ticks.

**Output**: A time series of ticks.

**Parameters**:

- **OTQ_NAME** (string)

The nested query name. It should contain the full query name (<otq_file_path>::<query_name>) if the specified .otq file contains multiple queries.

To specify remote queries the following syntax can be used (see [Viewing and Executing Remote Queries](_reference/Viewing_and_Executing_Remote_Queries.md)):

remote://<DBNAME>::[full/or/relative/path/]myotq.otq::Graph_1

Default: empty

- **OTQ_PARAMETERS** (string)

A comma-separated list of OTQ parameters to be passed to the nested query.
 Default: empty

- **SHARED_STATE_VARIABLES** (string)

A comma separated list of state variables that refer to variables from the outer (i.e., the graph that this EP belongs to) graph (see [State Variables](_reference/StateVariables.md)).

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, sharing queries, otq, inner query, outer query
