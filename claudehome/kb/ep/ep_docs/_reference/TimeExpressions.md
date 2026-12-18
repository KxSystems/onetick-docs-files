---
name: TimeExpressions
kind: reference
category: Guide
source: ep_guide/EP/TimeExpressions.htm
---

# TimeExpressions

Time expressions are [logical expressions](LogicalExpressions.md) that do not depend on tick fields, state variables symbol names, or symbol parameters. The result of time expressions is interpreted as number of milliseconds since 1970/01/01 GMT.

For example: TODAY("EST5EDT") + 11 * 60 * 60 * 1000 corresponds to 11:00 today, New York time.

The NOW() built-in function has special meaning in CEP queries. When used in a query start time expression it tells the processor not to look back to the historical database. Currently, it can be used only alone to have this special meaning.

Time expressions are currently supported in SQL, tickdb_query, and text_reporter.

Time expressions can also be used when defining query start and end times in the OneTick GUI. Expressions can be defined in the **Start Expression** and **End Expression** text boxes, which can be found in the Source Data Time Parameters panel of the main GUI window.

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)
