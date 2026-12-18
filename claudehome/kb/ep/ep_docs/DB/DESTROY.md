---
name: DESTROY
kind: event_processor
category: Other
source: ep_guide/EP/DB/DESTROY.htm
---

# DESTROY

**Type:** Other

**Description:** Destroys DB archives.

Python class name: DbDestroy

**Input:** None

**Output:** Number of individual archives destroyed.

**Parameters:**

- **SCOPE**

Possible values are ARCHIVES_IN_TIME_RANGE and ENTIRE_DB. The default value is ARCHIVES_IN_TIME_RANGE.

When ARCHIVES_IN_TIME_RANGE is specified archives in the query range will be destroyed.

When ENTIRE_DB is specified all archives will be destroyed.

Correction and lock files will be destroyed along with their respective DB archives. If remote locations fall into the query interval, then database parts located there will also be destroyed.

The user must have explicit permission to destroy the database, specified as follows:

```
<databases> <db id="FULL_DEMO_OB1"> <allow role="god" write_access="yes" destroy_access="yes"/> </db></databases>
```

**Examples:**

Suppose the locator entry for the database as following:

```
<DB ID="A" SYMBOLOGY="TICKER_DEMO" DAY_BOUNDARY_TZ="GMT" TIME_SERIES_IS_COMPOSITE="YES"> <LOCATIONS> <location access_method="file" location="<OT_INSTALL_DIR>/data/A" start_time="19930101000000" end_time="20201231000000" /> </LOCATIONS></DB>
```

and under the location specified in the configuration, two archives exist for 20010628 and 20040628. Then, executing the following line for database A, we will result in both archives removed along with their lock and correction files:

```
DB/DESTROY(SCOPE=ENITRE_DB)
```

Alternatively, executing the following line (for the interval 19930101000000 and 20100101000000), will also destroy both archives:

```
DB/DESTROY(SCOPE=ARCHIVES_IN_TIME_RANGE)
```

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: database
