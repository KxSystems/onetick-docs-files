---
name: MULTISTAGE_QUERIES
kind: event_processor
category: Guide
source: ep_guide/EP/MULTISTAGE_QUERIES.htm
---

# MULTISTAGE_QUERIES

Table of contents

Introduction

Multistage chain queries

Multistage graph queries

Eval statement

Real-time symbol list changes

Passing symbol specs to the queries

Specifying symbol parameters via queries

Specifying symbol parameters via API

Specifying symbol parameters via GUI

# Introduction

In OneTick, you can construct queries that consist of sub-queries, where each sub-query except the very last produces a list of symbols to use in the next sub-query. For example, it is possible to create a query that returns the number of ticks for every option for each stock that is a part of the specified index. For such a query, an input symbol would be the name of the index, the first sub-query would return the names of all stocks for this symbol, the second sub-query would return the names of all options for each stock name returned by the first sub-query, and the final sub-query would return the number of ticks for every option name returned by the second sub-query. In OneTick, such sub-queries are called stages and the complete query is called a multi-stage query.

Stage 1 queries are queries that generate symbol lists. This can be as simple as reading a CSV file or as complex as looking at databases to calculate symbol lists and the _SYMBOL_PARAMs to be associated with each symbol (see below). Stage-2 queries are queries that analyze the actual data per symbol.

Each stage of the multi-stage query, except the very last, must return a field called SYMBOL_NAME or only one field that will be assumed to be a SYMBOL_NAME but the name of this field must be the same for all ticks in that stage. The values in this field would be symbol names to use in the next stage. The values in all the other fields in the ticks produced by each of these stages are used in the next stage as parameters associated with the symbol. The values of these parameters can be accessed in SQL-like expressions (which are used in ADD_FIELD, UPDATE_FIELD, WHERE_CLAUSE, etc.) by referring to them as _SYMBOL_PARAM.<field name>. Fields _PARAM_START_TIME/_PARAM_START_TIME_NANOS and _PARAM_END_TIME/_PARAM_END_TIME_NANOS have special meaning, and their values are treated as a start and end time, respectively, expressed as milliseconds/nanoseconds since 01/01/1970 GMT, for the symbol represented by the value in SYMBOL_NAME field. If field _PARAM_SYMBOL_DATE is present, its value is used as a symbol date for the symbol represented by the value in SYMBOL_NAME field. The format of _PARAM_SYMBOL_DATE is YYYYMMDD. The time of the day associated with a given symbol date is 00:00:00 GMT. you can use the _PARAM_SYMBOL_TIME symbol parameter to specify a different time within a day for a given symbol date. If present, it must be in the YYYYMMDDhhmmss format.

# Multistage chain queries

In multistage chain queries, the stages are separated by the [QUERY_SYMBOLS EP](QUERY_SYMBOLS.md).

See the example in MULTISTAGE_CHAIN_QUERY.otq.

# Multistage graph queries

In multistage graph queries, the graph for any stage invokes the graph for the previous stage using an eval statement.

See the graph_stage3 example in MULTISTAGE_GRAPH_QUERY.otq

# Eval statement

The [eval statement](_reference/EvalStatements.md) is used in multistage graph queries to compute the bound or non-bound list of the symbols to query,

# _ALL_SYMBOLS_ placeholder

Sometimes an [eval statement](_reference/EvalStatements.md) is as simple as to just return every symbol in a certain database. Instead of such an eval, one can simply use a special symbol specifier, having the _ALL_SYMBOLS_ placeholder as its pure symbol name part, e.g. TAQ::_ALL_SYMBOLS_. Such a special symbol will be replaced by the list of symbols present in the queried database (TAQ, in the example) during the query interval.

Like a regular symbol, the placeholder may also be specified without a database prefix, as plain _ALL_SYMBOLS_. In that case the database is taken from the query's bound tick types when they name a single database (e.g. a tick type bound as TAQ::TRD), and from the default database otherwise, and the expanded symbol names carry no database prefix.

The placeholder may also be qualified with a symbology, e.g. SYMB::DB::_ALL_SYMBOLS_ or SYMB::::_ALL_SYMBOLS_ without a database.

# Real-time symbol list changes

Supported types of real-time symbol list changes are symbol additions, deletions, and changes to symbol parameters.

Real-time symbol list changes are currently supported only for multistage queries that satisfy the following requirements:

1. The last stage of the query must be using CEP mode.
2. The last stage of the query must obtain the list of bound/non-bound symbols using the eval statement, which includes the parameter _CONTINUOUS set to true, as shown in the example below:

eval("generate_orders.otq::generate_orders","_CONTEvalStatements.htmUS='true',_OUTPUT_DBS='DB1',FILE='order_flow1.txt' ")

If the last stage of the query does not explicitly specify the database name via tick type specifications in the form <db_name>::<tick_type>, the above-mentioned eval statement must also include the parameter _OUTPUT_DBS that provides a comma-separated list of the databases of the symbols that are expected to be produced by the evaluated query. This is necessary because the previous stage would typically run in CEP mode and the symbols it will return are not known.

3. Currently, real-time symbol list changes are not supported both for bound and non-bound symbols at the same time. Meanwhile, they are supported for more than one list of bound symbols in a query.

Note: use of parameter _CONTINUOUS=true does not affect whether the query invoked via eval is a CEP or a historical query. Historical queries can also be used as initial stages of dynamic symbol discovery.

Note: the query, invoked via eval must reside on the client side, when eval statement is for non-bound symbols, and on the server side, when eval statement is for bound symbols. Taking into account, that a server may easily fetch OTQs from its client, as well as that a client may easily refer to an OTQ on the server, this is more about a convention, rather than a restriction.

Note: real-time bound symbol list changes are currently supported only for PRESORT and MERGE event processors. Such queries cannot utilize stitching: start time has either to be NOW() or in the future.

1. Eval used to obtain the list of bound/non-bound symbols must return fields SYMBOL_NAME, SUBSCRIPTION_ID, and ACTION. Possible values of action are 'A' for the symbol add, 'D' for the symbol delete, and 'M' for modification of symbol parameters. Each add action must have its unique SUBSCRIPTION_ID. Corresponding modifications and the deletion must use the same SUBSCRIPTION_ID.
2. Subscription IDs are treated on per symbol list basis. That is, real-time symbol list changes, carrying the same subscription ID, may arrive for more, than one list of bound symbols, without interfering with each other.
3. Databases of dynamically discovered symbols must not be virtual if the last stage of the query is executing on remote server and the virtual database is client-side.
4. EPs in the last stage of the query must access symbol parameters that are expected to change while the query is running via the _SYMBOL_PARAM_VARIABLE.<parameter name>.
5. A dynamically discovered symbol may have associated symbols/EP parameters. Associated symbol lists of dynamically discovered symbols, however, are not themselves allowed to change in real-time.

See the passthrough_for_dynamic_symbol_list and merge_for_dynamic_symbol_list examples in dynamic_symbol_list.otq.

# Passing symbol specs to the queries

While regular parameters (those that begin with a dollar sign) apply to every symbol in the query, there are times when the query may need different values of some parameters for each symbol being queried. Multi-stage queries and the various query APIs allow you to specify per-symbol parameters that can be referenced in the query. These are called "symbol parameters".

## Specifying symbol parameters via queries

To create symbol parameters in a multi-stage query, the Stage 1 query should just create columns in addition to the required SYMBOL_NAME column. The symbol parameters can then be referred to in the query using the syntax _SYMBOL_PARAM.<Stage 1 column name>. All symbol parameters accessed using this syntax are treated as constant strings, so if the column contains a number, you will need to convert it using the [ATOL()](_reference/BuiltIn.md) or [ATOF()](_reference/BuiltIn.md) built-in functions, alternatively ([GET_ORIG_SYM_PARAM_VAL()](_reference/BuiltIn.md)) built-in function can be used to get original value for the symbol parameter.

Symbol parameters, which names begin with an underscore, are reserved for OneTick. The following OneTick symbol parameters are defined:

- _PARAM_START_TIME: Overrides the query start time for this symbol. The value is the number of milliseconds since 1970-01-01 00:00 GMT.
- _PARAM_END_TIME: Overrides the query end time for this symbol. The value is the number of milliseconds since 1970-01-01 00:00 GMT. If _PARAM_START_TIME is also specified then the value must be greater than or equal to the value in _PARAM_START_TIME.
- _PARAM_START_TIME_NANOS: Overrides the query start time for this symbol. The value  is the number of nanoseconds since 1970-01-01 00:00 GMT. This option overrides _PARAM_START_TIME if it is specified.
- _PARAM_END_TIME_NANOS: Overrides the query end time for this symbol. The value is the number of nanoseconds since 1970-01-01 00:00 GMT. If _PARAM_START_TIME_NANOS is also specified then the value must be greater than or equal to the value in _PARAM_START_TIME_NANOS. This option overrides _PARAM_END_TIME, if it is specified.
- _PARAM_SYMBOL_DATE: It is an integer in the format YYYYMMDD.
- _PARAM_SYMBOL_TIME: Overrides the symbol date for this symbol with higher time granularity. It is an integer in the format YYYYMMDDhhmmss. Only one of _PARAM_SYMBOL_DATE and _PARAM_SYMBOL_TIME can be specified for a given symbol.

## Specifying symbol parameters via API

To specify symbol parameters via API, you would pass the list of symbols and the parameters for each symbol using the omd.onetick.OtqQuery.set_symbol_specs(symbols) instead of the usual omd.onetick.OtqQuery.set_symbols(symbols). A SymbolSpec consists of a symbol passed in on the constructor and a set of parameters added using the omd.onetick.SymbolSpec.add_parameter( string name, string value ) API call.

Users of the omd.onetick.ChainQueryGroup API, should use the set_symbols() function instead of the set_symbol_names().

## Specifying symbol parameters via GUI

To specify symbol parameters using the GUI, click on the column with the heading **<Click to add new parameter>** in the symbol picker dialog:

The dialog window will allow you to name the column (that is, the symbol parameter). Continue doing this for all of your symbol parameters. Then, once you fill in a symbol, you will be able to fill in the values for all of the parameters by entering the values in the proper cell of the grid.

# Execute in the client process from the server

In case if during server-side execution (see also **DB hint for processing host** query property) an eval query need to be executed on the client (e.g. it may read ticks from some client-side data source), then _PROCESS_ON_CLIENT parameter can be used (as in example below).

```
eval("helper.otq::read_from_odbc","SYMBOL_NAME=_SYMBOL_NAME,_PROCESS_ON_CLIENT=true")
```

_PROCESS_ON_CLIENT can be used both in multistage evals and in evals for initializing tick container state variables.
