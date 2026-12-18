---
name: DETECT_CATEGORY
kind: event_processor
category: Text
source: ep_guide/EP/TEXT/DETECT_CATEGORY.htm
---

# DETECT_CATEGORY

**Type:** Text

**Description:** Modifies the input tick series by adding a new field to each tick. The new field contains the categories of the specified text field. Those categories are determined from the dictionary file. It contains mapping from words to its categories.

Python class name: TextDetectCategory

**Input:** A time series of ticks.

**Output:** A modified time series of ticks, one output tick for each input tick.

**Parameters:**

- **KEY_FIELD** (string)

The name of the field for which categories should be added. The field should be textual.

- **DICTIONARY_FILE** (string)

File name that contains mapping from words to its categories. That file must have two columns, single word and its categories, separated by commas.

- **MAPPED_VALUE_FIELD** (string)

The name of the added field.

Default: CATEGORIES

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: text, category
