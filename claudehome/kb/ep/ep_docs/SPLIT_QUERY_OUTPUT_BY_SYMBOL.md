---
name: SPLIT_QUERY_OUTPUT_BY_SYMBOL
kind: event_processor
category: Other
source: ep_guide/EP/SPLIT_QUERY_OUTPUT_BY_SYMBOL.htm
---

# SPLIT_QUERY_OUTPUT_BY_SYMBOL

**Type:** Other

**Description:** A data source EP, used to dispatch output ticks, resulting after execution of the specified query, according to the values of the specified field in those ticks. Each replica of this EP, corresponding to a particular bound or unbound symbol, thus, propagates resulting ticks of the specified query, with values of the specified field in those ticks equal to that symbol. Note, that db name part of symbols is not taken into account.

For example, if **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP is executed for symbols TAQ::CSCO, TAQ::IBM and TAQ::MSFT, then resulting ticks of the underlying query with values of the specified field equal to "CSCO" are propagated by the replicate of **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP, corresponding to the symbol TAQ::CSCO, those with values of the specified field equal to "IBM" are propagated by the replicate of **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP, corresponding to the symbol TAQ::IBM, and the same for TAQ::MSFT.

The underlying query is executed for the time interval of the query, containing the **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP. If the query, containing the **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP, is a non-CEP query, then the underlying query is expected to be non-CEP as well, while in case of a CEP query the underlying query can both be a CEP query or a non-CEP query, meaning that the underlying query does not inherit the "Continuous query" flag of the query, containing the **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP, but uses its own "Continuous query" flag.

**Use Cases:** You would consider using the SPLIT_QUERY_OUTPUT_BY_SYMBOL EP:

1.

To **join** ODBC and OneTick data for each non-bound symbol, where the SQL query that gives you data for each queried symbol brings them all together (there is no index on symbol name field in RDBMS). This case is equivalent to the news stream one, where each piece of news could be for a different symbol.

Without the SPLIT_QUERY_OUTPUT_BY_SYMBOL EP, you would have to read this composite stream for every single non-bound symbol (and then filter it for a given symbol prior to joining them with market data stream), which is very inefficient.

By using the SPLIT_QUERY_OUTPUT_BY_SYMBOL EP, the query that reads ODBC db or news will be executed once, and the new EP will send the output of the query to the right non-bound symbol (this is similar to how CSV_FILE_QUERY works).

2.

To **merge** all symbols to add some aggregate (across all symbols) stats to each tick, and after that, to process each symbol individually.

Without using the SPLIT_QUERY_OUTPUT_BY_SYMBOL EP, you could do that using [GROUP_BY EP](GROUP_BY.md).

SPLIT_QUERY_OUTPUT_BY_SYMBOL EP provides another, a more memory and performance-efficient, way to achieve this.

While the GROUP_BY EP is used with queries that bind symbols to some EP, like [MERGE](MERGE.md), as opposed to queries with non-bound symbols, and objective of SPLIT_QUERY_OUPUT_BY_SYMBOL EP is to support non-bound symbols, despite part of query logic being shared among them all.

The graph that involves SPLIT_QUERY_OUTPUT_BY_SYMBOL EP will make the outer query look natural, as if SPLIT_QUERY_OUTPUT_BY_SYMBOL EP was just a [PASSTHROUGH EP](PASSTHROUGH.md), while in reality the SPLIT_QUERY_OUTPUT_BY_SYMBOL EP propagates the results of another query (which has symbol name as one of its output fields, and these symbol names are used to dispatch the results of that inner query to the right non-bound symbols).

Python class name: SplitQueryOutputBySymbol

**Input:** None.

**Output:** A time series of ticks.

**Parameters:**

- **OTQ_QUERY** (string)

Specifies the underlying query to execute as a path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>), the latter being needed if the specified .otq file contains multiple queries. The parameter OTQ_FILE_PATH in the OneTick configuration file specifies the set of directories where **SPLIT_QUERY_OUTPUT_BY_SYMBOL** looks for the file if the value of this parameter is a relative path.

- **OTQ_QUERY_PARAMS** (string)

A comma-separated list of <param_name>=<value> pairs, used to override default values of .otq parameters in a specified .otq file.
 Default: EMPTY

- **SYMBOL_NAME_FIELD** (string)

Specifies the field in the resulting ticks of the underlying query, according to values of which those ticks are dispatched.
 Default: SYMBOL_NAME

- **ALLOW_MULTIPLE_SYMBOL_NAMES** (Boolean)

If set to true, allows the values of the symbol name field to be comma-separated lists of symbol names, in which case each tick is dispatched to every replica of **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP, corresponding to a symbol name, equal to one of those in the respective list.
 Default: false

- **ENSURE_SINGLE_INVOCATION** (Boolean)

By default, the underlying query is executed once per symbol batch and per execution thread (see [Query Performance Tuning](QUERY_PERFORMANCE_TUNING.md) section) of the containing query. If this parameter is set to true, the underlying query is executed once regardless of the batch size and the number of CPU cores utilized. The former option should be the preferred (hence the default) one, as it reduces memory overhead, while the latter one might be chosen to speed-up the overall execution. Note, that if the underlying query is a CEP query, than this option has no effect, as there is a single batch and a single thread anyway.
 Default: false

**Example**: **SPLIT_QUERY_OUTPUT_BY_SYMBOL** EP is used to dispatch output ticks resulting from the execution of the specified query. Thus we create the SIZE_PRICE_TICKER query (you can find it in SPLIT_QUERY_OUTPUT_BY_SYMBOL.otq) that propagates the **SIZE**, **PRICE**, and **TICKER** fields for ticks without changing their values.

PASSTHROUGH(FIELDS="SIZE, PRICE, TICKER")

As symbols used 7 different symbols.

SECURITY = DEMO_L1::A 0

SECURITY = DEMO_L1::AA 0

SECURITY = DEMO_L1::AAA 0

SECURITY = DEMO_L1::AABC 0

SECURITY = DEMO_L1::AAC 0

SECURITY = DEMO_L1::AACB 0

SECURITY = DEMO_L1::AACE 0

In this example **SPLIT_QUERY_OUTPUT_BY_SYMBOL** is used to dispatch to output only ticks with **A** and **AA** symbols.

See the SPLIT_QUERY_OUTPUT_BY_SYMBOL example in SPLIT_QUERY_OUTPUT_BY_SYMBOL.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
