---
name: JOIN
kind: event_processor
category: Join
source: ep_guide/EP/JOIN.htm
---

# JOIN

**Type:** Join

**Description:** Joins the ticks from two time series based on the JOIN_CRITERIA parameter. Output ticks have all the fields from each input time series, including the timestamps of each individual tick, as well as a timestamp for the resulting joined tick.

Both of the input time series must have associated names. In graph queries, this is accomplished by assigning a node name to each input EP of the JOIN event processor. In chain queries, the use of tick type in the form <db_name1>::<tick_type1>+<db_name2>::<tick_type2> (for example, TAQ::TRD+NYSE_OB::OB) will result in an input time series of JOIN named <tick_type1> and <tick_type2>. If an input time series of JOIN carries ticks that were created earlier on the graph using another JOIN, node name _ (underscore character) can be assigned for this input. When an underscore (_) character is used as a node name on an input of JOIN EP, the fields from that input do not get node name pre-pended at the output of JOIN EP.

Python class name: Join

**Input:** Two time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **JOIN_CRITERIA** (Boolean expression)

A Boolean expression on the fields of the input series that defines the join condition. References to the fields of the input series should include the name of the series (e.g. A.PRICE = B.PRICE, where A and B are the names of the input series).

The special attribute <input_ts_name>.TIMESTAMP can be used in JOIN_CRITERIA. It represents the value of the timestamp for a corresponding input time series.

You can also use pseudo-fields such as _SYMBOL_NAME, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

See Performance notes for more information about JOIN performance.

- **JOIN_TYPE** (enumerated)

If set to INNER, inner join is implemented (that is, only ticks where JOIN_CRITERIA is satisfied will be propagated).
 If set to LEFT_OUTER, ticks from the LEFT_SOURCE time series will be propagated even if they did not have any match for JOIN_CRITERIA.

- **LEFT_SOURCE** (string)

A name of the input time series that is considered a left time series for the purposes of implementing the LEFT_OUTER join, as well as for placing fields in the output ticks (fields of the left time series will precede the fields of the right time series in the joined ticks).

- **JOIN_KEYS** (comma-separated list of field names)

A list of fields, common to both input series, that defines an implicit equality predicate: only ticks whose JOIN_KEYS values match are considered for joining. The input streams are partitioned by JOIN_KEYS values into independent buckets, and matching is performed inside each bucket only.

At least one of JOIN_CRITERIA or JOIN_KEYS must be specified. The two can be combined: JOIN_KEYS partitions the streams, and JOIN_CRITERIA is applied inside each partition. JOIN_KEYS is not supported in combination with state variables (attribute history) referenced from JOIN_CRITERIA.

Note that JOIN_KEYS=F is not equivalent to placing the equality A.F=B.F inside JOIN_CRITERIA when JOIN_CRITERIA also uses [SAMETIME_AS_EXISTING](_reference/BuiltIn.md): in the latter case the latest tick within the time window is selected across all values of F and only then tested for equality, which can miss the latest tick with a matching F. Use JOIN_KEYS to express the equality whenever possible.

- **ADD_SOURCE_PREFIX** (Boolean)

If set to FALSE, names of sources (that is, **<input_ts_name>.** prefixes) are not prepended to field names of joined ticks. However, field names for timestamps of joined ticks still have the form **<input_ts_name>.TIMESTAMP**
 Default: TRUE

- **ADD_SOURCE_PREFIX_FOR_JOIN_KEYS** (Boolean)

Applies only when JOIN_KEYS is specified. If set to FALSE, each field listed in **JOIN_KEYS** appears exactly once in the joined output, with no source-name prefix, instead of being duplicated for each input source. Non-key fields are unaffected and follow ADD_SOURCE_PREFIX. If set to TRUE, each **JOIN_KEYS** field is emitted once per source, prefixed per ADD_SOURCE_PREFIX.
 Default: TRUE

### **Performance notes**

JOIN performance, in terms of memory usage and execution time, depends on the type of the JOIN_CRITERIA specified. In the general case, JOIN has to maintain its whole input in memory and perform lookup for every pair of ticks coming from the input sources, which can be very slow for large series.

However, many frequently encountered cases are optimized.

**Time restrictions**

It's clear that JOIN EP can work optimally when the scope of comparison is limited by a timestamp-related condition. For example, if we are interested in ticks from the two series that have equal timestamps, there's no point maintaining the older ticks in memory. In this case, the amount of data to store and compare becomes radically reduced.

JOIN recognizes JOIN_CRITERIA that consist of several OR-ed clauses (in the simplest case, there's no OR and only one clause), where each clause contains a *time restriction* AND-ed with the rest of the clause.

A *time restriction* is an invocation of [SAMETIME](_reference/BuiltIn.md) or [SAMETIME_AS_EXISTING](_reference/BuiltIn.md) functions or a condition in the forms

```
[<const integer>+]<input_ts_name1>.TIMESTAMP<relationship operator>[<const_integer>+]<input_ts_name2>.TIMESTAMP
```

(Example: A.TIMESTAMP <= 1 + B.TIMESTAMP)
 or

```
[<constinteger>+]<input_ts_name1>.TIMESTAMP -([<const_integer>+]<input_ts_name2>.TIMESTAMP)<relationship operator> <const_integer>.
```

(Example: A.TIMESTAMP-B.TIMESTAMP = 2)

 Above, the relationship operator is one of <, <=, =, >, >=. Also, <input_ts_name>.TIMESTAMP-<const_integer> can be used instead of [<const integer>+]<input_ts_name>.TIMESTAMP.

The timestamp comparison condition above can also be applied to nanosecond parts of involved timestamps, using function NSECTIME_AS_LONG, in which case const_integer is interpreted as the number of nanoseconds, rather than the number of milliseconds. (Example: NSECTIME_TO_LONG(trd.TIMESTAMP)-NSECTIME_TO_LONG(qte.TIMESTAMP) <=100)

Note that SAMETIME, SAMETIME_AS_EXISTING, as well as other time conditions that are described in the previous paragraph, **are evaluated first**. For example, the following JOIN_CRITERIA:

```
COND_1and/or COND_2and/or SAMETIME_AS_EXISTING_1and/or SAMETIME_AS_EXISTING_2and/or SAMETIME_AS_EXISTING_3and/or COND_3
```

will be evaluated in the following order:

```
SAMETIME_AS_EXISTING_1and/or SAMETIME_AS_EXISTING_2and/or SAMETIME_AS_EXISTING_3and/or COND_1and/or COND_2and/or COND_3
```

**Indexing**

When the OR-ed clauses contain a condition of the form <input_ts_name1>.FIELD1 = <input_ts_name1>.FIELD2, JOIN indexes the input series ticks by FIELD1 and FIELD2. This means that the series are still wholly maintained in memory but the lookup is quite fast.

Note that currently only naked field comparisons are used for this optimization. E.g. a condition of the form FUNC1(<input_ts_name1>.FIELD1) = FUNC2(<input_ts_name1>.FIELD2) does not invoke optimization. To make JOIN fast in this and other cases where two sides of equality involve expressions only involving fields of one series, perform ADD_FIELD in each series and use the newly added fields in a field comparison.

Block Processing

JOIN EP supports block processing when PERF.ENABLE_TICK_BLOCK_SUPPORT_FOR_MULTI_INPUT_EPS configuration parameter is set to true and SAMETIME_AS_EXISTING function with delay parameter set to 0 is used in the JOIN_CRITERIA. If JOIN_CRITERIA consists of several ORed parts,SAMETIME_AS_EXISTING function must be used by each of those ORed parts in order for block processing to be supported by JOIN.

**Examples**:

Join trade ticks with orders by the order id for LSE daily data:

JOIN( "TRD.SELL_ORDER=OB.ORDERCODE",LEFT_OUTER,TRD)

Join trades with the latest quote that arrived at least 15 milliseconds ago from the same exchange:

SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 15) AND TRD.EXCHANGE=QTE.EXCHANGE.

See the JOIN examples in JOIN_EXAMPLES.otq.

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, criteria
