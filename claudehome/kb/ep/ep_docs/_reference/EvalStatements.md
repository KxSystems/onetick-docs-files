---
name: EvalStatements
kind: reference
category: Guide
source: ep_guide/EP/EvalStatements.htm
---

# EvalStatements

The eval statement, used in multistage queries to compute the bound or non-bound list of the symbols to query, or the value of a tick type, or the value of an EP parameter, must have the following syntax:

eval "<otq_file_path>::<query_name>","<param_1>=<value_1>,&,<param_n>=<value_n>")

where

 **<otq_file_path>** is a path to an OTQ file. The OTQ files used in eval-expressions are assumed to reside on the client host. If this is a relative file path, then the parameter OTQ_FILE_PATH in the OneTick client configuration file will be used to obtain the list of directories, relative to which the OTQ file will be looked for.

 **<query_name>** is a name of a query in the specified OTQ file. It can be omitted together with the preceding " ::", if the OTQ file contains a single query.

 **<param_1>, &, <param_n>** are optional OTQ parameters. If OTQ parameters are present, double quotes are needed to separate the OTQ file name from the parameters. Otherwise, double quotes around the OTQ file name can be omitted.

 **<value_1>, &, <value_n>** are values of OTQ parameters. Single and double quotes inside the values can be escaped by adding a backslash in front of them. (that is, **\'**).

By default, start/end times for sub-query evaluations are taken from the host query. _START_TIME and _END_TIME special parameters allow overriding start/end times for the sub-query.

It is also possible to specify expressions for values using " expr( [logical expression](LogicalExpressions.md))" syntax. Expressions can also use [Time Expressions](Start_and_End_Time_Expressions.md) with _SYMBOL_NAME and _SYMBOL_PARAM (see the examples below).

Of special interest is the case when a different bound symbol list needs to be computed for multiple non-bound symbols. Syntactically, this is achieved by specifying SYMBOL_NAME=_SYMBOL_NAME or SYMBOL_NAME=_SYMBOL_PARAM.<PARAM_NAME> special parameter assignment among OTQ parameters. In this case, non-bound symbol(s) of the query invoked by eval will be overridden by current symbol each time before evaluation. The term "current symbol" depends on the location in the graph of the event processor (EP) to which computed symbols are bound and can mean the following:

- The current non-bound symbol, if there are no symbols bound upper from that EP.
- The current bound symbol, if there are symbols bound upper from that EP.

### ?THIS_DIR? Placeholder

 You can use the **?THIS_DIR?** placeholder in **eval** statements in the **<otq_file_path>** part.
 This allows you to reference OTQ files relative to the directory of the current OTQ.

 **?THIS_DIR?** can also be used in other contexts where an OTQ file path is expected, for example:

- As a value of an event processor parameter, where an OTQ file path is expected (for example, **[OTQ_FILE_PATH](../OTQ_QUERY.md)** in **OTQ_QUERY**)
- As a value in query properties for example, **Post Filter**

 **Examples:**

```
eval("helper.otq::closing_price","SYMBOL_NAME=_SYMBOL_NAME"),
eval("compute.otq","SYMBOL_NAME=REUTERS::M MSFT.O,AGGR=SUM,INPUT_FIELD_NAME=PRICE"),
eval("?THIS_DIR?helper.otq::find_symbols", "SYMBOL_NAME=_SYMBOL_NAME"),
eval("THIS::find_symbols","PARAM1=expr(\"A\"+\"B\"),_START_TIME=expr(_START_TIME+3600*1000)"),
eval("THIS::find_symbols","SYMBOL_NAME=_SYMBOL_NAME,_START_TIME=expr(_START_TIME+ATOL(_SYMBOL_PARAM.HOURS_TO_SHIFT)*3600*1000)")
eval("THIS::find_symbols","PATTERN=expr(_SYMBOL_PARAM.PATTERN)")
```

if the OTQ file is not found, the process that executes an eval statement will consult the config variable TICK_SERVER_OTQ_CACHE_DIR. If it is specified, then the process tries to upload the OTQ file from the client to the server and places it in the TICK_SERVER_OTQ_CACHE_DIR directory (actually, there will be a set of subdirectories there to resolve any potential name clashes with other users or tick servers; in addition, the tick server checks if the client-based OTQ file has been changed, and uploads it only if necessary.
