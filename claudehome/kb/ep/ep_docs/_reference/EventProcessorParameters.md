---
name: EventProcessorParameters
kind: reference
category: Guide
source: ep_guide/EP/EventProcessorParameters.htm
---

# EventProcessorParameters

Table of contents

Introduction

Expression parameters and eval statements

OTQ query as an EP parameter

# Introduction

A parameter to an event processor (EP) represents a name-value pair, with the value being used to control/alter the behavior of that EP in some way. Every EP has 0 or more parameters, unique by name. Types and allowed values of parameters are EP-specific, varying from Boolean switches and integer numbers in aggregations to complex expressions in **JOIN**, **WHERE_CLAUSE**, and so forth. It is allowed to use expressions as values of parameters both for built-in and user-defined event processors.

# Expression parameters and eval statements

An EP parameter's value can be set to a result of the[logical expression](LogicalExpressions.md), via the following syntax:

expr(<expression>)

Nothing should precede or follow expr(<expression>), in order for the value to be interpreted as an expression, rather than just a string.

In addition, an EP parameter value can be set to a result of [eval statement](EvalStatements.md), via the following syntax:

eval(<otq query>).<field name>

Nothing should precede or follow eval(<otq query>).<field name>, in order for the EP value to be interpreted as an eval statement, and for the eval's output field name to be interpreted correctly.

Both a logical expression and an eval statement are evaluated before parameters are actually passed to event processors. Moreover, eval statements are evaluated prior to logical expressions. Therefore, for instance, it is possible for the **JOIN** event processor to have an eval statement as **JOIN_CRITERIA**, which can be evaluated to a logical expression, which, in turn, can be evaluated to a string representing complex join criteria. Recursive evaluations are not performed, so, if an eval-expression results in an eval-expression again, the latter will be passed to the corresponding EP as is.

Both logical expressions and eval statements used as values of EP parameters are computed on the node where the event processor that owns those EP parameters gets executed.

# OTQ query as an EP parameter

There are several EPs in OneTick that use query name as a parameter. For example, [JOIN_WITH_QUERY](../JOIN_WITH_QUERY.md) EP has OTQ_QUERY parameter that has to be set to the name of the query to execute. For example: OTQ_QUERY="THIS::inner" or OTQ_QUERY="other.otq::inner" or OTQ_QUERY="C:\OMD\temp\other.otq::inner".

 **[?THIS_DIR?](EvalStatements.md)** can also be used as an EP parameter, for example: OTQ_QUERY="?THIS_DIR?other.otq::inner".

It's important to understand how tick server finds that *inner* query. Because every query is executed on the tick server, it will first search for the OTQ file on the server itself. If it finds it on the server (in any of the directories listed in the OTQ_FILE_PATH config parameter if the query is specified without the path, or at the specified location, if the query is given with absolute path) - great.

However, if the tick server fails to find the OTQ on the tick server host, it will consult the config variable TICK_SERVER_OTQ_CACHE_DIR. If it is specified, then the tick server tries to upload the OTQ file from the client to the server and places it in the TICK_SERVER_OTQ_CACHE_DIR directory (actually, there will be a set of subdirectories there to resolve any potential name clashes with other users or tick servers; in addition, the tick server checks if the client-based OTQ file has been changed, and uploads it only if necessary). After that, the tick server executes the inner query, passes the ticks back to the outer query, and finally produces the results that will be sent to the client. All of that occurs transparently to the end user.

The preceding behavior applies to all such EPs **with one exception**. The [OTQ_QUERY](../OTQ_QUERY.md) EP is special in that it tries to find an OTQ on the client first, and then on the server. All other EPs look for the inner OTQ on the server first, and only if an OTQ is not found then they go back to the client.
