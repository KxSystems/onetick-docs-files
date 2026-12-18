---
name: INTERCEPT_INITIALIZATION_TICKS
kind: event_processor
category: Filter
source: ep_guide/EP/INTERCEPT_INITIALIZATION_TICKS.htm
---

# INTERCEPT_INITIALIZATION_TICKS

**Type:** Filter

**Description:** This event processor removes initialization ticks, thus preventing them from delivery to the client application.

Python class name: InterceptInitializationTicks

**Input: **A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** There are no parameters for this event processor.

**Examples:**

Hide all data quality events within time interval:

INTERCEPT_INITIALIZATION_TICKS ()

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, messages, remove, data quality, quality
