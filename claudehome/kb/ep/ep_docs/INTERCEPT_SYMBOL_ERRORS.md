---
name: INTERCEPT_SYMBOL_ERRORS
kind: event_processor
category: Filter
source: ep_guide/EP/INTERCEPT_SYMBOL_ERRORS.htm
---

# INTERCEPT_SYMBOL_ERRORS

**Type:** Filter

**Description:** This event processor removes per-symbol errors, thus preventing them from delivery to the client application.

Python class name: InterceptSymbolErrors

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** There are no parameters for this event processor.

**Examples:** Show all data quality events within time interval:

INTERCEPT_SYMBOL_ERRORS ()

See the INTERCEPT_SYMBOL_ERRORS example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, symbol, errors, clean
