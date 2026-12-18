---
name: PRESORT
kind: event_processor
category: Sort
source: ep_guide/EP/PRESORT.htm
---

# PRESORT

**Type:** Sort

**Description:** Propagates the ticks unchanged but ensures that the timestamp of each output tick is greater or equal to the timestamp of the previous output tick.

Some event processors, such as aggregations, do not output ticks immediately and ticks that are output by such event processors may need to be presorted to make sure the time sequence is preserved when ticks from several such processors enter another event processor.

Such presorting is done automatically, and the **PRESORT** event processor is never necessary. However, automatic presorting attempts to ensure the smallest memory usage, sometimes at the expense of performance. Use of **PRESORT** EP can improve the performance in such situations, however use of this EP disables automatic cross-time series presorting of ticks read from the data sources (including databases), and that can lead to high memory accumulations.  Thus, PRESORT EP should be used in the query only when it is known that all input of PRESORT EP produce relatively small number of ticks.

An explicitly (rather than automatically) inserted **PRESORT** event processor can be used to apply batching and/or concurrency options across its inputs. This happens when **BATCH_SIZE** parameter has a value, other than 0 and/or **MAX_CONCURRENCY** parameter has a value other, than 1. In such a case a request group is formed from the subgraphs, having input nodes of that **PRESORT** node as their roots. That request group, to which the specified **BATCH_SIZE** and **MAX_CONCURRENCY** are applied, is executed separately, the result feeding that **PRESORT**. Securities, bound to such a **PRESORT**, if any, are used as unbound securities for that request group so, that its execution now becomes controllable by query batch size and number of CPU cores to utilize.

 Note, that in case if a **PRESORT** node has multiple bound securities, the value of its **MAX_CONCURRENCY** parameter, if not specified, is defaulted to the number of cores of the original query, where this **PRESORT** is used.

Python class name: Presort

**Input:** Multiple time series of ticks.

**Output:** Multiple time series of ticks, sorted in time order.

**Parameters:**

- **BATCH_SIZE** (numeric)

Query batch size for the request group, formed from inputs of **PRESORT** (see above). See [Query Performance Tuning](QUERY_PERFORMANCE_TUNING.md) section for details about how this parameter affects processing of a query.
 Default: Same as for the main query

If this **PRESORT**'s **MAX_CONCURRENCY** is 1: when **BATCH_SIZE** is not set at all, PERF.DEFAULT_BATCH_SIZE_FOR_SINGLE_THREAD_QUERIES and PERF.DEFAULT_BATCH_SIZE apply, same as for the main query; when **BATCH_SIZE** is *explicitly* set to 0, this request group is processed as a single batch.

If this **PRESORT**'s **MAX_CONCURRENCY** is greater than 1: when **BATCH_SIZE** is not set at all, PERF.DEFAULT_BATCH_SIZE_FOR_MULTI_THREAD_QUERIES and **PERF.DEFAULT_BATCH_SIZE** apply; when **BATCH_SIZE** is *explicitly* set to 0, the batch size is 20, and those two config parameters are ignored.

If **BATCH_SIZE** is not specified, and the PERF.DEFAULT_BATCH_SIZE config parameter is set to **BALANCE_PERF_VS_MEMORY_USAGE**, the batch size for this **PRESORT**'s request group is calculated automatically, the same way as for the main query, based on the memory usage scores of the event processors feeding this **PRESORT**.

- **MAX_CONCURRENCY** (numeric)

Number of CPU cores to utilize for the request group, formed from inputs of **PRESORT** (see above). See [Query Performance Tuning](QUERY_PERFORMANCE_TUNING.md) section for details about how this parameter affects processing of a query.
 Default: Number of cores of the original query (where this PRESORT is used)

- **EXPECT_SAME_INPUT_TIMESTAMP** (Boolean)

If set to true, timestamps of all input ticks of this EP are expected to be the same, otherwise an exception will be thrown. PRESORT EP works significantly faster when this parameter is set to true.
 Default: false

**Examples:** Compute total 5 minute volume profiles across a set of securities:

```
SUM (600, false, false, AS_SEPARATE_BUCKET, VOLUME,)PRESORT()TS_ADD (600,false,AS_SEPARATE_BUCKET,)
```

See the PRESORT__EXAMPLE example in SORT_EXAMPLES.otq.

[Sorts](_reference/Sorts.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, ascending order, organized, time order, presort
