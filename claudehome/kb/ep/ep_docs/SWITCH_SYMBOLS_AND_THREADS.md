---
name: SWITCH_SYMBOLS_AND_THREADS
kind: event_processor
category: Guide
source: ep_guide/EP/SWITCH_SYMBOLS_AND_THREADS.htm
---

# SWITCH_SYMBOLS_AND_THREADS

**Type**: Other

**Description**: Runs every input tick of a CEP query through an instance of the specified query graph in a different dispatch thread, one for each value of the field specified in the **OUTPUT_SYMBOL_FIELD** parameter (see below). Resulting ticks are not propagated back to EP's destinations. By default, the dispatch thread for a given output symbol is decided using a hash function. Alternatively, you can use the **SWITCH_CONFIG_QUERY** and **SWITCH_CONFIG_EXPR** parameters to specify the mapping to dispatch threads.

Python class name: SwitchSymbolsAndThreads

**Input**: A time series of ticks

**Output**: EP produces no output

**Parameters:**

- **QUERY_NAME** (string)

Specifies the query that ticks will be dispatched to (<otq_file_path>::<query_name>). The specified query must have a single output and a single input.

- **OTQ_PARAMETERS** (string)

Comma-separated list of <name>=<value> pairs specifying OTQ parameters of the query to be executed.
 Default: empty

- **SWITCH_CONFIG_QUERY** (string)

Specifies the query that returns the dispatch thread mapping to which output thread ticks with the given symbol ID (as specified in **OUTPUT_SYMBOL_INDEX_FIELD**) are dispatched. Ticks returned by this query must have the SYMBOL_ID and DISPATCH_THREAD_ID integer fields, where DISPATCH_THREAD_ID should contain values less than **NUM_DISPATCH_THREADS**. If **SWITCH_CONFIG_EXPR** is not specified and a symbol (specified in **OUTPUT_SYMBOL_INDEX_FIELD**) is encountered that is not present in the provided mapping, an exception is thrown (you can use the **SWITCH_SYMBOLS_AND_THREADS.THROW_FOR_UNKNOWN_SYMBOLS** config variable to log a warning instead).

- **SWITCH_CONFIG_OTQ_PARAMETERS** (string)

Comma-separated list of <name>=<value> pairs specifying OTQ parameters of the **SWITCH_CONFIG_QUERY**.
 Default: empty

- **SWITCH_CONFIG_EXPR** (string)

Expression that returns dispatch thread index for the tick (it should be the same for any given output symbol). If **SWITCH_CONFIG_QUERY** is specified, **SWITCH_CONFIG_EXPR** is used only for symbols that are not present in **SWITCH_CONFIG_QUERY** results. In case if neither **SWITCH_CONFIG_QUERY** nor **SWITCH_CONFIG_EXPR** are specified, dispatch thread is decided using a hash function
 Default: empty

- **OUTPUT_SYMBOL_FIELD** (string)

Separate instance of the specified query is created for each output symbol. The value from the specified field is also set as an unbound symbol.

- **OUTPUT_SYMBOL_INDEX_FIELD** (int)

This parameter can optionally provide a unique 0-based index for each symbol. Use of OUTPUT_SYMBOL_INDEX_FIELD facilitates much faster dispatch of input ticks to their corresponding output threads and also faster operation of those output threads.
 Default: empty

- **NUM_DISPATCH_THREADS** (int)

Number of dispatch threads.
 Default: empty

- **MAX_INPUT_THREAD_DELAY_SEC** (int)

Time period to wait for input threads. Within this time period, no output events are propagated if **MAX_EXPECTED_INPUT_THREADS** is not set. If a new input thread is detected after this period of time, an exception is thrown.
 Default: 3

- **SHARE_HTBT_ACROSS_OUT_THREAD_SYMBOLS** (boolean)

Propagates heartbeats to one of symbols only in dispatch thread if set to true; otherwise, all symbols in dispatch thread receive heartbeats.
 Default: false

- **MAX_EXPECTED_INPUT_THREADS** (boolean)

If specified, tick dispatching starts either if the corresponding amount of input threads are detected or after the **MAX_INPUT_THREAD_DELAY_SEC** time period has elapsed.
 Default: false

This EP should be used only in CEP queries.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series
