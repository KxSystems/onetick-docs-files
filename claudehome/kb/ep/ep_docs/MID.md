---
name: MID
kind: event_processor
category: Transformer
source: ep_guide/EP/MID.htm
---

# MID

**Type:** Transformer

**Description:** Adds to the stream of quote ticks a numeric attribute named MID whose value for each tick is equal to the mid-quote: MID = (BID_PRICE+ASK_PRICE)/2.

Python class name: Mid

**Input:** A time series of ticks containing fields BID_PRICE and ASK_PRICE.

**Output:** A time series of ticks.

**Parameters:**

- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)

**Examples:** See the following:

See the MID example in AGGREGATION_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
