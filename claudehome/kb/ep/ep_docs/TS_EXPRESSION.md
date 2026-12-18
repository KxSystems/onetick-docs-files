---
name: TS_EXPRESSION
kind: event_processor
category: Other
source: ep_guide/EP/TS_EXPRESSION.htm
---

# TS_EXPRESSION

**Type:** Other

**Description:** Evaluates a numeric expression on ticks of multiple time series. 

It requires the input time series to have associated names. In graph queries, you can accomplished this by assigning a source name to each input of the **TS_EXPRESSION** event processor. In chain queries, using a tick type of the form <db_name1>::<tick_type1>+<db_name2>::<tick_type2> (for example, TAQ::TRD+NYSE_OB::OB) will result in the input time series of TS_EXPRESSION to be named as <tick_type1> and <tick_type2>.

The input expression gets evaluated as soon as a tick from each input time series is available, after which those ticks are dropped. Hence, input time series must have an equal number of ticks. Output ticks have the timestamp of the tick that arrived right before the output value was evaluated.

Python class name: TsExpression

**Input:** N time series of ticks, where N is greater than or equal to 1.

**Output:** A time series of ticks having a single numeric field containing the output value.

**Parameters:**

- **EXPRESSION** (numeric expression)

An expression built with Boolean operators AND, OR, and NOT. Accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Attribute names are represented without quotes, are case-sensitive, have to be present in the input time series, and must be prefixed by the name of the input time series to which they belong. String literals must be wrapped by single or double quotes.

In addition, **EXPRESSION** accepts functions power, sqrt, log, log10, exp, etc. (see [Catalog of Built-in functions](_reference/BuiltIn.md) for more details).

Attributes of preceding (those already arrived) ticks can also be involved in computations, in which case the attribute name is followed by a negative integer index in square brackets specifying how far to look back (for example, TRD.PRICE[-1] or TRD.SIZE[-3]).

- **OUTPUT_FIELD_NAME** (string)

The name of the output field.
 Default: VALUE

**Examples:** See TS_EXPRESSION_example in TS_EXPRESSION_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: algo, analytic, expression, evaluation, algorithm, formula
