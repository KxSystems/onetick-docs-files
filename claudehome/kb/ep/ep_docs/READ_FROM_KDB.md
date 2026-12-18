---
name: READ_FROM_KDB
kind: event_processor
category: Other
source: ep_guide/EP/READ_FROM_KDB.htm
---

# READ_FROM_KDB

**Type:** Other

**Description:** Retrieves historical or realtime data from KDB databases.

The EP connects to the KDB server, reads data from the specified table or runs q queries and propagates each row as a tick in a time series. When executing running queries with NOW as the start time, it assumes that the data is stored in the realtime database of KDB and EP runs CEP query by subscribing to the realtime part of data.

 **NOTE:** The server connection timeout can be adjusted using the SOCKET.CONNECT_TIMEOUT_MSEC configuration variable.

**Input:** None

**Output:** A time series of ticks

**Parameters:**

- **SERVER_ADDRESS** (string, mandatory)

Address of the KDB server. Should have server_host:port format.

- **QUERY** (string, mandatory)

If name of the table is provided then EP will generate q query to read data from this table for given start/end time of query and for symbols listed in the otq query. If qSQL query is provided then EP will run this query. EP will replace $_SYMBOL_NAMES by a string of symbol names separated by spaces (e.g. "AAPL" or "AAPL MSFT"), and $_START_TIME and $_END_TIME by start and end time of query respectively (see examples for usage).

- **SYMBOL_COLUMN** (expression, optional)

Name of column or expression which return symbol name. Default value: sym.

- **TIME_ASSIGNMENT** (string, optional)

Possible values are _START_TIME, _END_TIME, <field name>, Q_TIME_EXPRESSION, and ONETICK_TIME_EXPRESSION.

 - In the case of _START_TIME and _END_TIME, the tick timestamps are set to the start and end times of the query, respectively.
 - If it is set to a <field name>, the tick timestamps are extracted from that field. Possible kdb types for timestamp fields are timestamp, datetime, and date. The field must be present in the table.
 - If it is set to Q_TIME_EXPRESSION, the tick timestamps are extracted from the kdb-type expression specified in the Q_TIME_EXPRESSION parameter, evaluated on the kdb side. This value is allowed only when QUERY is a plain table name.
 - If it is set to ONETICK_TIME_EXPRESSION, the tick timestamps are extracted from the OneTick [logical expression](_reference/LogicalExpressions.md) specified in the ONETICK_TIME_EXPRESSION parameter, evaluated on the OneTick side. This value is allowed only when QUERY is a qSQL query.

For field names and expressions, only rows whose timestamp is greater than or equal to the start time of the query and less than the end time of the query are propagated.

The default value is _END_TIME.

- **Q_TIME_EXPRESSION** (string, optional)

A kdb-type expression used to compute tick timestamps, evaluated on the kdb side. Allowed only when QUERY is a plain table name.

- **ONETICK_TIME_EXPRESSION** (string, optional)

A OneTick [logical expression](_reference/LogicalExpressions.md) used to compute tick timestamps, evaluated on the OneTick side. Allowed only when QUERY is a qSQL query.

- **FIELDS** (string, optional)

An optional parameter in the following form: FIELD_1 [TYPE_1]=[COLUMN_NAME_1], FIELD_2 [TYPE_2]=[COLUMN_NAME_2], … , FIELD_N [TYPE_N]=[COLUMN_NAME_N] where FIELD_K is name of output field which have TYPE_K is type and value equal to of value of COLUMN_NAME_K column. Type specifier and expression are optional. Expressions can depend from columns of kdb table. Supported types are listed [here](_reference/FieldTypeDeclarations.md).

- **USERNAME** (string, optional)

Username for authentication on the KDB server. If specified, PASSWORD parameter must be also specified.

- **PASSWORD** (string, optional)

Password for authentication on the KDB server. If specified, USERNAME parameter must be also specified.

## Supported Data Types

The following KDB types are currently supported:

| KDB Type | OneTick Type | Size |
|---|---|---|
| boolean | byte | 1 byte |
| byte | byte | 1 byte |
| short | short | 2 bytes |
| int | int | 4 bytes |
| long | long | 8 bytes |
| real | float | 4 bytes |
| float | double | 8 bytes |
| char | string[1] | 1 byte |
| symbol | varstring | variable |
| timestamp | nsectime | 8 bytes |
| date | msectime | 4 bytes |
| datetime | msectime | 8 bytes |
| timespan | long | 8 bytes |
| time | int | 4 bytes |
| guid | string[16] | 16 bytes |
| list of char | varstring | variable |

**Examples**:

Run qSQL query against $table table for given start/end time of query and for symbols listed in the otq query:

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY="update datetime: date+time from select from $table where sym in `$" " vs "$_SYMBOL_NAMES", (date+time) within ($_START_TIME,$_END_TIME)",TIME_ASSIGNMENT=datetime)

   The same query when only a single symbol is queried (e.g. "BIT-F" or "AAPL"):

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY="update datetime: date+time from select from $table where sym=`$"$_SYMBOL_NAMES", (date+time) within ($_START_TIME,$_END_TIME)",TIME_ASSIGNMENT=datetime)

   Raw form (only when the symbol has no special characters, e.g. "AAPL"):

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY="update datetime: date+time from select from $table where sym=`$_SYMBOL_NAMES, (date+time) within ($_START_TIME,$_END_TIME)",TIME_ASSIGNMENT=datetime)

   Note that $table is otq parameter and its value can be specified separately

Run qSQL query against trade table:

READ_FROM_KDB(SERVER_ADDRESS="$ADDRESS",QUERY="select from trade where sym in `$" " vs "$_SYMBOL_NAMES", datetime within ($_START_TIME,$_END_TIME)",TIME_ASSIGNMENT="datetime")

Retrieve data of trades table from localhost:5000 kdb server:

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY=trade,TIME_ASSIGNMENT="_START_TIME")

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY=trade,TIME_ASSIGNMENT="_END_TIME")

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY=trade,TIME_ASSIGNMENT=Q_TIME_EXPRESSION,Q_TIME_EXPRESSION="date+time")

Retrieve only given fields from trades table:

- date columns will be accessible as date field
- New datetime field will values of time column and have nsectime type
- size column will be accessible as size field name and will have SHORT datatype
- price column will be renamed to bid_price

READ_FROM_KDB(SERVER_ADDRESS="localhost:5000",QUERY=trade,TIME_ASSIGNMENT=Q_TIME_EXPRESSION,Q_TIME_EXPRESSION="date+time",FIELDS="date, datetime = time, SHORT size, bid_price = price")

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Parquet, columnar, read
