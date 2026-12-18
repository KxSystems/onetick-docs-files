---
name: INTERPOLATE
kind: event_processor
category: Transformer
source: ep_guide/EP/INTERPOLATE.htm
---

# INTERPOLATE

**Type:** Transformer

**Description:** Compute a series of interpolated ticks at regular intervals.

Python class name: Interpolate

**Input:** A time series of ticks.

**Output:** A time series of ticks, one for each bucket.

**Parameters:**

- **METHOD** (enumerated type - LINEAR|STEP)

When set to LINEAR, linear interpolation is performed. When set to STEP, the last non-null value is taken as the interpolation result.

- **INTERVAL** (seconds)
- **INPUT_FIELD_NAMES** (string)
- **OUTPUT_FIELD_NAMES** (string)

**Examples:** Output a stream of interpolated prices every 5 seconds:

INTERPOLATE (LINEAR,5, PRICE)

See the INTERPOLATE example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
