---
name: QUERY_SYMBOLS
kind: event_processor
category: Other
source: ep_guide/EP/QUERY_SYMBOLS.htm
---

# QUERY_SYMBOLS

**Type:** Other

**Description:** This event processor takes in ticks which contain a field called SYMBOL_NAME as well and other fields. The portion of the graph after QUERY_SYMBOLS becomes the next query with the symbol names, tick type, and per-symbol parameters obtained from QUERY_SYMBOLS. Symbol names for the second query are the values of SYMBOL_NAME fields in the input ticks.

It can be used with [CSV_FILE_LISTING](CSV_FILE_LISTING.md), to read in symbols for binding to a graph from a file.

This event processor can only be used in chain queries. It cannot be the first or the last event processor in the chain query.

Python class name: QuerySymbols

**Input:** A time series of ticks with SYMBOL_NAME as one of the attributes.

**Output:** N/A - the symbols found in SYMBOL_NAME will be used as the symbol list for the next part of the graph.

**Parameters:**

- **SYMBOL_DATE** (date as YYYYMMDD)

Specifies the symbol date for all the symbols to be passed to the next query. Note, that in GUI, symbol date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).

- **TICK_TYPE**

Specifies the tick type to be passed to the next query.

- **PREV_STAGE_START_DATE** (date as YYMMDD)
 Note, that in GUI, PREV_STAGE_START_DATE must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: 0
- **PREV_STAGE_START_TIME** (time as HHMMSSmmm)
 Note, that in GUI, PREV_STAGE_START_TIME must be specified in accordance with the time input format (a hint is displayed next to this parameter).
 Default: 0
- **PREV_STAGE_END_DATE** (date as YYMMDD)
 Note, that in GUI, PREV_STAGE_END_DATE must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: 0
- **PREV_STAGE_END_TIME** (time as HHMMSSmmm)
 Note, that in GUI, PREV_STAGE_END_TIME must be specified in accordance with the time input format (a hint is displayed next to this parameter).
 Default: 0
- **PREV_STAGE_TIMEZONE**

Start and end time of the query that precedes the QUERY_SYMBOLS event processor.
 Default: Local

**Examples:** Compute the portfolio price with 1 minute buckets for the portfolio files specified as input symbols and symbol date for all the symbols in the portfolio files set to 20050103:

[CSV_FILE_LISTING](CSV_FILE_LISTING.md)()

QUERY_SYMBOLS(20050103)

[PORTFOLIO_PRICE](PORTFOLIO_PRICE.md)(60,false,AS_SEPARATE_BUCKET,BOTH)

 

See the CSV_FILE_LISTING, QUERY_SYMBOLS, and RETURN examples in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, SYMBOL_NAME, ticks, import, fields
