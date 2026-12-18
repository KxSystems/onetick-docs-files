---
name: SHOW_TICK_DESCRIPTOR
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_TICK_DESCRIPTOR.htm
---

# SHOW_TICK_DESCRIPTOR

**Type:** Filter

**Description:** This event processor (EP) shows either properties of each field of every arriving tick descriptor or properties of each arriving descriptor, depending on the value of LEVEL_OF_DETAIL parameter. In order to be able to see where one tick descriptor ends and another one starts, output attribute INDEX carries the order of arrival of a tick descriptor, starting from 1. The other attributes of per-field output are NAME, TYPE, SIZE (in bytes), STATE_KEY_FLAG (0/1) to indicate whether the field is a part of the state key, and TYPE_FOR_EP to indicate which type specifier must be used in EPs (ADD_FIELD , UPDATE_FIELD , etc.). The attributes of per-tick descriptor output are INDEX, PROPERTY_NAME and PROPERTY_VALUE.

This EP shows the query-driven dynamic tick descriptor of the tick stream, because the field structure of the tick stream can change within the query by having PASSTHROUGH FIELDS=PRICE, SIZE, or MERGE on QTE and TRD, for example. SHOW_TICK_DESCRIPTOR will display that dynamic tick structure.

Per-tick descriptor output always includes a dynamically computed property TICK_SIZE_BYTES, with property value set to the length of the fixed-size part of a tick.

Alternatively, to see the static tick descriptor of the database, use the [SHOW_TICK_DESCRIPTOR_IN_DB](SHOW_TICK_DESCRIPTOR_IN_DB.md) EP.

Python class name: ShowTickDescriptor

**Input:** A time series of ticks.

**Output:** A tick for each field of each arriving tick descriptor or a tick for each arriving tick descriptor, depending on the value of LEVEL_OF_DETAIL parameter.

**Parameters:**

- **LEVEL_OF_DETAIL** (string)

Supported values are PER_FIELD and PER_TICK_DESCRIPTOR.
 Default: PER_FIELD

**Examples:** Show all fields of all arriving tick descriptors:

SHOW_TICK_DESCRIPTOR ()

See the SHOW_TICK_DESCRIPTOR example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Show, show, descriptor, fields, screen, filter
