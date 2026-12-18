---
name: GROUP_BY
kind: event_processor
category: Guide
source: ep_guide/EP/GROUP_BY.htm
---

# GROUP_BY

**Type**: Other

**Description**: Runs every input tick through an instance of the specified query graph, one for each unique combination of the values of the specified key fields. Resulting ticks are propagated joined with key field values. To avoid name collisions, suffix for key field names can be specified via **ADDED_FIELD_NAME_SUFFIX** parameter (see below).

Python class name: GroupBy

**Input**: A time series of ticks.

**Output**: A single or multiple time series of ticks depending on count of EP outputs (EP outputs are determined by outputs of called query, and they should be specified in OUTPUTS EP parameter).

**Parameters:**

- **QUERY_NAME** (string)

Specifies the query to be executed as a path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>). Specified query may have multiple output nodes, but it should have one input node.

- **KEY_FIELDS** (string)

Comma-separated list of key field names. Each unique combination of values of key fields results in association with them of an instance of the specified query. Types of key fields can not be changed, for string fields size of fields also should not change.

- **OTQ_PARAMETERS** (string)

Comma separated list of <name>=<value> pairs specifying OTQ parameters of the query to be executed.
 Default: empty

- **ADDED_FIELD_NAME_SUFFIX** (string)

The suffix for the names of appended key field names.
 Default: empty

- **SYMBOL_NAME_FIELD** (string)

If the parameter value is not empty, the unbound symbol name of the called query is overwritten by the value from the field specified in this parameter. If the field does not contain a database name, it is taken from the tick type (if possible) or the LOCAL:: database name is used. If this parameter is not set, _SYMBOL_NAME is used, in case if the latter is empty, the _EMPTY symbol is used.
 Default: empty

- **OUTPUTS** (string)

Lists EP's output names, they should match with output node names from the called query.
 Default: empty

- **OUT_OF_ORDER_OUTPUT_TICK_POLICY** (enumerated)

Specifies policy for out of order ticks, produced by created groups. Possible values are: THROW_EXCEPTION and DISCARD_TICK.
 Default: THROW_EXCEPTION

- **NUM_THREADS** (int)

If non zero, turns on asynchronous processing mode and specifies number of threads to be used for processing input ticks. If this parameter is not specified or zero, then input ticks are processed synchronously.
 Default: empty

In asynchronous mode, GROUP_BY EP can be used to dispatch ticks to its sources in a separate thread. If the inner query is just a single [PASSTHROUGH EP](PASSTHROUGH.md) and the specified key field's value is constant (that is, there is only one group), GROUP_BY EP will queue ticks and dispatch them in a separate thread, thus allowing simultaneous tick processing in GROUP_BY's sources and destinations.

**Examples:**

GROUP_BY(QUERY_NAME="called_query.otq",KEY_FIELDS=SYMBOL_NAME)

See the GROUP_BY examples in GROUP_BY_EP.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series
