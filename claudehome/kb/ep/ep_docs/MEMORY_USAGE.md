---
name: MEMORY_USAGE
kind: event_processor
category: Other
source: ep_guide/EP/MEMORY_USAGE.htm
---

# MEMORY_USAGE

**Type:** Other

**Description:** This EP is for tracking memory usage by queries. It is now obsolete, and should not be used. See tick_server.html#Tracking_resource_usage for how use of process resources, including memory, should now be tracked.  

This EP shows information about cumulative memory usage of all queries executed by the tick server process, since the tick server process started or since the last time tick server's memory statistics were reset, whichever is more recent. Memory usage information is propagated as a tick with 3 numeric fields: TOTAL_ALLOCATED_MEMORY, TOTAL_UNRELEASED_MEMORY, and PEAK_ALLOCATED_MEMORY. Unless tick_server.exe was launched with the shared liballocation_interceptors library (see the tick_server.exe section of the OneTick Installation and Administration guide for details), all fields of the output tick will contain 0. 

This event processor must be an input node of the graph in which it is used.

Python class name: MemoryUsage

**Input:** None

**Output:** A single tick.

**Parameters:**

- **RESET_MEMORY_STATS** (Boolean)

A true value resets accumulated memory usage information.
 Default: false

**Example:**

MEMORY_USAGE(RESET_MEMORY_STATS='false')

See the MEMORY_USAGE example in OTHER_EXAMPLES.otq.

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, memory, usage, tick server
