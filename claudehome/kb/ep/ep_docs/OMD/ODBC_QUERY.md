---
name: ODBC_QUERY
kind: event_processor
category: Other
source: ep_guide/EP/OMD/ODBC_QUERY.htm
---

# ODBC_QUERY

**Type:** Other

**Description:** Queries an ODBC data source and propagates the resulting set of tuples as a time series of ticks. A time series is generated for every symbol of the graph/chain query and the symbol can be passed down to SQL (see SQL parameter description below ). If an attribute with the name TIMESTAMP is present in the input schema, it is assumed to be of either SQL DATE or SQL TIMESTAMP type, in which case output tick timestamps will carry values of that field and the field itself will not be propagated. If such a field is absent, output tick timestamps will be equal to query end time. Separate ODBC connection will be created for each symbol in case of merging/joining results of OMD::ODBC_QUERY with other streams of data or with another instance of OMD::ODBC_QUERY EP. To avoid this and have a single connection per thread, PRESORT EP can be placed before the EP where the results of OMD::ODBC_QUERY (and possibly of other EPs placed after it, on the same query branch), get merged/joined with some other query branch or get merged/joined with other symbols.

To be able to run it, you need to have a ODBC driver manager available on your box (comes with Windows OS; unixodbc package may need to be installed on UNIX OS).

Also, the following entry needs to be added to the main configuration file:

LOAD_ODBC_UDF=true

Python class name: Omd_odbcQuery

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **DSN** (string)

The name of an ODBC DSN to query.

- **CONNECTION_STRING** (string)

Connection string which should be used, to connect to ODBC driver.
 If this parameter is used; DSN, USER, PASSWORD parameters should be empty and the AUTHENTICATION_TYPE parameter should be empty, or set to its default value (i.e., Username/Password).

- **AUTHENTICATION_TYPE** (string)

Possible values:

 1. **System.** In this case a trusted connection to a data source will be used. If authentication is enabled in the server configuration file (see the OneTick Installation and Administration Guide for details), the client will be authenticated and the client's credentials will be used for connection; otherwise, server credentials will be used.
 2. **Username/Password.** The specified username and password will be used to connect to the data source.

Default: Username/Password

- **USER** (string)

The connection user name (optional). Ignored if AUTHENTICATION_TYPE is System.
 Default: EMPTY

- **PASSWORD** (string)

The connection password (optional). Ignored if AUTHENTICATION_TYPE is System.
 Default: EMPTY

- **SQL** (string)

A query in SQL language, which may optionally contain parameter placeholders. There are 3 types of placeholders: <_SYMBOL_NAME>, <_START_TIME>, and <_END_TIME>. Whenever specified, <_SYMBOL_NAME> will be replaced by the pure symbol name part of the query (e.g., when querying 2 symbols TAQ::MSFT and TAQ::CSCO, <_SYMBOL_NAME> will be replaced by MSFT and CSCO one after another). <_START_TIME> and <_END_TIME> will be replaced either by values of expression-parameters **START_TIME_EXPR** and **EXD_TIME_EXPR** (see below), or by SQL timestamp literals (in the form of 'YYYY-MM-DD HH:MM:SS.sss TIMEZONE') specifying query start and end times, respectively, with non-empty values of **START_TIME_EXPR** and **EXD_TIME_EXPR** taking precedence.

- **SYMBOLOGY** (string)

SYMBOLOGY of symbol names (values of SYMBOL_NAME field) of the data source. If specified, <_SYMBOL_NAME> placeholder in sql query will be replaced with mapping of the symbol name of the query for provided symbology. Specified symbology will be propagated to outputs of this event processor.

- **ALLOW_UNORDERED_TICKS** (Boolean)

If set to true, other EPs will be notified that OMD::ODBC_QUERY will send ticks unordered by timestamp, so they can throw if they require time-ordered ticks.

If set to false, OMD::ODBC_QUERY will complain when ticks unordered by timestamp arrive.
 Default: false

- **PRESERVE_UNICODE_FIELDS** (string)

By default ODBCQuery queries all data as ANSI, ODBC Driver Manager then tries to convert Unicode characters to ANSI. This parameter is a comma-separated list of fields, which have Unicode types in the data source and will be propagated without conversion. UNICODE_CHAR_TYPE field property will be set to UCS-2 for these fields.
 Default: EMPTY

- **NUMERIC_SCALE** (int)

Scale(number of digits after the decimal point) for SQL_NUMERIC and SQL_DECIMAL columns. Precision(maximum number of digits) is always set to 34.
 Default: 8

- **TZ** (string)

The time zone used to interpret SQL DATE and TIMESTAMP attributes.
 Default: Local time zone

- **START_TIME_EXPR** (expression)

A constant expression used to replace the <_START_TIME> placeholder in an SQL query. It can be constructed using standard arithmetic operators: *+, -, *, /.* In constructing the expression, one can use comparison operators =, !=, <, <=, >, and >= as well as Boolean operators AND, OR, NOT (*true* evaluates to 1 and *false* to 0). Also, OneTick built-in functions can be used in the expression (see [Catalog of Built-in functions](../_reference/BuiltIn.md) for details).

The double and decimal values will be treated as YYYYMMDDHHmmss[.nanoseconds] if possible(the time zone will be considered the local time zone), otherwise as UNIX milliseconds (dropping the fractional part).
 Datetime will be considered with nanosecond precision.
 Integer values will be treated as UNIX milliseconds.
 String values will be processed as is (you can even pass expressions in string form). Supported time values are described in the Specifying query start and end times and the symbol date section of OneTick SQL Access document.

You can also use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](../_reference/Pseudo-fields.md) document).
 Default: EMPTY

- **END_TIME_EXPR** (expression)

A constant expression used to replace <_END_TIME> placeholder in an SQL query. It can be constructed using standard arithmetic operators: +, -, *, /. In constructing the expression, one can use comparison operators =, !=, <, <=, >, and >= as well as Boolean operators AND, OR, NOT (*true* evaluates to 1 and *false* to 0). Also, OneTick built-in functions can be used in the expression (see [Catalog of Built-in functions](../_reference/BuiltIn.md) for details).

The processing of values is the same as for **START_TIME_EXPR**.

You can also use pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](../_reference/Pseudo-fields.md) document).
 Default: EMPTY

- **APPLY_SYMBOL_NAME_HISTORY** (Boolean)

If set to false, OMD::ODBC_QUERY will not take into account the symbol name history when substituting the SQL query with actual symbol names.

If set to true, OMD::ODBC_QUERY will resolve symbol name changes according to the reference data by substituting the SQL query accordingly, provided the symbol date is specified and the SQL query contains all three placeholders _SYMBOL_NAME, _START_TIME, _END_TIME.

Note that ODBC data source needs to support "UNION ALL" syntax for this functionality to work.

Default: FALSE

**Examples:**

Retrieves closing prices of securities as of 20031201:

OMD::ODBC_QUERY(DSN='DAILY_DB',USER=",PASSWORD=",SQL='SELECT CLOSING_PRICE FROM DAILY_INFO WHERE SYMBOL_NAME='<_SYMBOL_NAME>' AND EFFECTIVE_DATE=20031201,TZ='GMT',START_TIME_EXPR=",END_TIME_EXPR=")

Retrieves FX rates from GBP to USD in between 1 hour before query start time and query end time. Query start and end times are formatted as SQL timestamp literals when being used as placeholder replacements.

OMD::ODBC_QUERY(DSN='FX',USER=",PASSWORD=",SQL='SELECT RATE FROM FX_RATES WHERE ID='GBP/USD' AND TIMESTAMP >= '<_START_TIME>' AND TIMESTAMP < '<_END_TIME>',TZ='GMT',START_TIME_EXPR='TIME_FORMAT("%Y-%m-%d %H:%M:%S.%q",_START_TIME-3600000) + "GMT"',END_TIME_EXPR=' TIME_FORMAT("%Y-%m-%d %H:%M:%S.%q",_END_TIME) + "GMT"')

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Data.Access, ODBC data, query, external, source
