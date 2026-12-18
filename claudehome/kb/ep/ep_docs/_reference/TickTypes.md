---
name: TickTypes
kind: reference
category: Guide
source: ep_guide/EP/TickTypes.htm
---

# TickTypes

## Introduction

Each leg of the query needs to have an assigned tick type for identifying the time series that it will be reading (see [Bound and Unbound Symbols](Bound_Unbound_Symbols.md)). To specify the tick type for a node (i.e., to bind the tick type to a node) using the OneTick GUI, the "Tick type" field of the node should be used.

## Tick Type format

Tick type has the following format

[DB_NAME::]<TICK_TYPE>

DB_NAME is optional and specifies the database name. Note that the database name can also be set in the symbol specification, and when DB_NAME is specified in both tick type and symbol specifications the database name in the tick type specification takes precedence.

## Logical expressions

Tick types can be constructed by [logical expressions](LogicalExpressions.md). 

Note that **_SYMBOL_NAME** and **_SYMBOL_PARAM** are allowed to be used in expressions only for external symbols.

The following are examples of using expressions in tick types:

```
expr("TAQ::TRD"),expr(_SYMBOL_PARAM.TICK_TYPE)
```

## Eval expressions

Tick types can be calculated also by [eval expressions](EvalStatements.md); i.e., tick types can be taken from results of some OTQ query. Called query should result only one tick. If query result contains more than one fields, field name containing tick type should be specified.

The following are examples of using eval in tick types:

eval(eval_tick_type.otq).TICK_TYPE,

## Multiple bound tick types

In the OneTick GUI multiple bound tick types are specified by concatenating them with the '+' sign, like TRD+QTE. If the expression is used in the tick type specification, there cannot be multiple bound tick types.
