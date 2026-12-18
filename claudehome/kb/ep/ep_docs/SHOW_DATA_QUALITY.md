---
name: SHOW_DATA_QUALITY
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_DATA_QUALITY.htm
---

# SHOW_DATA_QUALITY

**Type:** Filter

**Description:** This event processor shows data quality events within the interval of the query. A **TICK_STATUS** field is added to each tick.

Python class name: ShowDataQuality

**Input:** A time series of ticks.

**Output:** A time series of data quality events.

**Parameters:** There are no parameters for this event processor.

**Examples:** Show all data quality events within time interval:

SHOW_DATA_QUALITY ()

See the SHOW_DATA_QUALITY example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, data, logical, quality, status
