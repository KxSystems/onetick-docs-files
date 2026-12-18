---
name: THROW
kind: event_processor
category: Filter
source: ep_guide/EP/THROW.htm
---

# THROW

**Type:** Filter

**Description:** Propagates error or throws an exception (depending on **SCOPE** parameter) when condition provided by **WHERE** parameter evaluates to true.

Python class name: Throw

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **WHERE** (Boolean expression)

                       A[logical expression](_reference/LogicalExpressions.md).

- **SCOPE** (enumerated type)

Specifies the scope of error. Possible scopes are:

 - **QUERY** - Throw an exception when the condition evaluates to true.
 - **SYMBOL** - Propagate error with corresponding error code and error message parameters when the condition evaluates to true.

- **MESSAGE** (string)

Specifies error message that will be used.

- **ERROR_CODE** (numeric)

Specifies the error code that will be used.
 When SCOPE=SYMBOL, values from interval [1 , 500] indicate warnings and values from interval [1500,2000] indicate errors. Note that tick propagation will not stop when a tick matches the WHERE condition and a warning code (error code from [1, 500]) is used, otherwise no ticks will be propagated after the first tick that matches WHERE condition.
 When SCOPE=QUERY, tick propagation will always stop on the first tick that matches the WHERE condition.

- **TREAT_MESSAGE_AS_PER_TICK_EXPR** (Boolean)

If set to true, the error message is evaluated for each tick that meets the WHERE clause condition. Thus, a SQL-like message can be provided such as 'The exchange is equal to EXCHANGE[-1]'. Here, the EXCHANGE field is taken from the previous tick.
 Default: false

- **THROW_BEFORE_QUERY_EXECUTION** (Boolean)

If set to true, the exception will be thrown before the execution of the query. This option is intended for supplying placeholder queries that must always throw.
 Default: false

**Example:** Discard the ticks that are not from NYSE and process warning:

THROW("NOT(EXCHANGE='N')",SYMBOL,'Tick is not from NYSE',1)

See the THROW example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)

Tags: Tick.Edit, logical, where, edit, filter, screen, timestamp, start, end, symbol
