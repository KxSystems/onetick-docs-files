---
name: SHOW_LOADED_TIME_RANGES
kind: event_processor
category: Other
source: ep_guide/EP/DB/SHOW_LOADED_TIME_RANGES.htm
---

# SHOW_LOADED_TIME_RANGES

**Type:** Other

**Description:** For a specified database within the queried interval this event processor (EP) shows loaded tick time ranges: start/end dates, start/end timestamps, number of loaded and total partitions (the latter is important for virtual databases, for regular databases number of total partitions is always 1), and IS_MEMORY_DB flag indicating whether interval is loaded from memory database or archive. It shows the start date and end date and builds timestamps from these dates, with zero hour, minute, and second and with database time zone. It also does a boundary check, and if the loaded time range intersects with the queried interval, while the query start date time is greater than the start range, then the query start date and time will be shown. Similarly, if the query end date and time is lesser than the end range, the query end date and time will be shown. If the date is not loaded, it will still be present in results, with NUM_LOADED_PARTITIONS=0.
 If there is an intersection between memory and archive intervals, the intersection is always considered part of memory db (IS_MEMORY_DB=1).

It must be the first (source) EP on the graph.

Input symbols for the queries that involve this EP should be of the form <db_name>:: or <db_name>::<some symbolname>. In either case, the EP will only extract the DB name and will only report the information about the DB as a whole, not about the specific symbol.

Python class name: DbShowLoadedTimeRanges

**Input:** A time series of ticks.

**Output:** Time ranges.

**Parameters:**

- **USE_CACHE** (Boolean)

If set to true, the event processor will use the cached results (see the META_DATA_CACHE_FILE in the Locator Variables documentation), if available. If the cache is available only up to some point, the rest of the data will be calculated and merged with the cache contents. If set to false, all the data will be recalculated even if the cache is available. Under no circumstances will the cache be updated.
 Default: true

- **MAX_POSSIBLE_LOADED_DATE**

Possible values are TODAY and END_DATE. If set to TODAY (default), the dates in the future are not returned by this event processor. If set to END_DATE, returned ticks cover full time span of the query.
 Default: TODAY

- **PREFER_SPEED_OVER_ACCURACY **(Boolean)

If set to true, the event processor will use consider as loaded all days for which database's archive directory, configured in the locator file, has a corresponding subdirectory with name in format YYYYMMDD, without checking whether that subdirectory has a file named index. The  check for the existence of index file may be expensive, in terms of time it takes, when the file resides on NFS or on object storage, such as S3.
 Default: false

**Examples:** Shows time ranges:

DB/SHOW_LOADED_TIME_RANGES()

See the DB_SHOW_LOADED_TIME_RANGES example in OTHER_EXAMPLES.otq.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: DB, time ranges, time, ranges, start date, end date, buildtimestamps, databasetimezone
