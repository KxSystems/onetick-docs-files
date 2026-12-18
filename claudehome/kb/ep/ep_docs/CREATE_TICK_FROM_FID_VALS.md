---
name: CREATE_TICK_FROM_FID_VALS
kind: event_processor
category: Transformer
source: ep_guide/EP/CREATE_TICK_FROM_FID_VALS.htm
---

# CREATE_TICK_FROM_FID_VALS

**Type:** Transformer

**Description:** This event processor (EP) creates a tick from READ_FROM_RAW RECORD_MILTI_TICK_BEGIN / RECORD_MILTI_TICK_END block of ticks. For each fid newly created tick has a column with FID_<fid> name for positive fids and a column with FID_m<fid> name for negative fids. If in the input SYMBOL_NAME field exists the EP keeps it in the output tick. All fields in the output have string type with length that has STRING_VAL field in READ_FROM_RAW EP.

Python class name: CreateTickFromFidVals

**Input:** A time series of ticks from [READ_FROM_RAW](READ_FROM_RAW.md) output.

**Output:** A tick for each group of ticks of READ_FROM_RAW output.

**Example:** Transforms READ_FROM_RAW output then analyzes it(note you may need to configure READ_FROM_RAW EP)

See FID_VAL_FILE_ANALYZER.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Raw file, data analysis, show, per fid, per symbol, summary
