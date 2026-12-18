---
name: DISK_USAGE
kind: event_processor
category: Other
source: ep_guide/EP/DISK_USAGE.htm
---

# DISK_USAGE

**Type:** Other

**Description:** This event processor (EP) shows the current usage statistics on a disk (mount point, total size, used size, available size, use percentage).

It must be the first (source) EP on the graph.

Input symbols for the queries that involve this EP are expected to be any valid path on the required disk.

Python class name: DiskUsage

**Input:** A time series of ticks.

**Output:** Disk usage statistics.

**Parameters:** There are no parameters for this event processor.

**Examples:** Shows the disk usage:

SHOW_DISK_USAGE()

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: DB, disk, file system, hardware, statistics, usage
