---
name: MODIFY_TS_FIELD_PROPERTIES
kind: event_processor
category: Guide
source: ep_guide/EP/MODIFY_TS_FIELD_PROPERTIES.htm
---

# MODIFY_TS_FIELD_PROPERTIES

**Type**: Other

**Description**: Modifies a property for the specified tick descriptor field (see td_field_properties.html). Note that certain properties that pertain to fields are actually set on tick descriptor level, [MODIFY_TS_PROPERTIES](MODIFY_TS_PROPERTIES.md) should be used for those.

Note that in most if not all cases, modifying these properties has no relevance/effect on analytics. The main application of this EP is to annotate a tick descriptor with properties for further processing by loading logic. This is useful if the query is used for transformation of ticks prior to loading (see docs/transforming_ticks_in_loader.html) or when the query itself writes to a database or raw data using [WRITE_TO_ONETICK_DB](WRITE_TO_ONETICK_DB.md) or [WRITE_TO_RAW](WRITE_TO_RAW.md).

Python class name: ModifyTsFieldProperties

**Input**: A time series of ticks

**Output**: A time series of ticks

**Parameters**:

- **FIELD_NAME** (string)

A field, whose properties will be modified.

- **PROPERTY_NAME** (string)

Property to modify. A user-defined property or one of predefined properties (see docs/datamodeling.html#td_field_properties).

- **PROPERTY_VALUE** (string)

The value of the property.

- **ALLOW_MISSING_FIELDS** (boolean)

If set to TRUE, then the EP will not throw an exception, if **FIELD_NAME** is not specified or doesn't exist in tick descriptor
 Default: FALSE

**Examples:**

```
MODIFY_TS_FIELD_PROPERTIES(FIELD_NAME=PRICE,PROPERTY_NAME=DELTA_VALUE_SUPPORT,PROPERTY_VALUE=1)MODIFY_TS_FIELD_PROPERTIES(FIELD_NAME=FLD,PROPERTY_NAME=DELTA_VALUE_SUPPORT,PROPERTY_VALUE=a,ALLOW_MISSING_FIELDS=true)
```

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series, modify
