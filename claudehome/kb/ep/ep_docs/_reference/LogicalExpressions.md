---
name: LogicalExpressions
kind: reference
category: Guide
source: ep_guide/EP/LogicalExpressions.htm
---

# LogicalExpressions

A logical expression may have:

- the Boolean operators (AND, OR, NOT)
- the arithmetic operators (+, -, *, /, + (+ also serves as string concatenation operator)) according to the usual rules for precedence, with parentheses available to resolve ambiguities
- comparison operators (<, <=, >, >=, =, !=)
- constant numeric and both single and double-quoted string literals
- LIKE and ILIKE clauses that supports wildcard characters % and _
- [OneTick functions](BuiltIn.md) (for example, **MIN, MAX, MOD, DIV**, etc.)
- [OneTick Filter EPs](Filters.md) (for example, **TIME_FILTER**, **VALUE_COMPARE**, etc). The parameters of the filter EPs would be passed as comma-separated <parameter name>=<parameter value> pairs; for example,
 VALUE_COMPARE(FIELD=SIZE, VALUE=400, RELATIONSHIP_TO_CONST=EQ, DISCARD_ON_MATCH=FALSE). Additional example is where_clause_with_filters.otq

When writing logical expressions for event processors, there are sources for values that can be used in the expression:

- **Constants in the expression**.
- **Fields on the current tick**: These are not quoted, are case sensitive, and the field must be present on the tick.
- **Fields on previous ticks that entered this EP**: These are referred to by their column name followed by a negative index. For example, PRICE[-1] refers to the PRICE field on the previous tick. If the EP has not seen that many ticks (for example, this is the first tick and we are referring to PRICE[-1]) then the default value will be used. The default is NAN() for double fields, 0 for int, long or msectime fields, and '' (the empty string) for string fields. Any constant expression, resulting in a negative integer value can serve as an index.
- **Fields on succeeding ticks that haven't entered this EP yet**: These are referred to by their column name followed by a positive index. For example, PRICE[1] refers to the PRICE field on the next tick. If the EP will not see that many ticks (for example, this is the last tick and we are referring to PRICE[1]) then the default value will be used. The default is NAN() for double fields, 0 for int, long or msectime fields, and '' (the empty string) for string fields. Any constant expression, resulting in a positive integer value can serve as an index. Positive indexes are supported only in [ADD_FIELDS](../ADD_FIELDS.md) and [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md) EPs.
- **State variables**: These are fields that are not associated with a tick but have been defined using the [DECLARE_STATE_VARIABLES EP](../DECLARE_STATE_VARIABLES.md). These can be accessed using a prefix of STATE:: before the variable name. For example, if the LAST_PRICE had been defined using DECLARE_STATE_VARIABLES (SCOPE=BRANCH,VARIABLES="double LAST_PRICE"), then you could refer to STATE::LAST_PRICE in a logical expression.
- **Built-in functions**: [Built-in functions](BuiltIn.md) can be called and the results can be used in a logical expression. For example, FLOOR( PRICE ). See [Catalog of built-in functions](BuiltIn.md) for the full list.
- **Pseudo-columns**: OneTick defines several pseudo-columns that can be treated as if they were columns of every tick. The reserved names/prefixes for these fields are:

 - **_SYMBOL_NAME** - The current symbol name.
 - **_SYMBOL_PARAM.<column name>** - If Stage 1 query produces columns in addition to the required SYMBOL_NAME column, the value of the column for a particular symbol is available as a symbol param. For example, if Stage 1 returned columns named SYMBOL_NAME and WEIGHT, then the value of the WEIGHT column is accessible in a logical expression in Stage 2 query as _SYMBOL_PARAM.WEIGHT Instead of using a Stage1 query, symbol parameters can also be set in the GUI by adding the column after the symbol name and populating the value in the GUI. There are API calls to set symbol parameters as well. See also [MULTISTAGE_QUERIES](../MULTISTAGE_QUERIES.md).
 - **_SYMBOL_PARAM_VARIABLE.<column name>** - If Stage 1 query produces columns in addition to the required SYMBOL_NAME column, the value of the column for a particular symbol is available as a symbol param. For example, if Stage 1 returned columns named SYMBOL_NAME and WEIGHT, then the value of the WEIGHT column is accessible in a logical expression in Stage 2 query as _SYMBOL_PARAM_VARIABLE.WEIGHT Instead of using a Stage1 query, symbol parameters can also be set in the GUI by adding the column after the symbol name and populating the value in the GUI. There are API calls to set symbol parameters as well. In multistage CEP queries with dynamic symbol discovery, values symbol parameters can be changed while the query is executing. To access the latest value of a symbol parameter, _SYMBOL_PARAM_VARIABLE.<column name> needs to be used, rather than _SYMBOL_PARAM.<column_name>, because the latter only carries the initial value of a symbol parameter. See also [MULTISTAGE_QUERIES](../MULTISTAGE_QUERIES.md).
 - **_PARENT_SYMBOL_NAME** - Name of the parent (associator) symbol of the current (associated) symbol. Parent or associator symbols are those in multistage queries, that are used to generate symbols for the next stage through special eval() statements with SYMBOL_NAME=_SYMBOL_NAME or SYMBOL_NAME=_SYMBOL_PARAM.<PARAM_NAME> specified (see [Multistage Queries](../MULTISTAGE_QUERIES.md) section).
 - **_PARENT_SYMBOL_PARAM.<column name>** - The value of the specified symbol parameter of the parent (associator) symbol of the current (associated) symbol. Parent or associator symbols are those in multistage queries, that are used to generate symbols for the next stage through special eval() statements with SYMBOL_NAME=_SYMBOL_NAME or SYMBOL_NAME=_SYMBOL_PARAM.<PARAM_NAME> specified (see [Multistage Queries](../MULTISTAGE_QUERIES.md) section).
 - **_START_TIME** - The query start time. If the "Apply times daily" flag is set, then this refers to the start time for a query for a given day. Expressed in msectime type; that is, as milliseconds since 1970/01/01 00:00:00 GMT
 - **_END_TIME** - The query end time. If the "Apply times daily" flag is set, then this refers to the end time for a query for a given day. Expressed in msectime type; that is, as milliseconds since 1970/01/01 00:00:00 GMT
 - **TIMESTAMP** - The value of the tick timestamp. Timestamps of preceding and succeeding ticks that entered this EP can be referred by TIMESTAMP, followed respectively by negative and positive indexes, like TIMESTAMP[-3] and TIMESTAMP[+4]. The case of positive indexes is supported in the ADD_FIELDS EP only. Any constant expression resulting in a non-0 integer value may serve as an index. Default value 0 is used when an index points to a non-existing tick: the EP has not seen that many ticks for the case of a negative index and EP will not see that many ticks for the case of a positive one.
 - **TIMESTAMP_PSEC** - The value of the sub-millisecond portion of the tick timestamp (expressed in picoseconds or PICOS). Sub-millisecond portions of timestamps of preceding and succeeding ticks that entered this EP can be referred by TIMESTAMP_PSEC, followed respectively by negative and positive indexes, like TIMESTAMP_PSEC[ATOL(_SYMBOL_PARAM.INDEX)]. The case of positive indexes is supported in the [ADD_FIELDS EP](../ADD_FIELDS.md) only. Any constant expression resulting in a non-0 integer value may serve as an index. Default value 0 is used when an index points to a non-existing tick: the EP has not seen that many ticks for the case of a negative index and EP will not see that many ticks for the case of a positive one.
 - **_TIMEZONE** - Timezone of the query.
 - **_SYMBOL_TIME** - Symbol date for this symbol expressed in msectime type; that is, as milliseconds since 1970/01/01 00:00:00 GMT
 - **_TOP_LEVEL_SYMBOL_NAME** - Name of the current unbound symbol (the one current replica of the graph is executed if the graph has unbound symbols at all) of the query graph.
 - **_TOP_LEVEL_SYMBOL_PARAM.<column name>** - The value of the specified symbol parameter of the current unbound symbol (the one current replica of the graph is executed, if the graph has unbound symbols at all) of the query graph.
 - **_DBNAME** - The current database name extracted from symbol name and tick type.
 - **_TICK_TYPE** - The current tick type.

**_PARENT_SYMBOL_NAME** and **_PARENT_SYMBOL_PARAM.<column name>** may sometimes be unavailable at nodes, that belong to distributed portions of the graph. Distributed portions are subgraphs, that are cut off from the main query graph and processed separately on a different host. This happens, when the queried set of databases spans multiple hosts/servers.

Comparison operators can compare strings, numbers, dates, as well as a number with a date, a string of the format %Y-%m-%d %H:%M[:%S[.%J]] [tz] or YYYYMMDDhhmmss[.subsec] [tz] with date.

When one side of a comparison is NaN, the relational operators (<, <=, >, >=) treat NaN as less than any non-NaN value. The = and != operators treat two NaN values as equal. See [DOUBLE_COMPARE](BuiltIn.md) and [DECIMAL_COMPARE](BuiltIn.md) for the full comparison rule these operators follow.

Examples of places where logical expressions can be entered in a OneTick query are:

- The BUCKET_END_CRITERIA parameter of many aggregations. This expression would return a 1 when a tick marks the end of a bucket and a 0 otherwise.
- [ADD_FIELD](../ADD_FIELD.md), [ADD_FIELDS](../ADD_FIELDS.md), [UPDATE_FIELD](../UPDATE_FIELD.md), and [UPDATE_FIELDS](../UPDATE_FIELDS.md) use logical expressions to set the value of the field(s).
- The [WHERE_CLAUSE](../WHERE_CLAUSE.md) WHERE parameter. This expression would return1 as true and 0 as false.

Fields of preceding ticks (those that already arrived) can also be involved in computations — in this case, field names are followed by a negative integer index in square brackets, specifying how far to look back (for example, PRICE[-1], SIZE[-3], etc.). The expression can involve state variables.

Note that the current symbol depends on the place of the corresponding EP in the graph, and can be one of the following (note that the graph is viewed bottom-up: nodes that do not have sinks being the roots and nodes, that do not have sources being the leaves):

- Empty, if there are multiple symbols bound lower from that EP.
- The only symbol bound lower from that EP if any.
- The current external symbol, if there are no symbols bound upper from that EP.
- The current bound symbol, if there are symbols bound upper from that EP.

Possible types of logical expressions are string, numeric and Boolean. There are no Boolean literals, so Boolean results are being converted to 0 and 1.

Note that string literals in logical expressions can also contain qoutes of the same type in which they are enclosed. In this case, quotes must be properly escaped. To escape a single or double quote, one would need to double them. For example CONCAT("STRING CONTAINING ""DOUBLE"" QUOTES", 'STRING CONTAINING ''SINGLE'' QOUTES').

**Examples:**

INSTR("OneTick Event Processor","Event")

(_START_TIME + _END_TIME) / 2

_SYMBOL_PARAM.WEIGHT > 0.33

See more logical expression examples in logical_expression_examples.otq.

 CONFIDENTIAL. PROPRIETARY INFORMATION OF ONEMARKETDATA.
