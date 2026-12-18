---
name: MODIFY_TS_PROPERTIES
kind: event_processor
category: Guide
source: ep_guide/EP/MODIFY_TS_PROPERTIES.htm
---

# MODIFY_TS_PROPERTIES

**Type**: Other

**Description**: Modifies a tick descriptor property (see td_properties.html) of the tick descriptors propagated through the EP. Note that in most if not all cases, modifying these properties has no relevance/effect on analytics. The main application of this EP is to annotate a tick descriptor with properties for further processing by loading logic. This is useful if the query is used for transformation of ticks prior to loading (see transforming_ticks_in_loader.html) or when the query itself writes to a database or raw data using [WRITE_TO_ONETICK_DB](WRITE_TO_ONETICK_DB.md) or [WRITE_TO_RAW](WRITE_TO_RAW.md).

Python class name: ModifyTsProperties

**Input**: A time series of ticks

**Output**: A time series of ticks

**Parameters**:

- **PROPERTY_NAME** (string)

Name of the property to modify.

This can be a user-defined name or one of the predefined properties (see docs/datamodeling.html#td_properties). Default: STATE_KEYS (see docs/td_properties.html#STATE_KEYS)

- **PROPERTY_VALUE** (string)

The value of the property.

**Examples:**

```
MODIFY_TS_PROPERTIES(PROPERTY_NAME="STATE_KEYS",PROPERTY_VALUE="BUY_SELL_FLAG,ORDER_ID")
```

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series, modify
