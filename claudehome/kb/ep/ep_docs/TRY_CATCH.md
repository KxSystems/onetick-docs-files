---
name: TRY_CATCH
kind: event_processor
category: Guide
source: ep_guide/EP/TRY_CATCH.htm
---

# TRY_CATCH

**Type**: Other

**Description**: Executes a specified query graph converting exceptions caught during its execution into per symbol errors. The ticks incoming at the input of this EP will be propagated to the input node of the specified query, while all the output ticks of the latter will be propagated to the output of this EP. A regular expression can be specified via the **EXCEPTION_TEXT_REGEX** parameter such that only those exceptions whose text message contains matching text will be converted to per symbol errors, while others will terminate the whole query as usual.

Python class name: TryCatch

**Input**: The same as for the input node of the specified query graph. (for example, if it is a source of ticks, then this EP should have no input as well).

**Output**: A time series of ticks.

**Parameters:**

- **QUERY_NAME** (string)

Specifies the query to be executed as a path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>). The specified query must have a single input node and a single output node.

- **OTQ_PARAMETERS** (string)

Comma separated list of <name>=<value> pairs specifying OTQ parameters of the query to be executed.
 Default: empty

- **EXCEPTION_TEXT_REGEX** (string)

Only those exceptions whose text contains a substring that matches the specified regular epxression will be converted to per symbol errors. Others will be propagated and will terminate the query. If left empty, all exceptions will be converted to per symbol errors
 Default: empty

- **LOG_EXCEPTION** (boolean)

Specifies whether the exception which was caught and converted to a per symbol error should also appear in logs.
 Default: false

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, time series
