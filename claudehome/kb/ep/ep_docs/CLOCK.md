---
name: CLOCK
kind: event_processor
category: Other
source: ep_guide/EP/CLOCK.htm
---

# CLOCK

**Type:** Other

**Description:** Allows tick propagation scheduling.

Python class name: Clock

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **FIELDS** (string)

A mandatory parameter of the following form: FIELD_1 [TYPE_1]=EXPR_1, FIELD_2 [TYPE_2]=EXPR_1, … ,FIELD_N [TYPE_N]=EXPR_N.
 If field is missing in input tick it will be added, if is present then updated. Supported type specifications for added fields are string (for 64-character string), string[<size>], varstring (a variable-length string), double, long, int, short, byte, msectime and nsectime. If the type specification is omitted, the type will be detected automatically (long, double or string). Time of parameter evaluation is determined by TICK_CALCULATION parameter.

- **ALARM_TIME** (expression)

A mandatory expression that produces a timestamp in milliseconds when the next tick should be propagated. Time of parameter evaluation is determined by TICK_CALCULATION parameter.

- **TICK_CALCULATION** (enumerated)
 Default: _START_TIME

If TICK_CALCULATION=START_TIME FIELDS and ALARM_TIME are evaluated at query start time and if ALARM_TIME is evaluated to non-zero value then tick propagation is scheduled for that time. If TICK_CALCULATION=INPUT_TICK FIELDS and ALARM_TIME are evaluated on every input tick and if ALARM_TIME is evaluated to non-zero value then tick propagation is scheduled for that time.

 When propagation time is reached a tick is propagated and FIELDS and ALARM_TIME are evaluated again, the routine is repeated until ALARM_TIME is evaluated to zero value.

ALARM_TIME and EXPR_ used above are the [logical expressions](_reference/LogicalExpressions.md)built from input fields. 

**Examples:**

CLOCK("TEST="test"","_START_TIME+5")

Generate a tick after 5 milliseconds after query start time with a single field TEST="test".

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
