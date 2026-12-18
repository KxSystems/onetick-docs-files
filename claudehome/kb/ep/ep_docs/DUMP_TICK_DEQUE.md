---
name: DUMP_TICK_DEQUE
kind: event_processor
category: Other
source: ep_guide/EP/DUMP_TICK_DEQUE.htm
---

# DUMP_TICK_DEQUE

**Type:** Other

**Description:** Propagates all ticks from a given tick list upon the arrival of input tick (the input tick itself doesn't get propagated). Preserves original TIMESTAMPs from tick list, if they fall into query start/end time range, and for ticks before start time and after end time, timestamps are changed to start time and end time correspondingly.

Python class name: DumpTickDeque

**Input:** A time series of ticks (EP expects only one input tick).

**Output:** A time series of ticks.

**Parameters:**

- **TICK_DEQUE** (string)

Specifies the [tick deque](_reference/StateVariables.md) name, whose ticks are propagated, upon receiving each input tick.

- **DELIMITER** (enumerated)

This parameter specifies the policy for adding the delimiter field. Possible options are:

 - **NONE**

No additional field is added to propagated ticks.

 - **TICK_AT_END**

An extra tick is created after the last tick. Also, an additional column is added to output ticks. The extra tick has values of all fields set to the defaults (0,NaN,""), except the delimiter field, which is set to "D." All other ticks have this field's value set to empty string.

 - **FLAG_AT_END**

The delimiter field is appended to each output tick. The field's value is empty for all ticks except the last one, which is "D."

 -

The name of the additional field is "DELIMITER"+NAME_SUFFIX, where NAME_SUFFIX is specified by the ADDED_FIELD_NAME_SUFFIX parameter.

Default: NONE

- **ADDED_FIELD_NAME_SUFFIX** (string)

The suffix to add to the name of the additional field (i.e., DELIMITER).
 **Default:** empty

- **PROPAGATE_INPUT_TICKS** (Boolean)

If true propagates input ticks.
 **Default:** false

- **WHEN_TO_DUMP** (enumerated)

This parameter specifies the policy for propagating tick list's content:

 - **FIRST_TICK**

Propagate content only after first tick.

 - **BEFORE_TICK**

Propagates before input ticks, content will be propagated even if there are no input ticks.

Default: FIRST_TICK

**Examples:**

DUMP_TICK_DEQUE(TICK_DEQUE="STATE::S1",DELIMITER=TICK_AT_END)

See the DUMP_TICK_DEQUE examples in TICK_SETS_AND_LISTS.otq.

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, state variables, time series, timestamp
