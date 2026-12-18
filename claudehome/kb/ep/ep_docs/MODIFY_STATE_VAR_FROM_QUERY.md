---
name: MODIFY_STATE_VAR_FROM_QUERY
kind: event_processor
category: Other
source: ep_guide/EP/MODIFY_STATE_VAR_FROM_QUERY.htm
---

# MODIFY_STATE_VAR_FROM_QUERY

**Type:** Other

**Description:** Modifies a [state variable](_reference/StateVariables.md) by assigning it a value that was resulted from a query evaluation. This event processor (EP) is transparent to the input time series.

Python class name: ModifyStateVarFromQuery

**Input:** A time series of ticks

**Output:** A time series of ticks

**Parameters:**

- **VARIABLE** (string)

The name of the state variable to be updated.

- **OTQ_QUERY** (expression)

Specifies the query the results of which will be used to update the state variable.
 The expression should be in the <otq_file_path>::<query_name> format. The query name part is needed if the specified OTQ file contains multiple queries.
 This parameter is reevaluated upon the arrival of each tick, generally resulting in different queries to be executed for different input ticks.

- **SYMBOL_NAME** (expression)

The symbol name, which is used to override the external symbol list of the executed query. This parameter is reevaluated upon the arrival of each tick.
 Default: _SYMBOL_NAME

- **START_TIMESTAMP** (expression)

The start time to override that of the executed query, in milliseconds. This parameter is reevaluated upon the arrival of each tick.
 Default: _START_TIME

- **END_TIMESTAMP** (expression)

The end time to override that of the executed query, in milliseconds. This parameter is reevaluated upon the arrival of each tick.
 Default: _END_TIME

- **OTQ_QUERY_PARAMS** (expression)

A string containing a comma-separated list of <name>=<value> pairs, specifying OTQ parameters of the query to be executed. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **SYMBOL_PARAMS** (expression)

A string containing a comma-separated list of <name>=<value> pairs, specifying symbol parameters of the security, which is used to override an external symbol list of the executed query. This parameter is reevaluated upon the arrival of each tick.
 Default: empty

- **ACTION** (string)

Specifies whether all ticks should be erased before the query results are inserted into the tick set. Possible values are UPDATE and REPLACE.
 For non-tick-sets, you can set the ACTION only to REPLACE; otherwise, an error is thrown.
 Default: REPLACE

- **WHERE** (expression)

Specifies a condition for executing the given query and updating the state variable.
 Default: empty

- **OUTPUT_FIELD_NAME** (string)

Specifies the output field name for [state variables of primitive types](_reference/StateVariables.md), in case if the query result contains multiple fields.
 Default: empty

**Examples:**

MODIFY_STATE_VAR_FROM_QUERY(STATE_VARIABLE="STATE::L1",OTQ_QUERY="\"modifier_query.otq\"",SYMBOL_NAME="\"FULL_DEMO_L1::AA\"")

[State variables](_reference/StateVariables.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, scope, state variables, type, values, initial, branch, query, node
