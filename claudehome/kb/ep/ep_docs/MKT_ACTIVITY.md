---
name: MKT_ACTIVITY
kind: event_processor
category: Transformer
source: ep_guide/EP/MKT_ACTIVITY.htm
---

# MKT_ACTIVITY

**Type:** Transformer

**Description:** Adds a string field named MKT_ACTIVITY to each tick in the input tick stream. The value of this field is set to the union of session flags that apply for the security at the time of the tick, as specified in the calendar sections of the reference database (see Reference Database Guide). The calendar can either be specified explicitly by name (the CALENDAR sections of the reference database are assumed to contain a calendar with such a name), or default to the security- or exchange-level calendars for the queried symbol (the SYMBOL_CALENDAR or EXCH_CALENDAR sections of the reference database). The latter case requires a non-zero symbol date to be specified for queried symbols.

Python class name: MktActivity

**Input:** A time series of ticks.

**Output:** A time series of ticks, with session information.

**Parameters:**

- **CALENDAR_NAME** (string)

The calendar name to choose for the respective calendar from the CALENDAR sections of the reference database. Can not be used with 'CALENDAR_FIELD_NAME' parameter specified.
 Default: empty

- **CALENDAR_FIELD_NAME** (string)

The name of the field that contains per-tick calendar name to choose for the respective calendar from the CALENDAR sections of the reference database.
 Default: empty

**Examples:** Add the MKT_ACTIVITY column to every tick:

PASSTHROUGH,MKT_ACTIVITY

**Note**: When applying MKT_ACTIVITY to aggregated data, please take into account that session flags may change during the aggregation bucket. The field MKT_ACTIVITY, in this case, will represent the session flags at the time assigned to the bucket, which may be different from the session flags at some times during the bucket.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
