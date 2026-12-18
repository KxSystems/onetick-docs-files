---
name: WRITE_TO_ONETICK_DB
kind: event_processor
category: OutputAdapter
source: ep_guide/EP/WRITE_TO_ONETICK_DB.htm
---

# WRITE_TO_ONETICK_DB

**Type:** OutputAdapter

**Description:** Loads data into the OneTick archive, accelerator or memory databases. Database context and name are set via input parameters. If the **DATE** parameter is set, an archive is created for this day and tick timestamps are checked for. If **DATE** is not set, ticks are written to accelerator database, if accelerator database is not defined ticks are written to memory database. Timestamps should fall into the time range determined by DAY_BOUNDARY_TZ and DAY_BOUNDARY_OFFSET_HHMMSS database properties. When writing to memory database, for CEP queries start and end times of query should be in current or future days, for non-CEP queries start time should be in current date. The **OUT** **_OF_RANGE_TICK_ACTION** parameter indicates the action that should be taken to out-of-range ticks. This event processor (EP) also propagates input ticks if the **PROPAGATE_TICKS** parameter is set to TRUE.

The symbol name and tick type are retrieved from fields mentioned in **SYMBOL_NAME_FIELD** and **TICK_TYPE_FIELD** parameters. If they are not set, symbol name and tick type are used, and if they are empty (which can, for example, happen after merging), for symbol name, SYMBOL_NAME field content is retrieved and for tick type, TICK_TYPE field content is retrieved.

In order to use the WRITE_TO_ONETICK_DB EP, every database would have to be defined in the <installdir>/client_data/config/locator.server of the tick server process before a user can write to it. For example:

```
<db id="MYDB" symbology="TICKER_CUSTOM" day_boundary_tz="EST5EDT" is_default="false"> <LOCATIONS> <location access_method="file" location="C:/OMD/data/mydb" start_time="19910101000000" end_time="20201231000000" /> </LOCATIONS></db>
```

Once defined, restart the tick server process to pick up the new database from the locator or instruct the tick server to reread the locator by using refresh_locator.exe -server localhost:40001 (or whatever the tick server port is if not the default, 40001). Note that for refresh_locator.exe to be able to send the refresh command, the following line, ALLOW_REMOTE_CONTROL=yes, must be listed in <installdir>/client_data/config/one_tick_config.txt. Once you restart the tick server you will be able to use refresh_locator.exe.

Access control also needs to be defined for writing to the db. The following line, ACCESS_CONTROL_FILE=c:\omd\client_data\config\access.txt, would also need to be listed in one_tick_config.txt. The access file has the user / role mappings plus database level permissions:

```
<roles> <role name="Users"> <user name="David" /> </role> ... </roles><databases> <db ID="MYDB" read_access="true" write_access="false"> <allow role="Users" read_access="true" write_access="true" /> </db></databases>
```

In the above example, David is a part of the Users role. The MYDB database by default is readable by everyone, but not writable. As the only member of Users, David is the only person with write access to MYDB. As with locators, there is a command to refresh the access control/entitlements: refresh_access_control.exe -localhost:40001. This has same dependency as refresh_locator in that the one_tick_config.txt used by tick server must have **ALLOW_REMOTE_CONTROL** enabled.

Python class name: WriteToOnetickDb

**Input:** A time series of ticks.

**Output:** A time series of ticks or none.

**Parameters:**

- **PROPAGATE_TICKS** (Boolean)

Switches propagation of the ticks. If set to true, ticks will be propagated.
 Default: true

- **CONTEXT** (string)

The server context used to look up the database.
 Default: DEFAULT

- **DATABASE** (string)

The name of the database into which data should be loaded.

- **DATE** (YYYYMMDD)

The archive database date.

- **OUT_OF_RANGE_TICK_ACTION** (Enum)

The action that should be taken for out of range ticks. Possible values are "IGNORE", "EXCEPTION", and "LOAD".
 Default: "IGNORE"

- **SYMBOL_NAME_FIELD** (string)

The name of the field which contains the symbol name. If this parameter is not set, then ticks symbol name is used. If it is empty, an attempt is made to retrieve the symbol name from the field named SYMBOL_NAME.

- **TICK_TYPE_FIELD** (string)

The name of the field that contains the tick type. If this parameter is not set, the tick type is used, and if it is empty, an attempt is made to retrieve the tick type from the field named TICK_TYPE.

- **TIMESTAMP_FIELD** (datetime)

The name of the field that contains the timestamp. If this parameter is not set, the ticks timestamp is used.

- **CORRECTION_TYPE_FIELD** (string)

The name of the field that contains the correction type. This field will be removed. If this parameter is not set, no corrections will be submitted.

Value of this field will determine if the tick is a correction and if so which type of correction it is:

 - 1 - cancellation
 - 2 - correction
 - 8 - insertion
 - other value - regular tick

- **KEEP_SYMBOL_NAME_AND_TICK_TYPE** (Boolean)

If this parameter is set to false, then fields containing symbol name and tick type are removed. These field names are read from **SYMBOL_NAME_FIELD** and **TICK_TYPE_FIELD** input parameters. If they are not set, the default field names SYMBOL_NAME and TICK_TYPE are used.
 Default: true

- **KEEP_TIMESTAMP_FIELD** (Boolean)

If this parameter is set to false, then field containing timestamp is removed. This field name is read from **TIMESTAMP_FIELD** input parameter.
 Default: true

- **APPEND_MODE** (Boolean)

If set to true, new symbols are added to the existing archive and existing ones can be modified (append new ticks, modify existing ticks). This option is not valid for accelerator databases.
 Default: false

- **REPLACE_EXISTING_TIME_SERIES** (Boolean)

In append mode, setting this option to *true*, instructs the loader to replace existing time series, instead of appending to them. Other time series will remain unchanged. If only data quality changes are submitted for time series, symbol file criteria will be used. That is, if PERF.ADD_SYMBOLS_WITHOUT_TICKS_TO_SYMBOL_LIST configuration parameter (see config_variables.html) is set and causes symbols without ticks to appear in symbol file, then it will be replaced, and thus all existing ticks will be gone. Without that option, the symbol will stay unchanged, and the newly submitted data quality events will be discarded.
 Default: false

- **ALLOW_CONCURRENT_WRITE** (Boolean)

Allows different queries running on the same tick server to load concurrently into the same database. When ALLOW_CONCURRENT_WRITE is set to true, tick server disables errors/warnings propagation to clients. In such cases tick server log should be examined to find out whether the load was completed successfully or not.

When ALLOW_CONCURRENT_WRITE is set to false, client will be notified about errors/warnings through registered query level callback. For tickdb_query.exe query level callback can be specified using -add_query_level_callback parameter.

Currently, propagation of errors/warnings to clients is supported only when writing to archive dbs.
 Default: false

- **USE_CONTEXT_OF_QUERY** (Boolean)

If this parameter is set to true and the CONTEXT parameter is not set, EP uses the context of the query instead of the default value of the CONTEXT parameter.
 Default: false

- **PRESERVE_FIELD_ORDER** (Boolean)

If set to true, the fields are written in the same order as in input time-series. Default: false

**Example:**

Loads data into the TEST database for date 20031201, ignores out of range ticks, and propagates ticks:

WRITE_TO_ONETICK_DB(true,DEFAULT,TEST,20031201,IGNORE,,,true)

[OutputAdapters](_reference/OutputAdapters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Write.Data, output, database, archive
