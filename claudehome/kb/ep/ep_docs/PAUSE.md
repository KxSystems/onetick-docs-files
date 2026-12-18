---
name: PAUSE
kind: event_processor
category: Filter
source: ep_guide/EP/PAUSE.htm
---

# PAUSE

**Type:** Filter

**Description:** Pauses processing of each tick for number of milliseconds specified via DELAY expression.

Python class name: Pause

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- **DELAY** (numeric expression)

Specifies the number of milliseconds for pausing.

You can use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

In addition, PAUSE accepts the functions power, sqrt, log, log10, and exp (see [Catalog of Built-in functions](_reference/BuiltIn.md) for details). Fields of preceding ticks (those having already arrived) can also be involved in computations, in which case the field name is followed by a negative integer index in square brackets specifying how far to look back (for example, PRICE[-1], SIZE[-3], and so forth.).

State variables may as well be involved in computations. State variables are those starting with the prefix "STATE::" and can have two types, namely a double precision number and string. State variables have a branch scope in queries. The built-in function UNDEFINED (see [Catalog of Built-in functions](_reference/BuiltIn.md)) can be used to test whether a state variable with a given name is defined and initialized or not (for example, UNDEFINED("STATE::BEST_PRICE")). See the [UPDATE_FIELD](UPDATE_FIELD.md) event processor for details about how the value of a state variable can be modified.

- **BUSY_WAITING** (Boolean)

If "true" delay is done via busy loop (consuming CPU time).

Default: false

- **WHERE** (Boolean)

Takes a logical expression that conforms with the format described in [LogicalExpressions](_reference/LogicalExpressions.md).

If the logical expression resolves as TRUE for the tick, PAUSE EP takes effect according to its configuration.
 The default value is empty, which is equivalent to TRUE.

See the PAUSE example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, pause, milliseconds, halt, break, stop
