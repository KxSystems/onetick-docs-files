---
name: StateVariables
kind: reference
category: Guide
source: ep_guide/EP/StateVariables.htm
---

# StateVariables

Table of contents

[Introduction](StateVariables.md)

[Scope](StateVariables.md)

[Type and initial value](StateVariables.md)

[Tick sets](StateVariables.md)

[User defined types](StateVariables.md)

[Built-in types](StateVariables.md)

[Tick lists and tick deques](StateVariables.md)

[Dynamic tick](StateVariables.md)

[Usage](StateVariables.md)

# Introduction

A state variable is a variable of a particular [type](StateVariables.md) used to keep and share a value of that type (state) between several event processors within the graph. The group of event processors which can access/modify a particular state variable is determined by the [scope](StateVariables.md) of the latter. Scope, type and initial values of state variables are specified by the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) event processor (EP). State variables can be [accessed/modified](StateVariables.md) both by a subset of built-in OneTick EPs and any user-defined event processor (UDF).

# Scope

The subset of event processors within a graph to which a particular state variable is visible is determined by its scope. Scopes are specified by the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) EP. Possible scopes are:

- **BRANCH** - A branch-scope state variable is visible to all event processors of the branch its declarator EP belongs to (a branch is a maximal long chain of EPs, each node of which has at most 1 source and at most 1 sink).
- **ALL_INPUTS** - An all-inputs-scope state variable is visible to all event processors of the input subgraph of its declarator EP (input subgraph of a particular node is the subset of nodes directly or indirectly feeding it).
- **ALL_OUTPUTS** - An all-outputs-scope state variable is visible to all event processors of the output subgraph of its declarator EP (output subgraph of a particular node is the subset of nodes directly or indirectly fed by it).
- **QUERY** - A query scope state variable is visible to all event processors of the graph.
- **CROSS_SYMBOL** - A cross-symbol scope state variable is visible to all event processors across all unbound symbols. Cross-symbol scope state variables cannot be modified after initialization.

QUERY and CROSS_SYMBOL scope variables cannot be declared anywhere in the input subgraph of an EP that causes that subgraph to be relocated or replicated: the local boundary EP of a cross-server query, an EP marked to be processed locally on the client, or any EP with multiple bound symbols or tick types. See [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) for details.

For the sake of backward compatibility, state variables are allowed not to be declared anywhere. Undeclared state variables were previously allowed to have branch-scope only. Together with explicit support of wider scopes, undeclared state variables are allowed to also have wider scopes, which are implicitly assigned by analyzing their usage throughout the graph, as described below. Suppose two EPs use the same state variable and suppose there exists a directed path from one of these EPs to another. Implicit scope assignment procedure will then consider these EPs to belong to the same scope. Spreading this property throughout the graph as much as it is possible will result in partitioning of EPs, using the same state variable, into groups. Each of the resulting groups is then treated as a separate scope.

A graph cannot have both declared and undeclared state variables and implicit and explicit scopes cannot be mixed, which holds true throughout a hierarchy of nested queries as well.

State variables are not visible across a particular graph and its subgraphs/nested graphs: neither variables of the graph are visible to subgraphs, nor vice versa, unless they are explicitly declared to be shared. It is allowed in nested graphs to refer to a state variable in its parent graph using the following syntax: **NAME_IN_OUTER_QUERY[=NAME_IN_NESTED_QUERY]** (both names are without SATE:: prefix). If the variable is declared in a nested query with the same name as the outer query, then **NAME_IN_NESTED_QUERY** can be omitted. Shared state variables must have a QUERY scope in a nested graph, and the declaration in an outer graph must be visible to at least one of the EPs from a nested graph.

# Type and initial value

Types and initial values of state variables can be explicitly specified by the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) EP. Possible primitive types are **int, long, double,** **decimal** (128 bit base 10 floating point type) and **string**, for non primitive types see below. Optional initial values can be specified as constant expressions of the same type as that of the variable. For sake of backward compatibility, types of undeclared state variables are deduced by analyzing their usage in built-in EPs. Whenever an undeclared state variable is used recursively (e.g., set STATE::TOTAL_VOLUME to STATE::TOTAL_VOLUME+SIZE on each tick) so that type deduction becomes impossible, the built-in function UNDEFINED can serve the purpose of a recursion base, both to assign an initial value (set STATE::TOTAL_VOLUME to 0) and deduce the type (STATE::TOTAL_VOLUME has the type of its initial value 0, i.e., integer type). For a declared variable, the UNDEFINED function returns false. Among nodes using a particular state variable, the one with the UNDEFINED function must be the first to receive ticks. State variable types can be deduced only by analyzing their usage in built-in EPs.

# Tick sets

A special type of state variables are tick sets. They allow having some set of ticks with unique values of given fields (also referred to as key fields). There are 2 types of tick sets: TICK_SET and TICK_SET_UNORDERED. For large number of ticks, when the order is not relevant, TICK_SET_UNORDERED is recommended for a better performance. Both can be declared using the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) EP. The iteration over a TICK_SET produces ticks in accordance with the values of its key fields, in the ascending order of those values.

Ticks can be inserted into sets by using the [UPDATE_TICK_SETS](../UPDATE_TICK_SETS.md) EP. For accessing ticks from a set, [FIND](BuiltIn.md) and [FIND_BY_NAMED_KEYS](BuiltIn.md) built-in functions can be used. Values of fields from a tick set (except key fields) can be changed using [UPDATE_FIELD](../UPDATE_FIELD.md) and [UPDATE_FIELDS](../UPDATE_FIELDS.md) EPs. [CLEAR_TICK_SET](BuiltIn.md) and [ERASE_FROM_TICK_SET](BuiltIn.md) functions can be used to delete ticks from a tick set. There is a TICK_SET_TICK special variable type for accessing fields of ticks from a tick set, this is useful when iterating over tick set ticks in [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md) EP. Note that TICK_SET_UNORDERED does not support iteration in backward direction.

Note that currently ticks are also implemented as [Built-in user defined type](StateVariables.md), so beside having tick set as a special type, we can declare/use tick sets also like TICK_LIST or TICK_DEQUE types.

# User defined types

It is possible to create user defined types, and use that types in state variables. UD types can be created by using one_market_data/one_tick/script/generate_udf.pl script and compiling generated sources into some library, then library can be loaded by specifying UDF_DLLS parameter in OneTick main configuration file (see the OneTick Installation And Administration Guide). User-defined types can be declared using the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) EP. If object of a user defined type needs to be passed to some UD function, which doesn't return value, [EXECUTE_EXPRESSIONS](../EXECUTE_EXPRESSIONS.md) or [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md) EPs can be used to call such functions.

## Built-in types

There are some built-in types:

### Tick lists, tick sets and tick deques

Both tick lists and tick deques allow storing group of ticks preserving original tick order, [tick sets](StateVariables.md) can also be used as user defined type. They can be declared using the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) EP and can be initialized by an eval expression. [DUMP_TICK_LIST](../DUMP_TICK_LIST.md) EP can be used to dump content of a tick list. There are TICK_LIST_TICK and TICK_DEQUE_TICK special types for accessing fields of ticks from correspondingly a tick list and tick deque, they can be used to iterate over ticks in [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md) EP.

TICK_SET/TICK_SET_UNORDERED have the following methods, that can be called in EXECUTE_EXPRESSIONS/PER_TICK_SCRIPT EPs (see Example 5b in [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md) doc on how to declare a TICK_SET in script)

- **CLEAR()** - clears all ticks from the tick set.
- **ITERATOR(TICK_SET_TICK iterator)** - Initializes tick object that points to the first tick in the list.
- **GET_SIZE()** - returns number of ticks in TICK_SET.
- **INSERT(tick object)** - Inserts given tick to the tick set.

Note that when declaring TICK_SET in PER_TICK_SCRIPT EP, we need to pass string arguments correspondingly specifying insertion policy and comma separated list of key fields. For TICK_SET_UNORDERED insertion policy, expected size and list of key fields need to be passed.

TICK_LIST has the following methods, that can be called in PER_TICK_SCRIPT/EXECUTE_EXPRESSIONS EPs:

- **CLEAR()** - clears all ticks from tick list.
- **ERASE(TICK_LIST_TICK iterator)** - Erases given tick from the list.
- **ITERATOR(TICK_LIST_TICK iterator)** - Initializes tick object that points to the first tick in the list.
- **GET_SIZE()** - returns number of ticks in TICK_LIST.
- **PUSH_BACK(tick object)** - Adds given tick to the tick list.

TICK_DEQUE has following methods, that can be called in PER_TICK_SCRIPT/EXECUTE_EXPRESSIONS EPs.

- **GET_SIZE()** - returns number of ticks in TICK_DEQUE.
- **CLEAR()** - clears all ticks from tick list.
- **POP_BACK()** - Removes the last tick.
- **POP_FRONT()** - Removes the first tick.
- **PUSH_BACK(tick object)** - Adds given tick to the tick list.
- **GET_TICK(long index,tick object)** - Returns tick by index.

 TICK_LIST_TICK, TICK_SET_TICK and TICK_DEQUE_TICK special types have the following methods:

- **NEXT()** - Moves to the next tick in the container.
- **PREV()** - Moves to the previous tick in the container.
- **IS_END()** - Checks if current tick points to the entry following the last element. If true tick can not be accessed.
- **IS_VALID()** - Checks if current tick is valid. If false tick can not be accessed. For example can be used to iterate over a container using PREV method.
- **COPY(destination tick)** - Makes passed object to point on the same tick (passed object must be of the same type).
- **GET_TIMESTAMP()** - Returns timestamp of the tick.
- **GET_LONG_VALUE(string field_name)** / **SET_LONG_VALUE(string field_name,long value)** - Methods for accessing fields of long type.
- **GET_DOUBLE_VALUE(string field_name)** / **SET_DOUBLE_VALUE(string field_name,double value)** - Methods for accessing fields of double type.
- **GET_DECIMAL_VALUE(string field_name)** / **SET_DECIMAL_VALUE(string field_name,decimal value)** - Methods for accessing fields of decimal type.
- **GET_STRING_VALUE(string field_name)** / **SET_STRING_VALUE(string field_name,string value)** - Methods for accessing fields of string type.
- **GET_DATETIME_VALUE(string field_name)** / **SET_DATETIME_VALUE(string field_name,string value)** - Methods for accessing fields of datetime type.

### Dynamic tick

DYNAMIC_TICK allows dynamically add and modify tick fields. They can be inserted into TICK_LIST, TICK_SET or TICK_SET_UNORDERED. It has the following methods:

- **ADD_FIELD(string field_name, string field_type, initial value)** - Adds a new field and initializes with given value.
- **COPY_FIELDS(tick object, string field_names)** - Copies fields from the tick. The first argument represents a tick object from which values are copied, and the second argument is a comma-separated list of tick field names. Note that fields not listed in the second argument of the function will be removed from DYNAMIC_TICK.
- **GET_LONG_VALUE(string field_name)** / **SET_LONG_VALUE(string field_name,long value)** - Methods for accessing fields of long type.
- **GET_DOUBLE_VALUE(string field_name)** / **SET_DOUBLE_VALUE(string field_name,double value)** - Methods for accessing fields of double type.
- **GET_DECIMAL_VALUE(string field_name)** / **SET_DECIMAL_VALUE(string field_name,decimal value)** - Methods for accessing fields of decimal type.
- **GET_STRING_VALUE(string field_name)** / **SET_STRING_VALUE(string field_name,string value)** - Methods for accessing fields of string type.
- **GET_DATETIME_VALUE(string field_name)** / **SET_DATETIME_VALUE(string field_name,datetime value)** - Methods for accessing fields of datetime type.

# Usage

State variables can be accessed/modified both by a subset of built-in EPs and any UDF. Built-in EPs used to assign a value to a state variable are [UPDATE_FIELD](../UPDATE_FIELD.md) and [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md). Values of state variables can be used as parts of expressions in EPs like [WHERE_CLAUSE](../WHERE_CLAUSE.md), [ADD_FIELD](../ADD_FIELD.md), [UPDATE_FIELD](../UPDATE_FIELD.md), etc., as well as in [aggregations](Aggregations.md) to determine the bucket end. In built-in EPs, state variables are prefixed by STATE:: to distinguish them from ordinary and special purpose attributes. An exception is the [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) EP. In UDFs, state variables are accessed/modified through the OneTick client API (for details please refer to the OneTick Developer's Guide), STATE:: prefix being needless. Every UDF has an optional parameter, STATE_VARIABLES, which is a comma-separated list of names of all state variables used by that UDF and serves the purpose of visualizing on the graph an otherwise hidden usage of state variables by a particular UDF.

See the examples of state variables in STATE_VARIABLE_EXAMPLES.otq.
