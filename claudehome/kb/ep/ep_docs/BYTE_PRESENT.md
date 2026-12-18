---
name: BYTE_PRESENT
kind: event_processor
category: Filter
source: ep_guide/EP/BYTE_PRESENT.htm
---

# BYTE_PRESENT

**Type:** Filter

**Description:** Propagates ticks based on whether the value of the field specified by FIELD contains a byte in the set of bytes specified by **BYTES.**

Python class name: BytePresent

**Input:** A time series of ticks

**Output:** A filtered time series of ticks

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**FIELD**](_reference/FilterParams.md) (string)
- **BYTES** (comma-separated list of BYTES, both hexadecimal and decimal formats supported)

A set of bytes against which the field of the ticks will be compared. Note that invalid byte values are converted to zero.
 Default: empty set

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)

**Examples:**

BYTE_PRESENT (MMID, "0x87,17", false)

Keeps Only the ticks that have bytes 0x87 or 17 in their MMID field.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, values, character, compare, match
