---
name: QUERY_PERFORMANCE_TUNING
kind: event_processor
category: Guide
source: ep_guide/EP/QUERY_PERFORMANCE_TUNING.htm
---

# QUERY_PERFORMANCE_TUNING

Table of contents

Introduction

Use of PRESORT EP

Parallel processing in queries

Grouping requests together

Use of symbol batches in queries

Tick server thread pools

Connection pools

Distributed query processing

Joins

# Introduction

OneTick allows to create very powerful queries for high-frequency data processing. Given the volumes of such data, it is very important to make sure that the logic of the query is efficient and does not result in excessive use of CPU and memory. Besides the logic of the query, there are some additional optimizations provided by OneTick libraries that should be used explicitly to make the queries run faster and/or use less memory. Some of those are described below.

# Use of PRESORT EP

When multiple time series are merged/joined, by default OneTick libraries perform chronological sequencing of those streams while reading them from the disk to reduce memory utilization. However, the sequencing of millions of ticks is a costly operation, and if the user knows that his query needs to merge/join only a relatively small amount of derived (aggregated/filtered) ticks, the user should use the PRESORT event processor (EP) before the merging or joining operation. Explicit use of the PRESORT EP informs the libraries that chronological sequencing will happen in PRESORT; therefore there is no need to perform it while reading ticks from the disk.

An explicitly inserted **PRESORT** event processor can be also used to apply batching and/or concurrency options across its inputs. This happens when **BATCH_SIZE** parameter has a value, other than 0 and/or **MAX_CONCURRENCY** parameter has a value other, than 1. In such a case a request group is formed from the subgraphs, having input nodes of that **PRESORT** node as their roots. That request group, to which the specified **BATCH_SIZE** and **MAX_CONCURRENCY** are applied, is executed separately, the result feeding that **PRESORT**. Securities, bound to such a **PRESORT**, if any, are used as unbound securities for that request group so, that its execution now becomes controllable by query batch size and number of CPU cores to utilize.

Note, that in case if a **PRESORT** node has multiple bound securities, the value of its **MAX_CONCURRENCY** parameter, if not specified, is defaulted to the number of cores of the original query, where this **PRESORT** is used.

# Parallel processing in queries

To optimize a particular query, it is desirable to have parts of the query processed concurrently. OneTick supports several ways to achieve the concurrency:

1. **Concurrent processing of groups of queried symbols for a given database.**

When number of cores (MAX_CORES) to use in a query is set to more than 1 (default), this number will be reduced to the number of cores on the tick server host (MAX_CORES_ADJUSTED) and then used to split queried symbols into MAX_CORES _ADJUSTED groups.

The query that can process groups of symbols concurrently must either use non-bound symbols or needs to use symbols bound to the PRESORT EP.

For each group of symbols, the query will be run completely separately in its own thread with unbound symbols and separately up to PRESORT EP with bound symbols.

To set MAX_CORES in the GUI, set the value for Number of CPUs/cores to utilize. When the query is saved, this value is saved in the .otq file.

To set MAX_CORES programmatically, use the set_max_concurrency method in the omd::QueryConcurrency class, then call method set_query_concurrency exposed by omd::OtqQuery, omd::RequestGroup, and omd::ChainQueryGroup classes.

To find out how to set MAX_CORES via command line tools, see the documentation for the tools.

2. **Concurrent processing of queried symbols that belong to different databases.**

The symbols that belong to different databases are always processed concurrently in CEP queries.

They are processed concurrently in historical queries if the flag for doing so is set.

To set the flag in the GUI, select the **Process DBs concurrently** check box. When the query is saved, this value is saved in the .otq file.

In the API, use method process_dbs_concurrently in omd::QueryConcurrency class, then call method set_query_concurrency exposed by omd::OtqQuery, omd::RequestGroup, and omd::ChainQueryGroup classes.

To find out how to set this flag via command line tools, see the documentation for the tools.

3. **Concurrent processing of different time intervals for a given security.**

Different time intervals will be processed concurrently for queried symbols only if the query uses the apply times daily flag and the database of the queried symbols is split across multiple tick servers within the time interval between query start and query end times.

# Grouping requests together

OneTick libraries are optimized for processing large sets of queried symbols. It is important to avoid sending many queries with a single symbol in it. Try sending multiple symbols in one query. If the latter is not an option (hosting environment, for example), the omd::RequestPoolProcessor API can be used. It provides automatic batching of multiple independent per-symbol queries and thus ensures significantly higher query throughput.

Where possible, symbols and timestamps are all added into a single request. Where different otq parameters are supplied, a request per set of otq parameters is created. They are batched into no more than N symbols at a time, to avoid high memory utilization. Multiple threads pull and package outstanding requests. RequestPoolProcessor does not support CEP queries. See the api_test.cpp example for how to use RequestPoolProcessor.

# Use of symbol batches in queries

While queries generally run significantly faster when multiple symbols are queried at once, some queries may use a lot of memory per symbol, and simultaneous processing of too many symbols might cause excessive memory usage and poor performance as a result. To reduce the number of symbols that are processed by the tick server at the same time, the batch size should be set to the maximum number of symbols in the batch (0 is default and stands for unlimited).

To set the batch size in the GUI, set the value for Batch size. When the query is saved, this value is saved in the .otq file.

To set the batch size, use method set_query_batch_size exposed by omd::OtqQuery, omd::RequestGroup, and omd::ChainQueryGroup classes.

To find out how to set the batch size via command line tools, see the documentation for the tools.

# Tick server thread pools

By default, tick server starts a new thread for every client connection. However, in the presence of many queries, too many threads could be running concurrently, causing a lot of contention for resources and resource starvation. To avoid this, the tick server should be started with the **-max_threads <**number of threads that process queries**>** option. The recommended number of threads is between NumberOfCores on the box and 2*NumberOfCores. Only the threads from the pool will process the queries.

The -max_threads option should not be used if the tick server is to process CEP queries because those can run for a very long time, and all the tick server's threads might get tied processing those queries.

# Connection pools

To avoid an overhead of opening/closing TCP connections between a client and the server, connection objects should be marked as using a connection pool. To achieve this, the **omd::Connection::use_connection_pool** method should be called after the **omd:Connection::connect** method.

You can improve the query performance significantly, by using the DB_HINT_FOR_PROCESSING_HOST query property (see query_properties.html#db_hint_for_processing_host), which eliminates unnecessary data traffic between the client and the server; particularly, when a large number of symbols is returned from a stage-1 query.

# Distributed query processing

When queried symbols belong to databases/files that reside on different hosts, merging/joining returned data has to happen on the querying host (client or proxy server). It is important to consider the amount of data that would be brought in over the network to be merged/joined. If too much data needs to be brought over, the distributed query may get slow.

# Joins

JOIN_BY_TIME EP is very efficient for joining multiple time series. JOIN EP is only efficient if it uses TIMESTAMP equality to join two input streams or if it uses one of the SAMETIME or SAMETIME_AS_EXISTING built-in functions. Try to avoid JOIN conditions that don't include those.
