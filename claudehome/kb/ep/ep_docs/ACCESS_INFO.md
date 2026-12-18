---
name: ACCESS_INFO
kind: event_processor
category: Other
source: ep_guide/EP/ACCESS_INFO.htm
---

# ACCESS_INFO

**Type:** Other

**Description:** Shows access information of different OneTick components. Different options suggest different components. All output ticks have the timestamp of the query start time.

Python class name: AccessInfo

**Input:** No input (this EP is a data source and should be the root of the graph).

**Output:** A tick for each entry of each component.

**Parameters:**

- **INFO_TYPE** (enumerated)

This parameter specifies the component to get access information about. Possible options are DATABASES, DATABASES_INCLUDING_DERIVED, FEATURES, EVENT_PROCESSORS, RESOURCES, VARIABLES, PATHS, and ROLES:

 - **DATABASES**

If the SHOW_FOR_ALL_USERS option is not specified, then EP shows the list of databases to which the user has access. In this case, if the DEEP_SCAN is also set, the output ticks have the following fields to indicate the access level for each database on each host, for each applicable time interval:

 - DB_NAME
 - READ_ACCESS
 - WRITE_ACCESS
 - MIN_AGE_SET
 - MIN_AGE_MSEC
 - MAX_AGE_SET
 - MAX_AGE_MSEC
 - MIN_START_DATE_SET
 - MIN_START_DATE_MSEC
 - MAX_END_DATE_SET
 - MAX_END_DATE
 - MAX_QUERY_DURATION_SET
 - MAX_QUERY_DURATION
 - MIN_AGE_DB_DAYS
 - MAX_AGE_DB_DAYS_SET
 - CEP_ACCESS
 - MEMDB_ACCESS
 - SERVER_ADDRESS
 - INTERVAL_START
 - INTERVAL_END
 - GUI_VISIBLE

Output example:

```
DB_NAME,READ_ACCESS,WRITE_ACCESS,MIN_AGE_SET,MIN_AGE_MSEC,MAX_AGE_SET,MAX_AGE_MSEC,MIN_START_DATE_SET,MIN_START_DATE_MSEC,MAX_END_DATE_SET,MAX_END_DATE,MAX_QUERY_DURATION_SET,MAX_QUERY_DURATION,MIN_AGE_DB_DAYS,MAX_AGE_DB_DAYS_SET,CEP_ACCESS,MEMDB_ACCESS,SERVER_ADDRESS,INTERVAL_START,INTERVAL_END,GUI_VISIBLE
 CTF,1,0,0,0,0,0,0,0,0,0,1,000000003000,,0,1,0,Milkyway2:36142,315532800000,1577836800000,1
 A,1,1,0,0,0,0,1,978307200000,0,0,0,000000000000,,1,0,0,Milkyway2:45013,315532800000,946684800000,1
 D,0,0,0,0,0,0,0,0,1,1577836800000,1,000100000000,,0,0,0,Milkyway2:43393,1262304000000,1577836800000,0
```

When DEEP_SCAN is not set, the output ticks have the following fields to indicate the access level of each database in the host where the query will run.

 - DB_NAME
 - READ_ACCESS
 - WRITE_ACCESS
 - MIN_AGE_SET
 - MIN_AGE_MSEC
 - MAX_AGE_SET
 - MAX_AGE_MSEC
 - MIN_START_DATE_SET
 - MIN_START_DATE_MSEC
 - MAX_END_DATE_SET
 - MAX_END_DATE
 - MAX_QUERY_DURATION_SET
 - MAX_QUERY_DURATION
 - MIN_AGE_DB_DAYS
 - MAX_AGE_DB_DAYS_SET
 - CEP_ACCESS
 - MEMDB_ACCESS

Output example:

```
DB_NAME,READ_ACCESS,WRITE_ACCESS,MIN_AGE_SET,MIN_AGE_MSEC,MAX_AGE_SET,MAX_AGE_MSEC,MIN_START_DATE_SET,MIN_START_DATE_MSEC,MAX_END_DATE_SET,MAX_END_DATE,MAX_QUERY_DURATION_SET,MAX_QUERY_DURATION,MIN_AGE_DB_DAYS,MAX_AGE_DB_DAYS_SET,CEP_ACCESS,MEMDB_ACCESS
 A,1,1,0,0,1,2147483647000,0,0,0,0,1,000000003000,-10,1,0,0
 B,0,0,0,0,1,2147483647000,0,0,0,0,1,000000003000,-10,1,0,0
```

If the SHOW_FOR_ALL_USERS option is specified, then the EP shows database information from the access control file (for all databases from access control file, and not from the locator). The DEEP_SCAN option is not allowed in this case. The output ticks will have the following fields to indicate the access level of each database for each role in the host where the query will run:

 - DB_NAME
 - READ_ACCESS
 - WRITE_ACCESS
 - MIN_AGE_SET
 - MIN_AGE_MSEC
 - MAX_AGE_SET
 - MAX_AGE_MSEC
 - MIN_START_DATE_SET
 - MIN_START_DATE_MSEC
 - MAX_END_DATE_SET
 - MAX_END_DATE
 - MAX_QUERY_DURATION_SET
 - MAX_QUERY_DURATION
 - MIN_AGE_DB_DAYS
 - MAX_AGE_DB_DAYS_SET
 - CEP_ACCESS
 - MEMDB_ACCESS
 - ROLE

Output example:

```
DB_NAME,READ_ACCESS,WRITE_ACCESS,MIN_AGE_SET,MIN_AGE_MSEC,MAX_AGE_SET,MAX_AGE_MSEC,MIN_START_DATE_SET,MIN_START_DATE_MSEC,MAX_END_DATE_SET,MAX_END_DATE,MAX_QUERY_DURATION_SET,MAX_QUERY_DURATION,MIN_AGE_DB_DAYS,MAX_AGE_DB_DAYS_SET,CEP_ACCESS,MEMDB_ACCESS,ROLE
 A,1,1,0,0,1,2147483647000,0,0,0,0,1,000000003000,-10,1,0,0,admin
 B,1,1,0,0,1,2147483647000,0,0,0,0,1,000000003000,-10,1,0,0,admin
 A,1,1,0,0,1,2147483647000,0,0,0,0,1,000000003000,-10,1,0,0,moderator
 A,1,0,0,0,1,2147483647000,0,0,0,0,1,000000003000,-10,1,0,0,dev
```

 - **DATABASES_INCLUDING_DERIVED**

Same as DATABASES, except that output produced for this option also includes information for derived databases.

 - **FEATURES/EVENT_PROCESSORS**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the list of allowed features/event_processors for the current user. The following output tick fields indicate the properties and values of an item along with the role with which access is granted:

 - FEATURE_NAME/EP_NAME
 - PROPERTY
 - VALUE
 - ROLE

 The EP also shows item level default parameters with the OTHER role name. In addition, the EP also adds a tick per feature/event_processor with PROPERTY=ACCESS, VALUE=allowed/denied, and ROLE="".

Output example:

```
TIMESTAMP,EP_NAME,PROPERTY,VALUE,ROLE,LOCAL::,ACCESS_INFO1070289000000,CODE,ACCESS,allowed,,LOCAL::,ACCESS_INFO1070289000000,CODE,LANGUAGES,C++,OTHER,LOCAL::,ACCESS_INFO1070289000000,CODE,LANGUAGES,Perl,dev,LOCAL::,ACCESS_INFO......TIMESTAMP,FEATURES_NAME,PROPERTY,VALUE,ROLE,LOCAL::,ACCESS_INFO1070289000000,CONFIG_CHANGE,ACCESS,allowed,,LOCAL::,ACCESS_INFO1070289000000,CONFIG_CHANGE,PARAM1,value1,OTHER,LOCAL::,ACCESS_INFO1070289000000,CONFIG_READ,ACCESS,allowed,,LOCAL::,ACCESS_INFO1070289000000,CONFIG_READ,ALLOWED_DIRS,D:/moderator,dev,LOCAL::,ACCESS_INFO
```

If SHOW_FOR_ALL_USERS is set, the EP shows the FEATURES/EVENT_PROCESSORS specified in the access control file for all roles. The following output tick fields indicate the category of the parameters for each item along with the role with which access is granted:

 - FEATURE_NAME/EP_NAME
 - PARAMETERS
 - ROLE

 For each feature and event processor listed in the access control file, the EP also shows the default item level parameters with the OTHER role name. In addition, for each event processor that is represented in the access control file only through its item-level entry that does not carry any item-level parameters, and with no role-level entries, ACCESS_INFO EP outputs a tick with the event processor's name, empty value of parameters, and role NONE.

Output example:

```
TIMESTAMP,EP_NAME,PARAMETERS,ROLE,LOCAL::,ACCESS_INFO1070289000000,CODE,"LANGUAGES=C++",OTHER,LOCAL::,ACCESS_INFO1070289000000,CODE,"LANGUAGES=Java,C++,Perl",admin,LOCAL::,ACCESS_INFO1070289000000,CODE,"LANGUAGES=Perl",dev,LOCAL::,ACCESS_INFO......TIMESTAMP,FEATURES_NAME,PARAMETERS,ROLE,LOCAL::,ACCESS_INFO1070289000000,CONFIG_CHANGE,"PARAM1=value1",OTHER,LOCAL::,ACCESS_INFO1070289000000,CONFIG_CHANGE,"PARAM2=value2,PARAM3=value3",admin,LOCAL::,ACCESS_INFO1070289000000,CONFIG_CHANGE,,moderator,LOCAL::,ACCESS_INFO1070289000000,CONFIG_READ,"ALLOWED_DIRS=D:/dev,D:/moderator",admin,LOCAL::,ACCESS_INFO
```

 - **RESOURCES/VARIABLES**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the RESOURCES/VARIABLES specified in the access control file for the current user. The following output tick fields indicate the category of an item and its properties and values along with the role with which access is granted:

 - RESOURCE_NAME/VARIABLE_NAME
 - PROPERTY
 - VALUE
 - ROLE

The EP also shows item level default parameters with the role name OTHER.

Output example:

```
TIMESTAMP,RESOURCE_NAME,PROPERTY,VALUE,ROLE,LOCAL::,ACCESS_INFO1070289000000,SOCKET_READ,PER_QUERY_LIMIT,"10000",moderator,LOCAL::,ACCESS_INFO1070289000000,SOCKET_WRITE,PER_QUERY_LIMIT,"150000",OTHER,LOCAL::,ACCESS_INFO1070289000000,SOCKET_WRITE,PER_QUERY_LIMIT,"unlimited",moderator,LOCAL::,ACCESS_INFO
```

If the SHOW_FOR_ALL_USERS option is set, the EP shows the RESOURCES/VARIABLES specified in the access control file for all roles. The following output tick fields indicate the category of an item and its parameter along with the role with which access is granted:

 - FEATURE_NAME/EP_NAME
 - PARAMETERS
 - ROLE

For each resource, the EP also shows the default item level parameters with the role name OTHER.

Output example:

```
TIMESTAMP,RESOURCE_NAME,PARAMETERS,ROLE,LOCAL::,ACCESS_INFO1070289000000,CPU_CORES,"PER_QUERY_LIMIT=4",OTHER,LOCAL::,ACCESS_INFO1070289000000,CPU_CORES,"PER_QUERY_LIMIT=8",admin,LOCAL::,ACCESS_INFO1070289000000,CPU_CORES,"PER_QUERY_LIMIT=unlimited",dev,LOCAL::,ACCESS_INFO
```

 - **PATHS**

Shows the directories from the CSV_FILE_PATH, OTQ_FILE_PATH and DATA_FILE_PATH config variables (including extra_search_path for the user, if configured in access control). Output tick fields are:

 - TYPE - possible values CSV, OTQ and DATA
 - PATH - path of the directory

Output example:

```
1070289000000,CSV,/home/developer/dev/testruns/access_info_test/access_info_test,LOCAL::,ACCESS_INFO1070289000000,CSV,/home/developer/dev/tick/qatests/central/access_info_test,LOCAL::,ACCESS_INFO1070289000000,OTQ,/home/developer/dev/testruns/access_info_test/access_info_test,LOCAL::,ACCESS_INFO
```

 - **ROLES**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the ROLES specified in the access control file for the current user. Output tick fields are:

 - USER
 - ROLE

Output example:

```
TIMESTAMP,USER,ROLE,LOCAL::,ACCESS_INFO1070289000000,user1,dev,LOCAL::,ACCESS_INFO1070289000000,user1,moderator,LOCAL::,ACCESS_INFO
```

If the SHOW_FOR_ALL_USERS option is set, the EP shows the ROLES specified in the access control file for all users. Output tick fields are:

 - USER
 - ROLE

Output example:

```
TIMESTAMP,USER,ROLE,LOCAL::,ACCESS_INFO1070289000000,admin,admin,LOCAL::,ACCESS_INFO1070289000000,user1,dev,LOCAL::,ACCESS_INFO1070289000000,user1,moderator,LOCAL::,ACCESS_INFO1070289000000,user2,moderator,LOCAL::,ACCESS_INFO
```

- **DEEP_SCAN** (Boolean)

If true, the EP will process a deeper scan to bring access information from each accessible host. It can be true only when INFO_TYPE is set to **DATABASES**.

Default: false

- **SHOW_FOR_ALL_USERS** (Boolean)

If true, the EP will show information for all roles instead of the current user. For more details, see its meaning in different types.

Default: false

**Access control:**

By default, all users are allowed to use SHOW_FOR_ALL_USERS=true option. In order to prevent some roles from use of this option, while still allowing other uses of ACCESS_INFO event processor to everyone, the following entry should be added to the access control file (using appropriate role names ):

```
<event_processors> <ep ID="ACCESS_INFO" EXECUTE_ACCESS="true"> <allow role="role_X" SHOW_FOR_ALL_USERS_PERMISSION="false"/> <allow role="role_Y" SHOW_FOR_ALL_USERS_PERMISSION="false"/> </ep></event_processors>
```

**Examples:**

See the examples in access_info_examples.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
