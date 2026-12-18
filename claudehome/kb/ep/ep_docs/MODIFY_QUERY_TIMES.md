---
name: MODIFY_QUERY_TIMES
kind: event_processor
category: Guide
source: ep_guide/EP/MODIFY_QUERY_TIMES.htm
---

# MODIFY_QUERY_TIMES

**Type**: Other

**Description**: Allows overriding a query's start and end times for a particular branch of the query. The start and end times set in this EP applies to all its source EPs, all the way to the inputs of the graph or until another MODIFY_QUERY_TIMES EP.

Python class name: ModifyQueryTimes

**Input**: A time series of ticks

**Output**: A time series of ticks

**Parameters**:

- **START_TIME** (expression)

The start time to override for source EPs, in milliseconds.
 Default: Start time for this EP

- **END_TIME** (expression)

The end time to override for source EPs, in milliseconds.
 Default: End time for this EP

- **OUTPUT_TIMESTAMP** (expression)

An expression that produces an output timestamp for each tick. If it is not specified, the output tick timestamps are calculated by the following expression: _START_TIME+TIMESTAMP-START_TIME_EXPR, where **START_TIME_EXPR** is an expression specified in the **START_TIME** parameter.
 Default: empty

- **PROPAGATE_HEARTBEATS** (Boolean)

Controls heartbeat propagation, if FALSE, **MODIFY_QUERY_TIMES** drops heartbeats.
 Default: TRUE

All of the expressions above are built from Boolean operators (AND, OR, NOT), relationship operators (<, <=, >, >=, =, !=), and arithmetic operators (+, -, *, /, +, also serve as string concatenation operators) according to the usual rules of precedence, with parentheses being available to resolve ambiguities. Along with constant numeric and string literals (both single and double-quoted), it is also possible to use OneTick functions like MIN, MAX, MOD, DIV, and so forth (see the [Catalog of built-in functions](_reference/BuiltIn.md) for the full list).

For the **OUTPUT_TIMESTAMP** parameter, [state variables](_reference/StateVariables.md) and fields of current and preceding ticks (those that already arrived) can also be involved in computations. In the latter case, field names are followed by a negative index in square brackets, specifying how far to look (e.g., PRICE[-1], SIZE[-3], PRICE[2] etc.).

[Pseudo-fields](_reference/Pseudo-fields.md), such as TIMESTAMP, _START_TIME, and _END_TIME, can also be used for all of expressions.

**Examples:** Shift start and time for one hour.

```
MODIFY_QUERY_TIMES(START_TIME="_START_TIME+3600*1000",END_TIME="_END_TIME+3600*1000")MODIFY_QUERY_TIMES(START_TIME="_START_TIME+3600*1000",OUTPUT_TIMESTAMP=TIMESTAMP)
```

See the examples modify_query_times1 and modify_query_times2 in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series, modify, timestamp, START_TIME, END_TIME
