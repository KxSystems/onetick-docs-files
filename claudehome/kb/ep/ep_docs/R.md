---
name: R
kind: event_processor
category: Aggregation
source: ep_guide/EP/R.htm
---

# R

**Type:** Aggregation

**Description:** Implements a generic aggregation using provided expressions in the R language.

To be able to run it you should have R installed and configured on the server side (it does not come with OneTick). Make sure you have version 2.7.2 or higher.

Also, the following entry needs to be added to the main configuration file:

LOAD_R_UDF=true

- **Win32**

Set R_HOME to the path where R is installed in the environment or registry (R setup takes care of it during the installation).

Make sure the PATH environment variable includes the 'bin' directory of R.

- **Win64**

You should have REvolution R for Win64 or the open source 64-bit version of R installed on your system. The R-<version> folder can be found in the root folder of REvolution R.

R installation does not add R_HOME or the PATH R bin portion of the system environment variables, so they must be set manually.

If you are installing the open source 64-bit version of R, the PATH environment variable should be set to C:\Program Files\R\R-2.14.0\bin\x64.

- **Linux**

Make sure libR.so file is present in the 'lib' directory of R (if you are building R from sources you should specify the -enable-R-shlib option to build that file).

Make sure the LD_LIBRARY_PATH environment variable includes the "lib" directory of R.

Set the R_HOME environment variable to the path where R is installed.

Python class name: R

**Input:** A time series of ticks

**Output:** A time series of ticks

 

**Parameters:**

See [parameters common to generic aggregations](_reference/AggregationParams.md) and [parameters common to external language interpreters](_reference/InterpretersParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**ALL_FIELDS_FOR_SLIDING**](_reference/AggregationParams.md) (Boolean)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**R_INITIALIZER**](_reference/InterpretersParams.md) (string)
- [**INPUT**](_reference/InterpretersParams.md) (string)
- [**OUTPUT**](_reference/InterpretersParams.md) (string)
- [**R_CALCULATOR**](_reference/InterpretersParams.md) (string)
- [**R_ENTERING_EVENT_HANDLER**](_reference/InterpretersParams.md) (string)
- [**R_LEAVING_EVENT_HANDLER**](_reference/InterpretersParams.md) (string)
- [**ONE_TICK_PER_RESULT**](_reference/InterpretersParams.md) (string)
- [**MACRO_PREFIX**](_reference/InterpretersParams.md) (char)

R expressions (R_INITIALIZER, R_CALCULATOR, R_ENTERING_EVENT_HANDLER, R_LEAVING_EVENT_HANDLER) can be any valid expressions in the R language. A scope is created individually for each R event processor in the beginning of the query and lives until the end of the query. You can define functions and variables that can be accessed later by other R expressions (as long as they are in the same scope). Different instances of the R event processor can be freely executed concurrently.

 

There are two possible scenarios for the R event processor to work.

**Scenario 1:** Non-running aggregations and running aggregations without entering/leaving handlers

R_INITIALIZER is executed.

For each bucket of aggregation:

- The values of tick fields specified in the INPUT section are assigned to corresponding R variables as arrays. Consider p=PRICE in the INPUT section and there are three ticks in the bucket with PRICE values equal to 33.1, 33.5, 33.25; a variable p will be created in R (if does not exist yet) and assigned a value [33.1, 33.5, 33.25].
- R_CALCULATOR is executed.
- R variables specified in the OUTPUT section are fetched and assigned to output tick values. The number of ticks at output is equal to the size of the biggest array among those variables (if all of them represent empty arrays, no tick is outputted). Consider PRICE=p; SIZE=s in the OUTPUT section and p=[21, 20.5] and s=[100] at that moment. Two output ticks will be generated: one with price=21 and size=100 and another with price=20.5. The size of the second tick, as well as the values of other fields of the ticks, will not be set.

**Scenario 2:** Running aggregations with entering/leaving handlers

R_INITIALIZER is executed.

While the query is not finished:

- If a tick enters the bucket the field values of that tick specified in the INPUT section and assigned to corresponding R variables as single numbers (generally R is an array-based language so single numbers just mean arrays of size 1), R_ENTERING_EVENT_HANDLER is executed.
- If a tick leaves the bucket the values of the fields of that tick specified in INPUT section and assigned to corresponding R variables as single numbers, R_LEAVING_EVENT_HANDLER is executed.
- If the aggregation is expected to produce an output (see [parameters common to generic aggregations](_reference/AggregationParams.md) for when this happens), R_CALCULATOR is executed and R variables specified in the OUTPUT section are fetched and assigned to output tick values exactly like in the previous scenario).

 

**Access control:**

Usage of this event processor can be limited by access control. By default, all users are allowed to use it. Nevertheless, If R is present in the event processor section of access control, then only the specified roles can use it.

 

**Notes:** See the [notes on generic aggregations](_reference/Aggregations.md).

**Examples:** See the examples in external_language_examples.otq.

[External language interpreters](_reference/Interpreters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: language, external, outside vendor, quant tools, quant, tools, statistical, programming, report development
