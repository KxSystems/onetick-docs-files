

Documentation Home

Table of Contents

Prerequisites

Setup

Windows

Linux

SQL Syntax

# Prerequisites

- **Oracle Database Installation**

The installation of Oracle Database is required. System administrator privileges are required for this installation.

## Setup

OneTick system can be accessed via Oracle tools by setting up Oracle Generic Connectivity to access OneTick through ODBC. First, ODBC must be setup for OneTick. It is assumed that the ODBC DSN name configured for OneTick is OMD_DSN. For Windows, setting up ODBC source is explained here. For Linux, you must use the method documented below. Generic Connectivity setup is explained below. The Oracle sid associated with the OneTick database with this setup is 'OMD.'

### Windows

Values that need to be modified to match your system appear in bold type.

${ORACLE_HOME}/network/admin/listener.ora needs to have the following section added to SID_LIST:

```
(SID_DESC =
 (SID_NAME = OMD)
 (ORACLE_HOME = <ORACLE_HOME>)
 (PROGRAM = dg4odbc)
 )
```

In the section above, <ORACLE_HOME> must point to %ORACLE_HOME%.

${ORACLE_HOME}/network/admin/tnsnames.ora needs to have the following section added:

```
OMD =
 (DESCRIPTION =
 (ADDRESS = (PROTOCOL = TCP)(HOST = <host>)(PORT = 1521))
 (CONNECT_DATA =
 (SERVICE_NAME = OMD)
 )
 (HS=ok)
 )
```

where <host> should be replaced by the host name of the computer that runs Oracle server.

%ORACLE_HOME%/hs/admin/initOMD.ora will have the following contents:

```
#
# HS init parameters
#
HS_FDS_CONNECT_INFO = OMD_DSN
HS_FDS_TRACE_LEVEL = ON
HS_FDS_TIMESTAMP_MAPPING = CHAR
```

## Linux

Values that need to be modified to match your system appear in bold type.

${ORACLE_HOME}/network/admin/listener.ora needs to have the following section added to SID_LIST:

```
(SID_DESC =
 (SID_NAME = OMD)
 (ORACLE_HOME = <ORACLE_HOME>)
 (ENVS=LD_LIBRARY_PATH=<ONE_TICK_ROOT>/one_market_data/one_tick/bin)
 (PROGRAM = dg4odbc)
 )
```

In the section above, ORACLE_HOME must point to ${ORACLE_HOME} and <ONE_TICK_ROOT> is the root of the OneTick distribution.

${ORACLE_HOME}/network/admin/tnsnames.ora needs to have the following section added:

```
OMD =
 (DESCRIPTION =
 (ADDRESS = (PROTOCOL = TCP)(HOST = <host>)(PORT = 1521))
 (CONNECT_DATA =
 (SERVICE_NAME = OMD)
 )
 (HS=ok)
 )
```

where <host> should be replaced by the host name of the computer that runs Oracle server.

${ORACLE_HOME}/hs/admin/initOMD.ora will have the contents like shown below:

```
#
# HS init parameters
#
HS_FDS_CONNECT_INFO = "DSN=OMD_DSN;Context=REMOTE"
HS_FDS_TRACE_LEVEL = ON
HS_FDS_TIMESTAMP_MAPPING = CHAR
HS_FDS_TRACE_FILE_NAME=/home/oracle/tmp/trace.txt
HS_FDS_SHAREABLE_NAME = /usr/lib/libodbc.so

#
# ODBC specific environment variables
#

set ODBCINI=/home/user/OMD/client_data/config/odbc_ini.txt
set ONE_TICK_CONFIG=/home/user/OMD/client_data/config/one_tick_config.txt
```

HS_FDS_TRACE_FILE_NAME, ODBCINI, and ONE_TICK_CONFIG must point to where the trace file, odbc_ini.txt and one_tick_config.txt are located. odbc_ini.txt and one_tick_config.txt should be stored in <OMD_DIR>/client_data/config.

odbc_ini.txt will have the following contents:

```
[ODBC Data Sources]
OMD1=One Market data ODBC driver

[OMD_DSN]
Driver=<ONE_TICK_ROOT>/one_market_data/one_tick/bin/omdodbc.so
Description=One Market data ODBC driver
```

In the example above, <ONE_TICK_ROOT> must point to the OneTick distribution.

# SQL syntax

OneTick's SQL syntax is explained here. Oracle requires SQL queries to comply with certain requirements. You can ignore them if you execute SQL queries via the DBMS_HS_PASSTHROUGH package.

 - In the FROM clause, table names are specified as DB.TICKTYPE@OMD. Example: DEMO_L1.TRD@OMD.
 - When specifying the start/end interval for a join query, 'timestamp' has to be qualified with a table name. Specifying any of the tables that appear in the FROM clause will work.
 - Oracle tools don't allow using non-standard built-in functions, so we can't easily use 'sametime' and the like. OneTick has a workaround for this: 'omd_pass: ' syntax (see OneTick SQL syntax for details on using this). However, this alone doesn't resolve the problem. Internally, Generic Connectivity assigns its own aliases to the tables that we name in the FROM clause. So, if we enter 'FROM DEMO_L1.TRD trd, DEMO_L1.QTE qte, Generic Connectivity invokes ODBC with 'FROM DEMO_L1.TRD A2, DEMO_L1.QTE A1'. It will also replace all aliases in the query, except those that live in the omd_pass literal. This will lead to an error. Therefore, inside omd_pass, tables should be referenced by their ordinal numbers, using the $n syntax. Here's an example:

```
select *
fromDEMO_L1.TRD@OMD trd, DEMO_L1.QTE@OMD qte
where trd.symbol_name = 'A' and qte.symbol_name = 'A'
 and trd.exchange = qte.exchange
 and trd.timestamp >= '2003-12-01 9:30 EST5EDT'
 and trd.timestamp < '2003-12-01 10:00 EST5EDT'
 and

'omd_pass: sametime_as_existing($1.timestamp,$2.timestamp,0) = TRUE' != ''
```
