---
name: EXECUTE_ON_REMOTE_HOST
kind: event_processor
category: Guide
source: ep_guide/EP/EXECUTE_ON_REMOTE_HOST.htm
---

# EXECUTE_ON_REMOTE_HOST

**Type**: Other

**Description**: Executes a query in a remote location. It facilitates conducting operations (for which the local machine lacks permissions) on a privileged remote machine. It sends a query (which should have exactly 1 input and 1 output) to the remote host and feeds it with its input ticks. After processing the ticks, the remote host returns the results, which the EXECUTE_ON_REMOTE_HOST EP returns as its output.

Python class name: ExecuteOnRemoteHost

**Input**: A time series of ticks.

**Output**: A time series of ticks.

**Parameters**:

- **REMOTE_DB_NAME** (string)

Database name, which is in a remote location. It can be either an explicit remote location (represented as "REMOTE@server_ip:server_port") or a remote database name.

- **QUERY_NAME** (string)

Specifies the query to be executed in the remote location as a path to an OTQ file, optionally followed by the query name. Query should have only 1 input and 1 output.

- **OTQ_PARAMETERS** (expression)

Comma-separated list of <name>=<value> pairs, specifying OTQ parameters for the specified query.
 Default: empty

**Examples:**

EXECUTE_ON_REMOTE_HOST(REMOTE_DB_NAME=REMOTE_TAQ,QUERY_NAME="THIS::write_to_db")

EXECUTE_ON_REMOTE_HOST(REMOTE_DB_NAME=REMOTE_TAQ,QUERY_NAME="?THIS_DIR?write_to_db.otq::write_to_db")

**Example use case:**

Consider a situation when a user wants to run queries on the main tick server and write the results out into a DB that is set up on a secondary tick server.
 One way to achieve this is to run the queries with **tickdb_query.exe**, output the results into CSV files, fix the headers, and then load the CSV files into the target DB using the ASCII loader.
 The recommended way, however, would be to use the EXECUTE_ON_REMOTE_HOST EP, which has better performance and is more convenient to apply.

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
