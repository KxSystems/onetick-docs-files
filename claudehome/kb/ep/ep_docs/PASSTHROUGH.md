---
name: PASSTHROUGH
kind: event_processor
category: Transformer
source: ep_guide/EP/PASSTHROUGH.htm
---

# PASSTHROUGH

**Type:** Transformer

**Description:** Propagates some or all fields for ticks without changing their values.

Python class name: Passthrough

**Input** A time series of ticks.

**Output:** A time series of ticks, one for each input tick.

**Parameters:**

- **FIELDS** (string [, string])

A comma-separated list of fields to be extracted from the input ticks and propagated forward. If this value is not set, all fields are propagated.
 Default: empty

- **GO_BACK_TO_FIRST_TICK** (seconds)

This parameter determines how far back to go looking for the latest tick before start_time. If one is found, it is inserted into the output time series with the timestamp set to start_time.
 Default: 0

- **MAX_BACK_TICKS_TO_PREPEND** (integer)

When the GO_BACK_TO_FIRST_TICK interval is specified, this parameter determines the maximum number of the most recent ticks before start_time that will be prepended to the output time series. None of those ticks can have the original timestamp earlier than GO_BACK_TO_FIRST_TICK seconds prior to the start time. These ticks will be inserted into the output time series in the reverse order of their original timestamp. Their timestamp will be changed to start_time.
 Default: 1

- **BACK_TICK_IF_NONE_AT_START_TIME** (Boolean)

If true, the most recent tick before start time, if found within GO_BACK_TO_FIRST_TICK before start time, will be propagated only if the time series has no ticks at exactly start time. MAX_BACK_TICKS_TO_PREPEND must be set to 1, when this parameter is set to true.
 Default: false

- **WHERE_CLAUSE_FOR_BACK_TICKS** (boolean logical expression)

A logical expression (see [LogicalExpressions.htm](_reference/LogicalExpressions.md)) that is computed only for the ticks encountered when a query goes back from the start time, in search of the ticks to prepend. If it returns false, a tick is ignored.
 Default: empty

- **USE_REGEX** (Boolean)

If true, then values in the FIELDS parameter are treated as regular expressions. Notice that regular expressions for field names are treated as if both their prefix and their suffix are .*; that is, the prefix and the suffix match any substring. As a result, the field name XX will match all of aXX, aXXB, and XXb, when USE_REGEX=true. You can have a field name begin from ^ to indicate that the .* prefix does not apply, and you can have a field name end at $ to indicate that the .* suffix does not apply.
 Default: false

- **DROP_FIELDS** (Boolean)

If set to true, the fields listed in the FIELDS parameter will not be propagated. However, the fields that are not listed in the FIELDS parameter will be propagated.
 Default: false

- **CASE_INSENSITIVE** (Boolean)

Specifies whether matching of input tick fields and fields listed in the FIELDS parameter is to be case-insensitive. If this parameter is set to true, then fields listed in the FIELDS parameter, rather than those of the input tick matching them, will be propagated as output tick fields. For performance reasons, case-insensitive field matching must be avoided if the exact field names are known, especially when PASSTHROUGH is an input node.
 Default: false

- **THROW_FOR_MISSING_FIELDS** (Boolean)

If set to true and any field specified in the FIELDS isn't present in the input tick then an exception is thrown.
 Default: true if DROP_FIELDS=false and false if DROP_FIELDS=true.

**Example**: Strips from the input stream of ticks all fields other than **PRICE** and **SIZE.** Looks back up to 5 seconds to find the first tick if one does not exist exactly at the query's start_time.

PASSTHROUGH ("PRICE, SIZE", 5)

Strips from the input stream of ticks all fields other than the ones that start with 'ASK_' prefix.

PASSTHROUGH ("^ASK_.*", 0 , 1 , true)

See the PASSTHROUGH example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
