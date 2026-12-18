---
name: TICK_GENERATOR
kind: event_processor
category: Other
source: ep_guide/EP/TICK_GENERATOR.htm
---

# TICK_GENERATOR

**Type:** Other

**Description:** A data source EP that generates a time series of ticks constructing a tick for each bucket interval using specified field names, field types, and constant expressions to compute their values.

Python class name: TickGenerator

**Input:** None

**Output:** A time series of ticks, one output tick for each bucket interval.

**Parameters:**

- **BUCKET_INTERVAL** (double or NEVER)

Determines the length (seconds) of each time interval. The EP generates a tick (or multiple ticks, depending on value of parameter NUM_TICKS_PER_TIMESTAMP) for each time interval beginning at the start time of the query. Note that the length of the last interval can be shorter if **_END_TIME - _START_TIME** is not divisible by the **BUCKET_INTERVAL**. If **0** is specified, the whole query time is treated as one interval. If **NEVER** is specified, no ticks will be generated. **NEVER** can be used to comment out some part of the graph query.
 Note that if start time of the query is equal to its end time it will be treated as an interval.
 Default: NEVER

- **BUCKET_INTERVAL_UNITS** (enum)

Specifies the units for the size of the bucket interval.
 The units can be either SECONDS, DAYS, or MONTHS.
 Default: SECONDS

- **BUCKET_TIME** (enum)

The possible values BUCKET_START and BUCKET_END cause generated ticks to have their timestamp set to the start time or end time of the interval for which they are generated, respectively.
 Default: BUCKET_END

- **NUM_TICKS_PER_TIMESTAMP** (int)

The number of ticks to generate for every value of timestamp.
 Default: 1

- **FIELDS** (string)

A mandatory parameter in the following form: FIELD_1 [TYPE_1]=CONST_EXPR_1, FIELD_2 [TYPE_2]=CONST_EXPR_1, … ,FIELD_N [TYPE_N]=CONST_EXPR_1.
 The name of the new field is "identifier." Supported types are listed [here](_reference/FieldTypeDeclarations.md). If the type specification is omitted, the type will be detected automatically (long, double, decimal or string).

CONST_EXPR_ used above are[logiical expressions.](_reference/LogicalExpressions.md)

- **GENERATE_TICK_BLOCKS** (boolean)

If set to TRUE, the generated ticks are propagated as tick blocks (see [TickBlocks.htm](_reference/TickBlocks.md) for the description of tick blocks and their processing) instead of one by one, including when fields of varstring type are generated. This takes precedence over the decision that the query would otherwise make for the graph, so the blocks are produced even where block processing is not enabled for the query as a whole.
 Default: FALSE

**Examples:**

TICK_GENERATOR(BUCKET_INTERVAL = "1.5", BUCKET_TIME = BUCKET_START, FIELDS="INT int = 10, SYMBOL_STRING string = _SYMBOL_NAME, STRING5 string[5] = \"TRD\", DOUBLE double = POWER(1.24, 3), BYTE byte = DIV(450, 4), SHORT short = MOD(86,14), END_TIME msectime = _END_TIME")

See the examples in TICK_GENERATOR.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
