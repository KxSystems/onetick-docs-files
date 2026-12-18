---
name: WRITE_TO_ODBC
kind: event_processor
category: Other
source: ep_guide/EP/OMD/WRITE_TO_ODBC.htm
---

# WRITE_TO_ODBC

**Type:** Other

**Description:** Writes the input tick series to an ODBC-supported database.

To be able to run it, you need to have an ODBC driver manager available on your box (comes with Windows OS; unixodbc package may need to be installed on UNIX OS).

In addition, the following entry needs to be added to the main configuration file:

LOAD_ODBC_UDF=true

Supports transactions. If transactions are enabled all the changes in the transaction interval will we rolled back in case of any error in the query.

Python class name: Omd_writeToOdbc

**Input:** A time series of ticks.

**Output:** A time series of ticks or none.

**Parameters:**

- **DSN** (string)

The name of an ODBC DSN to query.

- **CONNECTION_STRING** (string)

Connection string that should be used to connect to the ODBC driver.
 If this parameter is used, the DSN, USER, PASSWORD parameters should be empty and the AUTHENTICATION_TYPE parameter should be empty, or set to its default value (i.e., Username/Password).

- **AUTHENTICATION_TYPE** (string)

Possible values:

 1. **System:** In this case, a trusted connection to the ODBC driver will be used. If authentication is enabled in the server configuration file (see the OneTick Installation and Administration Guide for details), the client will be authenticated and the client's credentials will be used for connection; otherwise, server credentials will be used.
 2. **Username/Password:** The specified username and password will be used to connect to the ODBC driver.

Default: Username/Password

- **USER** (string)

The connection user name (optional). Ignored if AUTHENTICATION_TYPE is System.
 Default: EMPTY

- **PASSWORD** (string)

The connection password (optional). Ignored if AUTHENTICATION_TYPE is System.
 Default: EMPTY

- **TABLE** (string)

Table to insert into. The value of this parameter should be a fully qualified table name, i.e., should include database name, owner, etc.

- **FIELDS** (string)

Fields to insert. Field names must match the attributes of an input tick and match the fields in the table they are inserted into(also by case if the ODBC data source is case sensitive). Table fields must have sufficient size but their types can be different from the types of the fields in the tick. If type conversion is possible it will be performed. If this parameter is empty, all attributes of an input tick will be inserted. If "TIMESTAMP" is present in the field list, the value will be taken from a tick field if such field is present, primary tick timestamp will be used otherwise.
 Default: EMPTY

- **PROPAGATE_TICKS** (Boolean)

Switches propagation of the ticks. If set to true, ticks will be propagated.
 Default: true

- **TZ** (string)

Destination time zone used to convert time and date fields of the tick.
 Default: GMT

- **MAX_VARLEN_DATA_LENGTH** (int)

Some ODBC data sources require specifying maximum length of variable length fields. A check will be performed, if the driver does need this value all variable length values larger than the specified value will be truncated. If the driver doesn't need the maximum length this parameter will be ignored.
 Default: 0

- **TRANSACTION_INTERVAL_UNITS** (enumerated type)

 -

Specifies the units for the size of the transaction interval. The units can be either SECONDS, TICKS, FLEXIBLE, NONE.

 - When the units are set to SECONDS, input tick series must be sorted by timestamp. Only one input stream is allowed, use MERGE in case of multiple symbols.
 - Units can't be set to TICKS for historical queries.
 - When the units are set to FLEXIBLE, TRANSACTION_BOUNDARY_CRITERIA can be specified. Only one input stream is allowed, use MERGE in case of multiple symbols.
 - When set to NONE, transactions are disabled, TRANSACTION_BOUNDARY_CRITERIA must be empty and TRANSACTION_INTERVAL set to 0 in that case.

Default: SECONDS

- **TRANSACTION_INTERVAL** (seconds/ticks)

Determines the length of each transaction (seconds or ticks, depending on value of TRANSACTION_INTERVAL_UNITS). If TRANSACTION_INTERVAL is set to 0, all the ticks will be submitted in a single transaction.

 - If TRANSACTION_INTERVAL_UNITS is set to **SECONDS**, the transactions are defined by a [start_time, end_time] pairs of timestamps, where end_time is greater than start time by the specified amount of seconds.
 Whenever the timestamp of the received tick is out of this time range, the transaction is committed and a new one is started.
 - If TRANSACTION_INTERVAL_UNITS is set to **TICKS**, the transaction size is defined by the *n* number of ticks. Each transaction, except the last one, will contain *n* ticks. The last transaction can contain less than *n* ticks.

- **TRANSACTION_BOUNDARY_CRITERIA** (expression)

This specifies criteria for when to commit a transaction. Expression is built with Boolean operators AND, OR, and NOT. Accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are not quoted, are case sensitive, and have to be present in the tick. String literals must be surrounded by single or double quotes.

The special field TIMESTAMP can be used in WHERE. It represents the value of the tick timestamp.

In addition, WHERE accepts OneTick built-in functions (see [Catalog of Built-in functions](../_reference/BuiltIn.md) for details). Also, OneTick event processors that act as a filter can be used.

Fields of preceding ticks (those that already arrived) can also be involved in computations. In such cases, field names are followed by a negative integer index in square brackets, specifying how far to look back (e.g., PRICE[-1], SIZE[-3], etc.). The expression can involve state variables.

The following special attributes can be used in TRANSACTION_BOUNDARY_CRITERIA:

 - **TIMESTAMP**

The value of the tick timestamp.

 - **_START_TIME**

The query start time. The start time for a query for a given day when apply times daily flag is set.

 - **_END_TIME**

The query end time. The end time for a query for a given day when apply times daily flag is set.

- **BOUNDARY_TICK_TRANSACTION** (NEW/PREVIOUS)

Default: NEW

If BOUNDARY_TICK_TRANSACTION is set to PREVIOUS:

 - When TRANSACTION_INTERVAL_UNITS is set to FLEXIBLE, the tick that matches the criteria and thus causes the commit of current transaction and start of a new one belongs to the transaction being committed.
 - When TRANSACTION_INTERVAL_UNITS is set to SECONDS, the tick timestamp of which is equal to the end time of transaction interval belongs to the transaction being committed.

If BOUNDARY_TICK_TRANSACTION is set to NEW:

 - When TRANSACTION_INTERVAL_UNITS is set to FLEXIBLE, the tick that matches the criteria will be the last tick in current transaction.
 - When TRANSACTION_INTERVAL_UNITS is set to SECONDS, the tick timestamp of which is equal to the end time of transaction interval will be the last tick in current transaction.

- **NUMERIC_SCALE** (int)

Scale(number of digits after the decimal point) for the OT_DECIMAL128 fields. Precision(maximum number of digits) is always set to 34.
 Default: 8

**Examples:**

In this example, PRICE and SIZE fields of the ticks are written into the [output_table] table of [master] database, variable length values are limited to 120 bytes, transactions are committed each 5 minutes and the tick with boundary timestamp is included in the previous transaction:

OMD::WRITE_TO_ODBC(DSN="DEST_DSN",AUTHENTICATION_TYPE="System",TABLE="[master].[dbo].[output_table]",FIELDS="PRICE,SIZE",MAX_VARLEN_DATA_LENGTH="120",TRANSACTION_INTERVAL_UNITS="SECONDS",TRANSACTION_INTERVAL="300", BOUNDARY_TICK_TRANSACTION="PREVIOUS")

Same example with disabled transactions:

OMD::WRITE_TO_ODBC(DSN="DEST_DSN",AUTHENTICATION_TYPE="System",TABLE="[master].[dbo].[output_table]",FIELDS="PRICE,SIZE",MAX_VARLEN_DATA_LENGTH="120",TRANSACTION_INTERVAL_UNITS="NONE")

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, ODBC data, query, external, write
