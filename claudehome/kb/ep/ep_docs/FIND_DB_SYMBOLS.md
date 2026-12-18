---
name: FIND_DB_SYMBOLS
kind: event_processor
category: Other
source: ep_guide/EP/FIND_DB_SYMBOLS.htm
---

# FIND_DB_SYMBOLS

**Type:** Other

**Description:** Takes all of the archives that fall into the query range and produces a union of all their symbols. Since the symbols' information is kept per database and databases can cover more than one day, some symbols that are not loaded for the query range may be retrieved. It also optionally translates the symbols into a user-specified symbology and propagates those that match a specified name pattern as a tick with a single field: SYMBOL_NAME.

If symbol name translation is performed, symbol names in native database symbology can optionally be propagated as another tick field: ORIGINAL_SYMBOL_NAME, in which case symbols with missing translations are also propagated. Symbol name translation is performed as of the query symbol date and requires the reference database to be configured.

The name of the database to query is extracted from the input symbol. For example, if an input symbol is TAQ::, the symbols from the TAQ database will be returned.

Parameter PATTERN can contain special characters **%** (matches any number of characters) and **_** (matches any character). For example, pattern I_M% will return any symbol beginning with I and has M as its third letter.

If parameter DISCARD_ON_MATCH is set to true, the names that do not match the pattern will be propagated.

The timestamps of the ticks created by FIND_DB_SYMBOLS are set to the start time of the query.

This event processor must be an input node of the graph, since it generates ticks.

Python class name: FindDbSymbols

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **PATTERN** (string)

The pattern for symbol selection. It can contain special characters **%** (matches any number of characters) and **_** (matches any character). To avoid this special interpretation of characters **%** and **_**,the **\** character must be added in front of them. Note that if symbol name translation is required, translated rather than original symbol names are checked to match the name pattern. 
 Default: %

- **IGNORE_CASE_IN_PATTERN** (Boolean)

If set to true, the pattern for the symbol selection is applied in the case-insensitive way.
 Default: false

- **SYMBOLOGY** (string)

The destination symbology for a symbol name translation, the latter being performed, if destination symbology is not empty and is different from that of the queried database.
 Default: empty

- **SHOW_ORIGINAL_SYMBOLS** (Boolean)

Switches original symbol name propagation as a tick field after symbol name translation is performed. Note that if this parameter is set to true, database symbols with missing translations are also propagated.
 Default: false

- **TICK_TYPE** (string)

If specified, only symbols that have ticks for this tick type will be returned. You can specify only a single tick type represented as an allowed string, for example "SYM".
 Default: empty

- **SHOW_TICK_TYPE** (Boolean)

Adds a TICK_TYPE field to output ticks with corresponding tick type values. Every symbol will be output as many times as it has associated tick types, which means that those ticks for the fixed symbol will differ only by tick type values.
 Default: false

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **CEP_METHOD** (string)

The method to be used for extracting database symbols in CEP mode. Possible non-empty values are:

 - **USE_DB**: symbols will be extracted from the database with intervals specified by the POLL_FREQUENCY parameter, and new symbols will be output.
 - **USE_CEP_ADAPTER**: CEP adapter will be used to retrieve and propagate the symbols with every heartbeat. Note: symbols, that only have image ticks, will not be discovered unless use_image_ticks_in_symbol_discovery=true in rawdb CEP module's feed section.

 Default: None, the EP will work the same way as for historical queries, i.e. will query the database for symbols once.
- **POLL_FREQUENCY** (integer)

Specifies the time interval in minutes to check the database for new symbols. This parameter can be specified only if CEP_METHOD is set to USE_DB. The minimum value is 1 minute.
 Default: 1

- **SYMBOLS_TO_RETURN** (string)

Indicates whether all symbols must be returned or only those which are in the query time range. Possible values are:

 - **ALL_IN_DB**: All symbols are returned.
 - **WITH_TICKS_IN_QUERY_RANGE**: Only the symbols which have ticks in the query time range are returned. This option is allowed only when CEP_METHOD is set to USE_CEP_ADAPTER.

 Default: **ALL_IN_DB**
- **PREPEND_DB_NAME** (Boolean)

Specifies whether to prepend the database name to the symbol name.
 Default: true

**Examples:**

Find all NYSE symbols in a Refinitiv database:

FIND_DB_SYMBOLS("%.N")

This is often used in an .otq file for "eval(<otq>, params)" statements when binding symbols.

See the STAGE_123_DB_CHAIN example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: DB, symbol aggregation, metadata, start time, end time, group, symbols
