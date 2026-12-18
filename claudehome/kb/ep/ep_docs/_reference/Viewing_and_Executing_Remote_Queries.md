---
name: Viewing_and_Executing_Remote_Queries
kind: reference
category: Guide
source: ep_guide/EP/Viewing_and_Executing_Remote_Queries.htm
---

# Viewing_and_Executing_Remote_Queries

﻿

Table of contents

Introduction

Prerequisites

Specifying an explicit server

Using the OneTick Display GUI

Using the ODBC Client

Using Command Line Tools

Using the API

# Introduction

The OneTick Remote Queries feature allows a user to view and execute remote queries using the OneTick Display GUI, an ODBC client, or the command line tools (tickdb_query.exe, omdsql.exe).

# Prerequisites

To enable the Remote Queries feature, a user must have permission to execute the following EPs on the server side:

- **OTQ_QUERY** - This EP permits the execution of queries available on the remote host only in the directories allowed by this EP's section in the ACL file. For example:

```
<ep id="OTQ_QUERY">
 <allow role="developers" directories="/home/developer;/work" path_separator=";"/>
</ep>
```

It also allows the user who is assigned the developers role to execute only the .otq files located in the /home/developer and /work directories (and their subdirectories).

- **DIRECTORY_LISTING** - This EP permits viewing a list of queries available on the remote host only in the directories allowed by this EP's section in the ACL file. For example:

```
<ep id="DIRECTORY_LISTING">
 <allow role="developers" directories="/home/developer;/work" path_separator=";"/>
</ep>
```

It also allows the user who is assigned the developers role to see only the .otq files located in the /home/developer and /work directories (and their subdirectories).

Note that the OTQ_FILE_PATH parameter in the server's main configuration file contains a list of directories that are visible to the tick server and consequently to the Remote Queries feature.

- **WRITE_TEXT** - In order to modify remote queries, the WRITE_TEXT EP should be correspondingly configured in the access control file; as by default, users are not allowed to use it to write into server directories. See the Access Control section of the [WRITE_TEXT](../WRITE_TEXT.md) EP's guide for more details.

# Specifying an explicit server

When you want to override the location of the database implied by the current locator, or to access a database on a server not specified in the locator, you can explicitly specify the server as follows:

[<symbology>::]REMOTE@<host>:<port>:<DBNAME>::<symbol_name>

# Using the OneTick Display GUI

You can open a remote query in the GUI via **File, Open Query File From Remote Location**. From the **Open file from remote location** window that appears, select an individual .otq file to run a query from (if it contains multiple queries, a list of queries to choose from will be shown).

Alternatively you can nest a remote query into your open query (local or remote) by clicking **F2, Select OTQ, Remote.**

Note that an alternative syntax that can be used:

remote://<DBNAME>::[full/or/relative/path/]myotq.otq::Graph_1

The absolute or relative path in square brackets is arbitrary if the query resides in the directory that is part of the OTQ_FILE_PATH. In that case, the URL becomes even simpler:

remote://<DBNAME>::myotq.otq::Graph_1

If you are writing a query that will need to work in different environments (Dev, UAT, Prod) it will make more sense to use the remote://DBsyntax rather than the remote://REMOTE@host:port syntax, because your environments are likely located on different hosts and hence you will be forced to change Query URIs when moving queries from one environment to another. Using remote://DB syntax solves that problem.

However, the Open file from remote location window only shows the remote://REMOTE@host:portsyntax, so before clicking Open to open or nest a remote query, make sure you change the URI (listed in the text box at the bottom of the window) to something like the following:

remote://DEMO_L1::bats_daily_db_checks.otq

Alternatively, you could create a dummy OneTick DB, called, for example, QUERIES, and define it in all environments and use that DB in the URI. If you decide to follow that route, do not forget that the DB definition in the locator has to span the correct time range, and if you use access control, the permission for the pseudo DB needs to be set in the ACL file.

# Using the ODBC Client

The simplest way to use the remote query via ODBC is to invoke the query from Microsoft Excel. (Note however that Excel is a 32-bit application, even on Windows 64, so for it to work with OneTick ODBC, you need to install a 32-bit OneTick build, a 32-bit ODBC OneTick driver, and a DSN based on that driver.)

To create a connection to a remote OneTick server in Excel, do the following:

1. In Excel go to **Data, From Other Sources, From Data Connection Wizard**.
2. From the dialog box that appears select **OMD ODBC** from the data source list and click **Next**.
3. In the **Connect to ODBC Data Source** window select **OMD DSN** and click **Next**.
4. After a few moments the **Select Database and Table** window will appear. Deselect the **Connect to a specific table** check box and click **Next**.
5. On the **Save Data Connection File and Finish** window click **Finish**.
6. On the **Select Table** window that appears click **OK**.
7. On the **Import Data** window click **Properties** and click the **Definition** tab. Then copy and paste the following SQL statement (to open the server-based OTQ file from Excel using ODBC) into the **Command** text box and edit accordingly:

SELECT * FROM "OMD"."OTQ_FILES"."remote://REMOTE@{host}:{port}::{/full/or/relative/path/to}/{otq file without the otq extension}::{query_name}"

8. Click **OK**. Then on the **Import Data** dialog box, click **OK** again.
9. On the three subsequent dialog boxes click **Yes, Yes,** and **OK**, respectively. The query will be executed and data will appear in the Excel worksheet.

The following is an example of the SQL statement necessary for step 7 above:

SELECT * FROM "OMD"."OTQ_FILES"."remote://REMOTE@localhost:40062::/home/kirill/work/OMD/one_market_data/one_tick/docs/otqs/access_info_examples::Graph_1"

Alternatively, the following syntax will also work:

SELECT * FROM "OMD"."OTQ_FILES"."remote://QUERIES::access_info_examples::Graph_1"

# Using Command Line Tools

Below is an example remote query run at the command prompt.

```
C:>tickdb_query.exe -context REMOTE -otq_file remote://REMOTE@localhost:40001::C:/Temp/compute-numticks.otq
TIMESTAMP,NUM_TICKS.VALUE,EXCHANGE,DEMO_L1::A,COMPUTE
1070312400000,104.000000,B,DEMO_L1::A,COMPUTE
1070312400000,1.000000,C,DEMO_L1::A,COMPUTE
1070312400000,168.000000,M,DEMO_L1::A,COMPUTE
1070312400000,2175.000000,N,DEMO_L1::A,COMPUTE
1070312400000,44.000000,P,DEMO_L1::A,COMPUTE
1070312400000,442.000000,T,DEMO_L1::A,COMPUTE
```

# Using the API

Below is an example remote query run via the Java API.

```
C:\OMD\one_market_data\one_tick\examples\java>run_example.bat OtqQueryExample -context REMOTE -otq_file remote://REMOTE@localhost:40001::C:/Temp/compute-numticks.otq
C:\OMD\one_market_data\one_tick\examples\java>javac -classpath .;../../bin/jomd.jar OtqQueryExample.java
C:\OMD\one_market_data\one_tick\examples\java>java -classpath .;../../bin/jomd.jar OtqQueryExample -otq_file remote://RE
MOTE@localhost:40001::C:/Temp/compute-numticks.otq -context REMOTE
Options:
context = REMOTE
timezone = GMT
otq_file = remote://REMOTE@localhost:40001::C:/Temp/compute-numticks.otq
 Processing callback label COMPUTE
 Processing symbol name DEMO_L1::A
 Processing tick_type TRD
 Processing tick descriptor
 NUM_TICKS.VALUE type: TYPE_DOUBLE size: 8
 EXCHANGE type: TYPE_STRING size: 1
 Processing tick: 12/01/2003 21:00:00.000 COMPUTE DEMO_L1::A 104.0 B
 Processing tick: 12/01/2003 21:00:00.000 COMPUTE DEMO_L1::A 1.0 C
 Processing tick: 12/01/2003 21:00:00.000 COMPUTE DEMO_L1::A 168.0 M
 Processing tick: 12/01/2003 21:00:00.000 COMPUTE DEMO_L1::A 2175.0 N
 Processing tick: 12/01/2003 21:00:00.000 COMPUTE DEMO_L1::A 44.0 P
 Processing tick: 12/01/2003 21:00:00.000 COMPUTE DEMO_L1::A 442.0 T
Done DEMO_L1::A
```

The above is a standard way to invoke OtqQueryExample. The only difference is that the -otq_query takes the remote query IRI instead of the path to the local .otq file. And, of course, the remote URI can be both in the "remote::/{DB}" or "remote::{host}:{port}" form.

The above example simply constructs a standard OtqQuery object as follows:

OtqQuery otq_query = new OtqQuery(value);

where "value" is a string containing the remote URI:

remote://REMOTE@localhost:40001::C:/Temp/compute-numticks.otq
