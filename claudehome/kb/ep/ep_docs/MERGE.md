---
name: MERGE
kind: event_processor
category: Union
source: ep_guide/EP/MERGE.htm
---

# MERGE

**Type:** Union

**Description:** Merges ticks from multiple input streams into a single output stream ordered by the timestamp. Different tick types can mix freely. The merged time series will have additional fields identifying which input time series the output tick belongs to, namely TICK_TYPE, SYMBOL_NAME (which can optionally be separated into two fields: SYMBOL_NAME and DB_NAME, with the former carrying a pure symbol name and the latter carrying the database name), or (optionally) SYMBOL_INDEX.

Python class name: Merge

**Input:** Multiple time series of ticks.

**Output:** A single, merged time series of ticks.

**Parameters:**

- **ADD_SYMBOL_INDEX** (Boolean)

If set to TRUE, this event processor adds a field SYMBOL_INDEX to each tick, with a numeric index corresponding to the symbol the tick is for.
 Default: FALSE

- **SEPARATE_DB_NAME** (Boolean)

If set to TRUE, the security name of the input time series is separated into a pure symbol name and the database name parts are propagated in the SYMBOL_NAME and DB_NAME fields, respectively. Otherwise, the full symbol name is propagated in a single field called SYMBOL_NAME.
 Default: FALSE

- **ADDED_FIELD_NAME_SUFFIX** (string)

The suffix to add to the names of additional fields (that is, SYMBOL_NAME, TICK_TYPE, DB_NAME, or SYMBOL_INDEX). This facilitates having MERGE nodes feed other MERGE nodes.

- **IDENTIFY_INPUT_TS** (Boolean)

If set to FALSE, the fields SYMBOL_NAME, DB_NAME, and TICK_TYPE are not appended to the output ticks. 
 If set to TRUE, the fields SYMBOL_NAME, DB_NAME, and TICK_TYPE are appended to the output ticks, to identify the time series to which a given merged tick belongs. The exception is the case when MERGE EP is applied to a single symbol, with a single tick type, and SYMBOL_NAME or/and TICK_TYPE field is present in the input ticks. In such case, the input ticks are propagated unchanged. 
 If set to IF_NO_CONFLICT, the values of fields SYMBOL_NAME and DB_NAME are propagated from the input ticks if SYMBOL_NAME field is present in the input ticks, otherwise these fields are appended to the output ticks. Also, if set to IF_NO_CONFLICT,  the values of field TICK_TYPE are propagated from the input ticks if TICK_TYPE field is present in the input ticks; otherwise this field is not appended to the output ticks (unless ALWAYS_ADD_TICK_TYPE_FLAG is set to TRUE).
 Default: TRUE

- **ALWAYS_ADD_TICK_TYPE_FLAG** (Boolean)

By default, when MERGE EP is applied to a single symbol, with a single tick type, and IDENTIFY_INPUT_TS parameter is set to TRUE, while SYMBOL_NAME field is present in the input ticks, and TICK_TYPE field is not present in the input ticks, the output ticks do not have TICK_TYPE field. When ALWAYS_ADD_TICK_TYPE_FLAG EP parameter is set to TRUE,  TICK_TYPE field is appended to the output ticks, carrying the value of the tick type at the MERGE EP, for the above-mentioned scenario. When IDENTIFY_INPUT_TS is set to IF_NO_CONFLICT and TICK_TYPE field is not present in the input ticks, setting this parameter to TRUE causes TICK_TYPE to be appended to the output ticks.
 Default: FALSE

- **STABILIZE_SCHEMA** (Boolean)

If set to TRUE, any fields that were present on any tick in the input time series will be present in the ticks of the output time series. New fields will be added to the output tick at the point they are first seen in the input time series. If any field already present in the input is not present on a given input tick, its type will be determined by the widest encountered type under that field name.
 Incompatible types (for example, int and string) under the same field name will result in an exception.

 Numeric fields are compatible with each other with the following priority : integers < real numbers < time types
 When a time type is present with another type, the output field will be msec.
 Default: FALSE

- **REQUIRE_OUTPUT_SORTED_BY_TIME** (Boolean)

If set to TRUE, MERGE requires its input time series to be ordered by timestamp and produces a single output stream ordered by the timestamp.
 If set to FALSE, MERGE does not require its inputs to be time-ordered and does not sort the merged data by time: the ticks of each input are propagated as a contiguous run and the output is not ordered by timestamp across symbols.
 Default: TRUE

Input ticks do not need to have the same structure—they are allowed to have different fields.

Block Processing

MERGE accepts and produces tick blocks. When REQUIRE_OUTPUT_SORTED_BY_TIME is set to TRUE (the default), it instead processes blocks as individual ticks, so that block processing does not continue past this EP, in each of the following cases:

- the EP has more than one input and the **PERF.ENABLE_TICK_BLOCK_SUPPORT_FOR_MULTI_INPUT_EPS** configuration parameter is not set to true;
- STABILIZE_SCHEMA is set to TRUE;
- the query uses dynamic symbol discovery.

When REQUIRE_OUTPUT_SORTED_BY_TIME is set to FALSE, MERGE accepts and produces blocks regardless of the above, propagating the blocks of each input in the order they arrive. See [Tick Blocks](_reference/TickBlocks.md).

**Examples:** Merges ticks for all securities in the input list into a single timestamp-sorted output stream. When tick type is set to TRD+QTE, it will merge trades and quotes into the same stream.

MERGE ()

See the merge_trades_and_quotes example in UNION_EXAMPLES.otq.

[Unions](_reference/Unions.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tick.Edit, merge, combine, series, gaps, fill, composite, multiple streams
