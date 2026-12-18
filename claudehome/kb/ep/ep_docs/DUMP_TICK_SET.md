---
name: DUMP_TICK_SET
kind: event_processor
category: Other
source: ep_guide/EP/DUMP_TICK_SET.htm
---

# DUMP_TICK_SET

**Type:** Other

**Description:** Propagates all ticks from a given tick set upon the arrival of each input tick (the input tick itself doesn't get propagated). TIMESTAMPs of all propagated ticks are equal to the input tick's TIMESTAMP.

Python class name: DumpTickSet

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **TICK_SET** (string)

Specifies the [tick set](_reference/StateVariables.md) name, whose ticks are propagated, upon receiving each input tick.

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

The suffix to add to the name of the additional field (i.e., DELIMITER). This facilitates having DUMP_TICK_SET nodes feed other DUMP_TICK_SET nodes.
 **Default:** empty

- **PROPAGATE_INPUT_TICKS** (Boolean)

If true propagates input ticks.
 **Default:** false

- **WHEN_TO_DUMP** (enumerated)

This parameter specifies the policy for propagating tick set's content:

 - **FIRST_TICK**

Propagate content only after first tick.

 - **EVERY_TICK**

For every input tick propagates content of the list.

 - **BEFORE_TICK**

Propagates before input ticks, content will be propagated even if there are no input ticks.

Default: EVERY_TICK

**Examples:**

DUMP_TICK_SET(TICK_SET="STATE::S1",DELIMITER=TICK_AT_END)

See DUMP_TICK_SET examples in TICK_SETS_AND_LISTS.otq.

[State variables](_reference/StateVariables.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, state variables, time series, timestamp
