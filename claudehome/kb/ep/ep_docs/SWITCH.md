---
name: SWITCH
kind: event_processor
category: Guide
source: ep_guide/EP/SWITCH.htm
---

# SWITCH

**Type**: Other

**Description**: Dispatches each input tick to the corresponding output as specified by the SWITCH expression value.

Python class name: SwitchEp

**Input**: A time series of ticks.

**Output**: A single or multiple time series of ticks depending on count of EP outputs (EP outputs are determined by CASES and DEFAULT_OUTPUT parameters).

**Parameters**:

- **SWITCH** (expression)

Specifies SWITCH expression, which is evaluated on each tick, and output is chosen according to that value.

- **CASES** (string)

Specifies mapping of values to output names in the following format:

<LIST_OF_VALUES_1>:<OUTPUT_1>;. . .;<LIST_OF_VALUES_n>:<OUTPUT_n>

<LIST_OF_VALUES> is a comma-separated list of values or ranges. Ranges are specified in [RANGE_START,RANGE_END] format (see examples below). RANGE_START and RANGE_END are included in the range. Values (including RANGE_START and RANGE_END) are provided as constant expressions built from boolean operators (AND, OR, NOT), relationship operators (<, <=, >, >=, =, !=), and arithmetic operators (+, -, *, /, and + also serves as string concatenation operator) according to the usual rules for precedence, with parentheses available to resolve ambiguities. Alongside constant numeric and (both single and double-quoted) string literals, it is possible to use OneTick functions like MIN, MAX, MOD, DIV (see the [catalog of built-in functions](_reference/BuiltIn.md) for the full list).

You can also use pseudo-fields such as _SYMBOL_NAME, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

<OUTPUT> is a name of the output.

- **DEFAULT_OUTPUT** (string)

Specifies the name of the default output. If the value of SWITCH expression doesn't match to any values specified in **CASES** parameter, tick is propagated to the default output.
 Default: empty

**Examples:**

SWITCH(SWITCH=SIZE,CASES="100,[1100,1500]:OUT1;200:OUT1",DEFAULT_OUTPUT=DEF_OUT)

SWITCH(SWITCH=SIZE,CASES="[ATOL(_SYMBOL_PARAM.RANGE_START),800]:OUT1",DEFAULT_OUTPUT=OUT2)

See SWITCH examples in SWITCH_EP.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series
