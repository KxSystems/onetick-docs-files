

Documentation Home

Table of Contents

Introduction

Setup

SQL Syntax

# Introduction

OneTick system can be added as a linked server in MSSQL Management Studio and be queried through ODBC.

# Setup

First, ODBC must be setup for OneTick. Setting up ODBC source is explained here.

In SQL Server Management Studio, while creating the linked server, choose **Microsoft OLE DB Provider for ODBC** and specify the **OneTick DSN** in the "Data source" field.

Since User DSNs are not visible to the SQL Server, while configuring the Linked Server, set the OneTick ODBC DSN to the System DSN, not the User DSN.

# SQL Syntax

OneTick's SQL syntax is explained here.

When querying the linked server, only part of the query is executed against OneTick and then the rest of it is applied to the results. Thus the start and end time conditions of the SQL query may not reach the tick server, which causes an error.
 To avoid this type of errors, queries must be executed using OPENQUERY Transact-SQL function. It returns an object that can be used in place of a table reference in queries.

Here is an example:

```
SELECT *
from OPENQUERY ( ONETICK, '
select TIMESTAMP,PRICE,SIZE,EXCHANGE,TICKER
from OMD.DEMO_L1.TRD
where symbol_name = ''AA''
	AND start_time = ''2003-12-1 9:30 EST5EDT''
	AND end_time = ''2003-12-1 16:30 EST5EDT''')
```

where ONETICK is the linked server name.
