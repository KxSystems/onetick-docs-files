---
name: CEP_SIMULATOR
kind: event_processor
category: Other
source: ep_guide/EP/CEP_SIMULATOR.htm
---

# CEP_SIMULATOR

**Type:** Other

**Description:** Imitates a CEP source by continuously polling a memory database using the query specified via the OTQ_FILE_PATH parameter and fetching newly-arrived portions of data to propagate further. In case if the query, specified by the OTQ_FILE_PATH parameter, has unbound symbols, those symbols are replaced by that of the CEP_SIMULATOR node. Bound symbols and tick types are left intact.

CEP_SIMULATOR EP has been introduced as a standalone replacement for the CEP simulation feature of [OTQ_QUERY](OTQ_QUERY.md) EP. Moreover, OTQ_QUERY EP, used in CEP simulation mode is internally replaced by CEP_SIMULATOR EP. The old (and deprecated, due to scalability issues) CEP simulation in OTQ_QUERY EP can be enabled by specifying OTQ_QUERY_CEP_SIMULATION_OLD_MODE=true in the OneTick main configuration file.

The CEP_SIMULATOR EP requires the following configuration to be set:

- The server-side locator config file must have at least a minimal <FEED> entry. E.g.:

<FEED type=rawdb>
 </FEED>

- The client-side locator config file must have a <CEP_TICK_SERVERS> entry. E.g.:

<CEP_TICK_SERVERS>
   <location location=hostname:40001/>
 </CEP_TICK_SERVERS>

Python class name: CepSimulator

**Input:** None.

**Output:** A time series of ticks.

**Parameters:**

- **OTQ_FILE_PATH** (string)

The path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>), the latter being needed if the specified .otq file contains multiple queries. The parameter OTQ_FILE_PATH in the OneTick configuration file specifies the set of directories where OTQ_QUERY looks for the file if the value of this parameter is a relative path. The respective query

- **START_DATE** (date as YYYYMMDD)

Overrides the query start date, if not empty. If empty, the query start date defaults to that of the hosting query. Note, that in GUI, start date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: EMPTY

- **START_TIME** (time as hhmmss.mmm)

Overrides the query start time, if not empty. If empty, the query start time defaults to that of the hosting query. It must be specified only in conjunction with the START_DATE parameter. Note, that in GUI, start time must be specified in accordance with the time input format (a hint is displayed next to this parameter).
 Default: EMPTY

- **END_DATE** (date as YYYYMMDD)

Overrides the query end date, if not empty. If empty, the query end date defaults to that of the hosting query. Note, that in GUI, end date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: EMPTY

- **END_TIME** (time as hhmmss.mmm)

Overrides the query end time, if not empty. If empty, the query end time defaults to that of the hosting query. It must be specified only in conjunction with the END_DATE parameter. Note, that in GUI, end time must be specified in accordance with the time input format (a hint is displayed next to this parameter).
 Default: EMPTY

- **SYMBOL_DATE** (date as YYYYMMDD)

Overrides query symbol date if not empty. If empty, the query symbol date defaults to either that of the specified .otq file if the inner query external symbol is not overridden, or else to that of the hosting query. Note, that in GUI, symbol date must be specified in accordance with the date input format, chosen in the settings (a hint is displayed next to this parameter).
 Default: EMPTY

- **TIMEZONE** (string)

The time zone used to form a query interval from non-default start/end date times.
 Default: Local time zone

- **OTQ_PARAMS** (string)

A comma-separated list of <param_name>=<value> pairs, used to override default values of .otq parameters in a specified .otq file.
 Default: EMPTY

- **CEP_SIMULATION_INTERVAL** (numeric)

Specifies checking period in seconds for the CEP simulator.
 Default: 0

- **MAX_INTER_SYMBOL_DELAY** (numeric)

Specifies maximum amount of time (in milliseconds) by which timestamps of new ticks from a particular symbol can be less, than those of already arrived ticks from another. Helps to generate heartbeats for symbols, that do not tick, as long as there is some other symbol, that does.
 Default: 0

- **MIN_DB_DELAY** (numeric)

Specifies minimum amount of time (in milliseconds) by which ticks in the memory database may be delayed.
 Default: 0

- **GO_BACK_ONCE** (Boolean)

Specifies, whether only the first, if set to true, or every, if set to false, attempt to query the memory database will have initialization phase.
 Default: false

- **LOG_DETAILS_PER_ITERATION** (Boolean)

If set to true, logs the time when each iteration begins, together with the time up until which ticks are queried (query end time), the time when each iteration ends, as well as latest tick timestamp (and hence start time of the next iteration) for each queried symbol.
 Default: false

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Access, sharing queries, otq, get, data, inner query, outer query, CEP
