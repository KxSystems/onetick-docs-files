---
name: INSERT_TICK
kind: event_processor
category: Other
source: ep_guide/EP/INSERT_TICK.htm
---

# INSERT_TICK

**Type:** Other

**Description:** Generates an output series based on the field values of the input series.

Python class name: InsertTick

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **FIELDS** (comma-separated list of output fields defined as expressions)

If not is not specified, EP will produce 0 initialized tick or ticks (depending on the NUM_TICKS_TO_INSERT parameter value) with input tick schema.

If specified, it and must be set in the following form: FIELD_1 [TYPE_1]=EXPR_1,FIELD_2 [TYPE_2]=EXPR_2,…, FIELD_N [TYPE_N]=EXPR_N, where FIELD_1,FIELD_2,…,FIELD_N must be valid field names and can be present in the input time series. The special field name TIMESTAMP can be used to define timestamps of output ticks. Supported types are listed [here](_reference/FieldTypeDeclarations.md). If the type of a field is omitted, it is deduced from the return type of the respective expression. Otherwise, the return type of the respective expression must be castable to the specified one.

EXPR_1,EXPR_2,…,EXPR_N must be numeric or string expressions built with boolean operators AND, OR, and NOT. An expression accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are not quoted, are case sensitive, and have to be present in the input time series. TIMESTAMP can be used to represent the input tick timestamp. String literals must be surrounded by single or double quotes.

In addition, expression accepts the following functions: power, sqrt, log, log10, exp, and others (see [Catalog of Built-in functions](_reference/BuiltIn.md) for details).

Fields of preceding (those that already arrived) ticks can also be used in computations, in which the case field name is followed by a negative integer index in square brackets specifying how far to look back (e.g., TRD.PRICE[-1], TRD.SIZE[-3], etc.).

State variables may also be involved in computations. State variables are those starting with prefix "STATE::" and can have two types: namely, double precision number and string. State variables have a branch scope in queries. The built-in function UNDEFINED (see [Catalog of Built-in functions](_reference/BuiltIn.md)) can be used to test whether or not a state variable with a given name is defined and initialized (for example, UNDEFINED("STATE::BEST_PRICE")).
 See the [UPDATE_FIELD](UPDATE_FIELD.md) event processor for details about how the value of a state variable can be modified.

- **WHERE** (expression)

Specifies a criterion for the selection of ticks whose arrival results in an output tick generation. It can either be an expression of the form above, or empty, in which case each input tick generates an output one.

- **PRESERVE_INPUT_TICKS** (Boolean)

A switch controlling whether input ticks have to be preserved in output time series or not. While the former case results in fields of input ticks to be present in the output time series together with those defined by the FIELDS parameter, the latter case results in only defined fields to be present. If a field of the input time series is defined in the FIELDS parameter, the defined value takes precedence.

- **NUM_TICKS_TO_INSERT** (integer)

Specifies the number of generated output ticks for each input tick that should generate an output.
 Default: 1

- **INSERT_BEFORE** (Boolean)

If true, generated ticks for each input tick will be inserted before that input tick in output time series, otherwise generated ticks will be inserted after input tick.
 Default: true

**Example**: Use this EP to add a tick with Over 1000 value in the FLAG field after each tick which SIZE is bigger than 1000:

INSERT_TICK(FIELDS="FLAG=\"Over 1000\"",WHERE="SIZE>1000")

See the INSERT_TICK example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, enhance, insert, update, fix, modify
