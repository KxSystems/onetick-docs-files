---
name: FID_VAL_FILE_ANALYZER
kind: event_processor
category: Filter
source: ep_guide/EP/FID_VAL_FILE_ANALYZER.htm
---

# FID_VAL_FILE_ANALYZER

**Type:** Filter

**Description:** This event processor (EP) is for analyzing raw rt files. Depending on LEVEL_OF_DETAIL parameter it returns per-fid, per-symbol, or summary information of specified raw rt file.

When LEVEL_OF_DETAIL is PER_FID, for each fid the EP automatically detects the data type, retrieves the data length for string types, returns the number of occurrences of the fid, the number of distinct values, a list of actual values, as well as the minimum and maximum values for the numeric types.

When LEVEL_OF_DETAIL is PER_SYMBOL, for each symbol the EP returns the number of messages for the symbol.

For the SUMMARY case, it only returns the number of ticks it has processed.

Python class name: FidValFileAnalyzer

**Input:** A time series of ticks from [CREATE_TICK_FROM_FID_VALS](CREATE_TICK_FROM_FID_VALS.md) output.

**Output:** A tick for each fid or a tick for each symbol or number of ticks: depending on the value of the LEVEL_OF_DETAIL parameter.

**Parameters:**

- **LEVEL_OF_DETAIL** (string)

Supported values are PER_FID, PER_SYMBOL and SUMMARY.

- **MAX_DISTINCT_FID_VALS_TO_TRACK** (int)

In PER_FID mode shows the maximum count of distinct values to track for a fid. Distinct values beyong that limit will be silently ignored. 

Default: 50

- **DICTIONARY** (string)

File name that contains mapping from *xxx* to its *yyy*. The file must have two columns: *xxx* and *yyy*.

**Example:** Does per-fid analysis of data given by READ_FROM_RAW (note you may need to configure READ_FROM_RAW EP).
 See FID_VAL_FILE_ANALYZER in FID_VAL_FILE_ANALYZER.otq?FID_VAL_FILE_ANALYZER.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Raw file, data analysis, show, per fid, per symbol, summary
