---
name: COALESCE
kind: event_processor
category: Union
source: ep_guide/EP/COALESCE.htm
---

# COALESCE

**Type:** Union

**Description:** Used to fill the gaps in one time series with the ticks from one or several other time series.

This event processor considers ticks that arrive from several sources at the same time as being the same, allowing for possible delay across the sources when determining whether the ticks are the same. When the same tick arrives from several sources, it is only propagated from the source that has the highest priority among those sources.

In order to distinguish time series the event processor adds the SYMBOL_NAME field.

Python class name: Coalesce

**Input:** Multiple time series of ticks.

**Output:** A coalesced time series of ticks.

**Parameters:**

- **PRIORITY_ORDER** (string)

A comma-separated list of the names of input time series.

- **MAX_SOURCE_DELAY** (double)

The maximum time in seconds by which a tick from one input time series can arrive later than the same tick from another time series.

**Note:** Input ticks do not necessarily have the same structure - they can have different fields. Also SOURCE field is added to each tick which lacks it to identify the source from which the tick is coming. Hence, one must avoid adding SOURCE field in event processors positioned after COALSECE.

**Example:**

Given time series of the last trade price over every 60 seconds for databases DB1 and DB2, fills the gaps in the time series for DB1 with the values from the time series for DB2.

LAST(60),COALESCE("DB1::TRD,DB2::TRD",0);DB1::TRD+DB2::TRD

See the COALESCE_EXAMPLE example in UNION_EXAMPLES.otq and coalesce.otq.

[Unions](_reference/Unions.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, merge, combine, series, gaps, fill, composite, repair, fix
