---
name: DECLARE_STATE_VARIABLES
kind: event_processor
category: Other
source: ep_guide/EP/DECLARE_STATE_VARIABLES.htm
---

# DECLARE_STATE_VARIABLES

**Type:** Other

**Description:** Declares a set of [state variables](_reference/StateVariables.md) by specifying their scope, types and (optionally) initial values. This event processor (EP) is transparent to the input time series. What is important is its placement on the graph, which determines the scope of declared state variables.

Python class name: DeclareStateVariables

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **SCOPE** (enumerated type)

Specifies the scope of the declared variables. Possible scopes are:

 - **BRANCH** - A branch-scope state variable is visible to all event processors of the branch its declarator EP belongs to (a branch is a maximal long chain of EPs, each node of which has at most 1 source and at most 1 sink).
 - **ALL_INPUTS** - An all-inputs-scope state variable is visible to all event processors of the input subgraph of its declarator EP (input subgraph of a particular node is the subset of nodes directly or indirectly feeding it).
 - **ALL_OUTPUTS** - An all-outputs-scope state variable is visible to all event processors of the output subgraph of its declarator EP (output subgraph of a particular node is the subset of nodes directly or indirectly fed by it).
 - **QUERY** - A query scope state variable is visible to all event processors of the graph.
 - **CROSS_SYMBOL** - A cross-symbol scope state variable is visible to all event processors across all unbound symbols. Cross-symbol scope state variables cannot be modified after initialization.

Note that QUERY and CROSS_SYMBOL scope variables can be declared anywhere in the input subgraph of (that is, on any path feeding) an EP with multiple bound symbols and/or tick types. While such bindings result in the respective input subgraphs to be replicated per bound symbol/tick type, replicas of the same **DECLARE_STATE_VARIABLES** EP are not considered to be duplicate declarations of the variables listed. Rather, they all refer to the same list of declared variables. The only exception for QUERY scope variables is that they can't be declared in the source subgraph of an explicit **PRESORT** EP with bound symbols, as long as those symbols are  processed utilizing multiple cores.

Meanwhile, QUERY and CROSS_SYMBOL scope variables cannot be declared in the input subgraph of an EP of the following kinds:

 - the local boundary EP of a cross-server query — the node at which the query is split between the local and a remote tick server
 - an EP marked to be processed locally on the client

Each of these nodes causes its input subgraph to be relocated — sent to another server, executed on the client — so a variable declared there would no longer exist as a single instance shared by the whole query or by all symbols.

Non-materialized views (or, strictly speaking, queries in the base OTQ of a non-materialized view) also can declare QUERY and CROSS_SYMBOL scope variables. Such variables, however, are not visible to the EPs of the main query. Instead, they are shared only in between instances of the same query inside the base request group. Logically that means that they are per-tick-type.

- **VARIABLES** (string)
-

A list of declarations, separated by ";", each declaration being of the form

<TYPE_1> <VARIABLE_1> [=<INITIAL_VALUE_1], <VARIABLE_2> [=<INITIAL_VALUE_2]; <TYPE_2> <VARIABLE_3> [=<INITIAL_VALUE_3], … <VARIABLE_N> [=<INITIAL_VALUE_N].

<TYPE> can be one of int, long, double, decimal and string, standing for 32-bit integer, 64-bit integer, double-precision floating point, 128 bit base 10 floating point type and character string built-in types, respectively, or it can specify a user-defined custom type name(see [User defined types](_reference/StateVariables.md)). String type state variables can hold character strings of arbitrary length. For custom types, the full type name including the package name should be specified.

<INITIAL_VALUE_1> is a constant expression or an OTQ query evaluation as in [EP Parameters](_reference/EventProcessorParameters.md). Constant expressions are built from boolean operators (AND, OR, NOT), relationship operators (<, <=, >, >=, =, !=), and arithmetic operators (+, -, *, /, and + also serves as string concatenation operator) according to the usual rules for precedence, with parentheses available to resolve ambiguities. Alongside constant numeric and (both single and double-quoted) string literals, it is possible to use OneTick functions like **MIN, MAX, MOD, DIV** (see the catalog of built-in functions for the full list).

You can also use pseudo-fields such as _SYMBOL_NAME, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

For declaring **TICK_SET**s the following syntax should be used:

TICK_SET SET_1("INSERTION_POLICY","KEY_FIELD_1,KEY_FIELD_2,....KEY_FIELD_N")[= eval("file.otq|THIS[::myquery]")]

Where possible values for INSERTION_POLICY are OLDEST_TICK, which specifies not to overwrite ticks with the same keys, LATEST_TICK, which makes the last inserted tick overwrite the one with the same keys (if existing), and THROW_ON_DUPLICATE, which throws an exception if a tick with the same keys already exists.

KEY_FIELD_1,KEY_FIELD_2,....KEY_FIELD_N are key field names for **TICK_SET**.

Initial values for tick sets can specify the OTQ query (via the eval expression), which will be executed to initialize the tick set.

Tick sets can also be declared via the **TICK_SET_UNORDERED** declarator:

TICK_SET_UNORDERED SET_1("INSERTION_POLICY",MAX_DISTINCT_KEYS,"KEY_FIELD_1,KEY_FIELD_2,....KEY_FIELD_N")[= eval("file.otq|THIS[::myquery]")]

Where the only additional parameter MAX_DISTINCT_KEYS is the maximum expected size of the set; or -1, if the number of ticks is not known.

The other parameters are the same as in **TICK_SET**.

In unordered tick sets, the ticks are not ordered internally. As a result, when iterating over the ticks of an unordered set, no particular order should be expected. Unordered tick sets are usable in all EPs or built-in functions wherever tick sets can be used, except unordered tick sets can not be iterated backwards. For large number of ticks, when MAX_DISTINCT_KEYS is set accurately, unordered tick sets are expected to be faster than ordered tick sets.

**TICK_LIST**s are declared in the following way:

TICK_LIST TLIST=eval("file.otq|THIS[::myquery]")

- **INIT_TICK_UPDATE_POLICY** (enumerated type)

Specifies policy for updating declared state variables on initialization ticks. Possible policies are:

 - **NEVER** - Declared state variables are not updated on initialization ticks.
 - **ALWAYS** - State variables are updated on initialization ticks and after init stage are not reset.
 - **RESET_AFTER_INIT** - State variables are updated on initialization ticks and the values are reset after init stage.

In evals for initializing tick containers, _PROCESS_ON_CLIENT special parameter can be used to execute an eval in the client process from the query that is executing on the server.

**Examples:**

DECLARE_STATE_VARIABLES (SCOPE=BRANCH,VARIABLES="int V1,V2; double V3")

DECLARE_STATE_VARIABLES (SCOPE=BRANCH,VARIABLES="int V1,V2; TICK_SET S1("LATEST_TICK","PRICE,SIZE"),S2("LATEST_TICK","PRICE,SIZE")=eval(load_ticks.otq); TICK_LIST TLIST=eval(load_ticks.otq)")

DECLARE_STATE_VARIABLES (SCOPE=BRANCH,VARIABLES="TICK_SET_UNORDERED S1("OLDEST_TICK",100,"PRICE,SIZE")=eval(load_ticks.otq)")

DECLARE_STATE_VARIABLES (SCOPE=QUERY,VARIABLES="double V1=SQRT(2); int V2=(1+1!=2); string V3="Current symbol: "+_SYMBOL_NAME");

DECLARE_STATE_VARIABLES (SCOPE=BRANCH,VARIABLES="TICK_SET S("OLDEST_TICK","PRICE,SIZE")=eval('helper.otq::read_from_odbc','SYMBOL_NAME=_SYMBOL_NAME,_PROCESS_ON_CLIENT=true')")

[State variables](_reference/StateVariables.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, scope, state variables, type, values, initial, branch, query, node
