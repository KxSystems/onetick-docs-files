---
name: PREPEND_INITIAL_STATE
kind: event_processor
category: Transformer
source: ep_guide/EP/PREPEND_INITIAL_STATE.htm
---

# PREPEND_INITIAL_STATE

**Type:** Transformer

**Description:** Based on a specified set of fields (referred below as state key fields), this EP outputs the latest tick before the start time for each unique combination of values of those fields, followed by the unchanged input time series. In other words, this EP produces a stateful time series at the start time of the query, followed by the time series itself.

While searching for all unique combinations of values of state key fields, this EP inspects ticks from the start time back into the past, until one of the following occurs:

1. A group of ticks that represent the current state of a time series (state ticks) are found. The EP stops at the last tick from this group going backwards. State ticks are identified as follows:

 - If the value of STATE_TICK_INDICATOR_FIELD_NAME parameter is not empty, then the value of STATE_TICK_INDICATOR_FIELD_VALUE parameter is used to identify state ticks.
 - If a field in the input tick descriptor has a property with name **STATE_TICK_INDICATOR**, then the value of that property will serve as a marker for state ticks. That is, a tick is considered as a state tick if and only if the above mentioned field in it has the value of **STATE_TICK_INDICATOR** property. At most one field can have **STATE_TICK_INDICATOR** property. If none has, but a field with name **TICK_STATUS** is present in the input tick descriptor, then value **16** of it will serve as a marker for state ticks.

 - Which method, if both are applicable, is actually used is controlled by PRIORITY_FOR_CONFLICTING_VALUES parameter.

2. A tick that indicated that the state is empty is found. Empty state ticks are identified as follows:

 - If the value of EMPTY_STATE_INDICATOR_FIELD_NAME parameter is not empty, then the value of EMPTY_STATE_INDICATOR_FIELD_VALUE parameter is used to identify empty state ticks.
 - If a field in the input tick descriptor has a property with name **EMPTY_STATE_INDICATOR**, then the value of that property will serve as a marker for empty state ticks. That is, a tick is considered as an empty state tick if and only if the above mentioned field in it has the value of **EMPTY_STATE_INDICATOR** property. At most one field can have **EMPTY_STATE_INDICATOR** property. If none has, but a field with name **TICK_STATUS** is present in the input tick descriptor, then value **31** of it will serve as a marker for empty state ticks.

 - Which method, if both are applicable, is actually used is controlled by PRIORITY_FOR_CONFLICTING_VALUES parameter.

3. The EP goes back MAX_GO_BACK_SECONDS. In this case, an exception is thrown because the initial state of the time series was not found.

It is often undesirable to make ticks that represent the current state of a time series visible. Besides making the analysis of a time series more complex, visible state ticks can get out of sync with the time series after some filter is applied. For this reason, PREPEND_INITIAL_STATE EP, by default, relies on a special value (16) of the TICK_STATUS field to recognize state ticks. When a filter is applied to a time series, state ticks represented this way get automatically discarded. This filtering effect would not apply when STACK_TICK_INDICATOR_FIELD_NAME and STATE_TICK_INDICATOR_FIELD_VALUE parameters are set to be different from their defaults or when STATE_TICK_INDICATOR field property is set appropriately for a certain field in the input tick descriptor.

Also, it is usually desirable to make a tick that signals an empty state of a time series visible. However, visible ticks can be easily filtered out, which can lead to loss of information about when a time series was reset. For this reason, PREPEND_INITIAL_STATE EP, by default, relies on a special value (31) of the TICK_STATUS field to recognize an empty state of a time series. In addition, a visible tick (TICK_STATUS=0) could follow with a field set to a special value (for example, RECORD_TYPE='Z'), to make the fact of an empty state apparent. An alternative field name and value can be chosen, via EMPTY_STATE_INDICATOR_FIELD_NAME and EMPTY_STATE_INDICATOR_FIELD_VALUE parameters or when EMPTY_STATE_INDICATOR field property is set appropriately for a certain field in the input tick descriptor.

Sometimes the boundary between state ticks and regular ticks in the input time series is explicitly designated via another tick, called a state end tick. In order not to consider such a tick as a regular tick, PREPEND_INITIAL_STATE EP identifies it as follows:

- If the value of STATE_END_TICK_INDICATOR_FIELD_NAME parameter is not empty, then the value of STATE_END_TICK_INDICATOR_FIELD_VALUE parameter is used to identify state end ticks.
- If a field in the input tick descriptor has a property with name **STATE_END_TICK_INDICATOR**, then the value of that property will serve as a marker for state end ticks. That is, a tick is considered as a state end tick if and only if the above mentioned field in it has the value of **STATE_END_TICK_INDICATOR** property. At most one field can have **STATE_END_TICK_****INDICATOR** property. If none has, but a field with name **TICK_STATUS** is present in the input tick descriptor, then value 28 of it will serve as a marker for empty state ticks.
- Which method, if both are applicable, is actually used is controlled by PRIORITY_FOR_CONFLICTING_VALUES parameter.

A tick may indicate a deletion from the state for the respective combination of the values of state key fields. Deletion tick are identified as follows:

- If the value of DELETE_STATE_KEY_INDICATOR_FIELD_NAME parameter is not empty, then the value ofDELETE_STATE_KEY_INDICATOR_FIELD_VALUE parameter is used to identify state end ticks.
- If a field in the input tick descriptor has a property with name **DELETE_STATE_KEY_INDICATOR**, then the value of that property will serve as a marker for deletion ticks. That is, if the above mentioned field in a tick has the value of **DELETE_STATE_KEY_INDICATOR** property, then such a tick will indicate a deletion from the mapping for the respective combination of the values of state key fields. At most one field can have **DELETE_STATE_KEY_INDICATOR** property.
- Which method, if both are applicable, is actually used is controlled by PRIORITY_FOR_CONFLICTING_VALUES parameter.

Sometimes a group of consecutive ticks needs to be treated as an atomic group. To designate such an atomic group, a pair of auxiliary ticks is used: atomic group begin tick and atomic group end tick. As these ticks are not part of the state, PREPEND_INITIAL_STATE EP needs to identify them. Atomic group begin ticks are identified as follows:

- If the value of ATOMIC_GROUP_BEGIN_INDICATOR_FIELD_NAME parameter is not empty, then the value of ATOMIC_GROUP_BEGIN_INDICATOR_FIELD_VALUE parameter is used to identify atomic group begin ticks.
- If a field in the input tick descriptor has a property with name **ATOMIC_GROUP_BEGIN_INDICATOR**, then the value of that property will serve as a marker for atomic group begin ticks. That is, a tick is considered as an atomic group begin tick if and only if the above mentioned field in it has the value of **ATOMIC_GROUP_BEGIN_INDICATOR** property. At most one field can have **ATOMIC_GROUP_BEGIN_INDICATOR** property. If none has, but a field with name **TICK_STATUS** is present in the input tick descriptor, then value 32 of it will serve as a marker for atomic group begin ticks.
- Which method, if both are applicable, is actually used is controlled by PRIORITY_FOR_CONFLICTING_VALUES parameter.

Atomic group end ticks are identified as follows:

- If the value of ATOMIC_GROUP_END_INDICATOR_FIELD_NAME parameter is not empty, then the value of ATOMIC_GROUP_END_INDICATOR_FIELD_VALUE parameter is used to identify atomic group end ticks.
- If a field in the input tick descriptor has a property with name **ATOMIC_GROUP_END_INDICATOR**, then the value of that property will serve as a marker for atomic group end ticks. That is, a tick is considered as an atomic group end tick if and only if the above mentioned field in it has the value of **ATOMIC_GROUP_END_INDICATOR** property. At most one field can have **ATOMIC_GROUP_END_INDICATOR** property. If none has, but a field with name **TICK_STATUS** is present in the input tick descriptor, then value 33 of it will serve as a marker for atomic group end ticks.
- Which method, if both are applicable, is actually used is controlled by PRIORITY_FOR_CONFLICTING_VALUES parameter.

Order Book EPs process groups of ticks surrounded by hidden 'group begin'/'group end' ticks atomically. To facilitate the correct handling of the output of this EP in Order Book EPs, an option to create begin/end ticks around the initial state is exposed via the ADD_STATE_BOUNDARY_TICKS parameter.

Python class name: PrependInitialState

**Input:** A time series of ticks.

**Output:** A time series of ticks, starting from the ticks that represent a state of the input time series at the start time and followed by all ticks from the input time series.

**Parameters:**

- **STATE_TICK_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that a tick is a state tick (that is, it belongs to a group of ticks that represent the current state of a time series).
 Default: TICK_STATUS

- **STATE_TICK_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by the STATE_TICK_INDICATOR_FIELD_NAME parameter that indicates that a tick is a state tick.
 Default: 16

- **EMPTY_STATE_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that the state of a time series is empty.
 Default: TICK_STATUS

- **EMPTY_STATE_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by parameter EMPTY_STATE_INDICATOR_FIELD_NAME that indicates that the state of a time series is empty.
 Default: 31

- **MAX_GO_BACK_SECONDS** (integer)

The number of seconds to go back in search of the full state of a time series, which could be an empty state.
 Default: 86400

- **STATE_KEY_FIELD_NAMES** (string)

A comma-separated list of state key fields (that is, fields for which every unique combination of their values has associated state). Default value: automatically discovered state key fields of input time series, associated with its tick descriptor. If an input time series includes the BUY_SELL_FLAG field, this field is added to automatically discovered state key fields. This is done for better integration with order book data, where the BUY_SELL_FLAG is an implicit state key field. If this parameter has a non-empty value and the input tick descriptor also has state keys defined, then which set is actually used is controlled by the value of PRIORITY_FOR_CONFLICTING_VALUES parameter.

- **ADD_STATE_BOUNDARY_TICKS** (Boolean)

If set to true, the initial state of a time series is surrounded by an atomic group begin tick at the start and an atomic group end tick at the end. The TICK_STATUS field must be present in the input ticks, if no other method is used to designate atomic group begin/end ticks.
 Default: false

- **TREAT_MISSING_STATE_AS_EMPTY** (Boolean)

If set to true, consider the initial state of a time series empty if it was not found, even if some ticks were seen when going MAX_GO_BACK_SECONDS back from the start time of the query. If set to false, an exception will be thrown if an initial state of a time series was not found while some ticks were seen when going MAX_GO_BACK_SECONDS back from the start time of the query
 Default: false

- **DELETE_STATE_KEY_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that the state key of a given tick is no longer a part of the state of a time series.

- **DELETE_STATE_KEY_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by the DELETE_STATE_KEY_INDICATOR_FIELD_NAME parameter that indicates that the state key of a given tick is no longer a part of the state of a time series.

- **STATE_END_TICK_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that a tick is a state end tick (that is, marks the end of a group of ticks that represent the current state of a time series).

- **STATE_END_TICK_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by the STATE_END_TICK_INDICATOR_FIELD_NAME parameter that indicates that a tick is a state end tick.

- **STATE_KEY_UPDATE_TIME_FIELD_NAME** (string)
 If not empty, then specifies a field in the input tick descriptor, which is expected to be either of msectime or of nsectime type. If the value of that field in an input tick will be 0, then PREPEND_INITIAL_STATE EP will replace its value by the timestamp of that tick. If empty, but a field with name UPDATE_TIME or DELETED_TIME is present (searched in this order in the input tick descriptor), then the same applies to that field. This logic is used to keep timestamps of ticks, encountered while going backwards to determine the state, as these ticks are propagated using the start time of the query.
 Default: empty.
- **ATOMIC_GROUP_BEGIN_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that a tick is an atomic group begin tick (that is, marks the start of an atomic group of ticks).

- **ATOMIC_GROUP_BEGIN_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by the ATOMIC_GROUP_BEGIN_INDICATOR_FIELD_NAME parameter that indicates that a tick is an atomic group begin tick.

- **ATOMIC_GROUP_END_INDICATOR_FIELD_NAME** (string)

A field that contains an indicator that a tick is an atomic group end tick (that is, marks the end of an atomic group of ticks).

- **ATOMIC_GROUP_END_INDICATOR_FIELD_VALUE** (string or number)

The value of the field specified by the ATOMIC_GROUP_END_INDICATOR_FIELD_NAME parameter that indicates that a tick is an atomic group end tick.

- **PRIORITY_FOR_CONFLICTING_VALUES** (enumeration)
 Used to give a priority to parameters of this EP (if set to EP) or to the input tick descriptor (if set to TICK_DESCRIPTOR) when choosing methods to identify state keys, empty state ticks, state ticks, state end ticks and delete state key ticks.
 Default: EP.

**Examples:** See the prepend_state and snapshot_with_prepended_state examples in prepend_initial_state.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
