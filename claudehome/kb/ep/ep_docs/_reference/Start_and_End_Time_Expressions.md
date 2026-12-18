---
name: Start_and_End_Time_Expressions
kind: reference
category: Guide
source: ep_guide/EP/Start_and_End_Time_Expressions.htm
---

# Start_and_End_Time_Expressions

﻿

Start and end time expressions are expressions built from boolean operators (AND, OR, NOT), relationship operators (<, <=, >, >=, =, !=) and arithmetic operators (+, -, *, /, + also serves as string concatenation operator) according to the usual rules for precedence, with parentheses available to resolve ambiguities. Start/end timestamps should be expressed in milliseconds.

It is possible to use [date/time functions](BuiltIn.md) when building start and end time expressions (see the [Catalog of Built-in Functions](BuiltIn.md)).

The following special attributes can be used:

- **_START_TIME**

The query start time; the start time for a query for a given day, when the apply times daily flag is set.

- **_END_TIME**

The query end time; the end time for query for a given day, when the apply times daily flag is set.

**NOTE:** Attributes **_SYMBOL_NAME** and **_SYMBOL_PARAM.<param_name>** are not supported.

**Example:**

(GET_TIME_USEC()/1000+30*1000)

[Catalog of built-in functions](BuiltIn.md)

[Event Processor parameters](EventProcessorParameters.md)

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)
