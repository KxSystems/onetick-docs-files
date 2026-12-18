---
name: START_QUERY_ON_SERVER
kind: event_processor
category: Other
source: ep_guide/EP/START_QUERY_ON_SERVER.htm
---

# START_QUERY_ON_SERVER

**Type:** Other

**Description:** Starts the specified query on server after which client disconnects. EP returns a single tick, specifying query status and query id which allows client to monitor the query.

Python class name: StartQueryOnServer

**Input:** None.

**Output:** A single tick with the following schema:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| String | QUERY_STATUS | RUNNING | Possible values are FAILED, RUNNING, TIMEOUT, FINISHED |
| String | QUERY_ID | hostname.26939.20200119093242.427.13 | This field is present only if query ran long enough to extract query id |
| String | ERROR_MSG | Exception occurred during processing query... | This field presents only if QUERY_STATUS=FAILED |

Symbols from outer query are used. If outer query has only <DBNAME>:: as a symbol, then symbols from the specified query are used.

**Parameters:**

- **OTQ_FILE_PATH** (string)

The path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>), the latter being needed if the specified .otq file contains multiple queries.

- **OTQ_PARAMS** (string)

A comma-separated list of <param_name>=<value> pairs, used to override default values of .otq parameters in a specified .otq file.
 Default: EMPTY

- **WAIT_FOR_CEP_STITCHING** (Boolean)

If specified, query returns only after all symbols stitched with realtime ticks.
 Default: false

- **TIMEOUT** (time in seconds)

Specifies the time to wait for query. If query doesn't start after that time, EP will send a tick with QUERY_STATUS=TIMEOUT.
 Default: 10 seconds
