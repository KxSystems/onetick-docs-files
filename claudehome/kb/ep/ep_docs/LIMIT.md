---
name: LIMIT
kind: event_processor
category: Other
source: ep_guide/EP/LIMIT.htm
---

# LIMIT

**Type:** Other

**Description:** Propagates ticks until the count limit is reached. Once the limit is reached, hidden ticks will still continue to propagate until the next regular tick appears.

Python class name: Limit

**Input:** A time series of ticks.

**Output:** A time series with up to N(determined by the **TICK_LIMIT** parameter) ticks

**Parameters:**

- **TICK_LIMIT**

Mandatory parameter. The number of regular ticks to propagate.
 Must be a non-negative integer or -1, which will mean no limit

- **TICK_OFFSET**

The number of regular ticks to skip before starting to propagate.
 Must be a non-negative integer.

- **APPLY_ACROSS_SYMBOLS**

If set to true, the tick limit and offset are counted across all symbols combined, rather than separately for each individual symbol.
 This parameter applies within symbols of a single database.
 Default value: false.

**Warning:** This parameter should not be used when multiple queries are executed as part of the same request group (e.g. multiple chain queries in a single file run through tickdb_query.exe), as the counter state might be shared across queries in the group and will produce incorrect results.

**Examples:**

LIMIT (10)

[Other Processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: limit
