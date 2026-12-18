---
name: ENCODING_CONVERTER
kind: event_processor
category: Transformer
source: ep_guide/EP/ENCODING_CONVERTER.htm
---

# ENCODING_CONVERTER

**Type:** Transformer

**Description:** Converts the values of selected target string or varstring fields in each input tick to a specified encoding, with the converted values output in varstring format. **NOTE:** the most important supported encoding names are: ASCII, UTF-8, UTF-16, UTF-32, Latin-1, Windows-1252, MacRoman, ISO 8859-1. For the full list of existing string encoding names, please check the link

Python class name: EncodingConverter

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **FIELDS** (string)

Specifies a comma-separated list of fields to be converted. If the parameter is empty, all string and varstring fields will be converted..

- **INPUT_ENCODING** (string)

The encoding format for the input data.

- **INPUT_ENCODING** (string)

The encoding format for the output data.

**Examples:**

ENCODING_CONVERTER (FIELDS="SPECIAL_NAME,VARSTRING_FILED_NAME",INPUT_ENCODING="ASCII",OUTPUT_ENCODING= "UTF-8")

ENCODING_CONVERTER (INPUT_ENCODING="ASCII",OUTPUT_ENCODING= "UTF-8")

See the ENCODING_CONVERTER_EXAMPLE in ENCODING_CONVERTER_EXAMPLE.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
