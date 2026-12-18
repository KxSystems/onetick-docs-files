---
name: POINT_IN_TIME
kind: event_processor
category: Other
source: ep_guide/EP/POINT_IN_TIME.htm
---

# POINT_IN_TIME

**Type:** Other

**Description:** An EP used to execute the specified query and discretely propagate certain ticks of the resulting time series, namely those that are offset by the specified time intervals or by the specified number of ticks relative to certain timestamps. These timestamps are either timestamps of the input ticks or are specified via the **TIMES** parameter of this event processor. In the latter case, the event processor is a data source (i.e. has no input and is itself a source of ticks).

More precisely, assume a set of timestamps **T = {t1, t2, ..., tn}** and a set of numbers **D = {d1, d2, ..., dm}** are given, first considering the case when the numbers represent time intervals in milliseconds. Then, for each of the timestamps **ti** at most **m** ticks of the queried time series as of timestamps **ti + d1, ti + d2, ..., ti + dm** are propagated. Ticks are propagated with timestamp **ti** and have additional fields called **TICK_TIME**, carrying the original, nanosecond-granularity timestamp of the tick in the queried time series and **OFFSET,** carrying the respective offset **dj**. Clearly, nothing is propagated for an offset **dj**, if the queried time series does not have a tick as of timestamp **ti + dj**. Note, that offsets can be positive, negative and zero.

For example, assume **T = {2003-12-01 16:00:23, 2003-12-01 16:00:27}** and **D = {-1000, 1000}**. If the queried time series is as follows (for simplicity, only a simple index field is present),

 **

**

```
Symbol		Time				INDEXDEMO_L1::A	2003/12/01 16:00:21.000000000	1DEMO_L1::A	2003/12/01 16:00:21.000000000	2DEMO_L1::A	2003/12/01 16:00:23.000000000	3DEMO_L1::A	2003/12/01 16:00:24.000000000	4DEMO_L1::A	2003/12/01 16:00:25.000000000	5DEMO_L1::A	2003/12/01 16:00:25.000000000	6DEMO_L1::A	2003/12/01 16:00:26.000000000	7DEMO_L1::A	2003/12/01 16:00:26.000000000	8DEMO_L1::A	2003/12/01 16:00:27.000000000	9DEMO_L1::A	2003/12/01 16:00:27.000000000	10DEMO_L1::A	2003/12/01 16:00:28.000000000	11DEMO_L1::A	2003/12/01 16:00:29.000000000	12
```

then the output will be:

 **

**

```
Symbol		Time				INDEX	POINT_TIME			OFFSETDEMO_L1::A	2003/12/01 16:00:23.000000000	2	2003/12/01 16:00:21.000000000	-1000DEMO_L1::A	2003/12/01 16:00:23.000000000	4	2003/12/01 16:00:24.000000000	1000DEMO_L1::A	2003/12/01 16:00:27.000000000	8	2003/12/01 16:00:26.000000000	-1000DEMO_L1::A	2003/12/01 16:00:27.000000000	11	2003/12/01 16:00:28.000000000	1000
```

The offsets may alternatively specify number of ticks, rather than milliseconds, in which case the ticks from the queried time series being **dj** ticks before or after (depending on the offset sign) the tick as of timestamp **ti** are propagated.

In the above example, if **D = {-2, 1}**, then the output will be as follows:

 **

**

```
Symbol		Time				INDEX	POINT_TIME			OFFSETDEMO_L1::A	2003/12/01 16:00:23.000000000	1	2003/12/01 16:00:21.000000000	-2DEMO_L1::A	2003/12/01 16:00:23.000000000	4	2003/12/01 16:00:24.000000000	1DEMO_L1::A	2003/12/01 16:00:27.000000000	8	2003/12/01 16:00:26.000000000	-2DEMO_L1::A	2003/12/01 16:00:27.000000000	11	2003/12/01 16:00:28.000000000	1
```

Timestamp set **T** is either specified by the **TIMES** parameter or just has the timestamps of input ticks. Offsets and offset type are specified by the **OFFSETS** and **OFFSET_TYPE **parameters, respectively.

 Note, that in order this EP to have reasonable performance, the set **T** of timestamps (regardless of where those timestamps come from: **TIMES** parameter or input ticks) has to be relatively small. In other words, the points in time, which the user is interested in, have to be quite few in order usage of this EP to be justified.

The time series from which ticks are propagated is obtained by applying the current queried symbol and current start/end times to the query, specified by **OTQ_QUERY **parameter. More precisely, current queried symbol replaces the unbound symbol list of the specified query in case it has unbound symbols, or replaces every bound symbol list of it. In the latter case it is required that bound symbol lists of all its symbol-bound EPs are the same. For millisecond offsets, current start and end times, before being applied to the specified OTQ query, may be offset by the minimal negative and maximal positive offsets respectively in order every possible offset timestamp to be included in the resulted query interval.

 Python class name: PointInTime
 **
 Input:** None or a time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **OFFSET_TYPE **(enumeration)

**TIME_MSEC** or **NUM_TICKS**.
 Default: **TIME_MSEC**

 ****
- **OFFSETS** (string)

Either a comma-separated list of integers, or a special value in the form **SP_<NAME>**. Here, **<NAME>** refers to a parameter of the current queried symbol. The value of that parameter is expected to carry the comma-separated list of integer offsets, thus allowing for offsets to be symbol-specific. For example, if **OFFSETS**=**SP_SYMBOL_OFFSETS**, then queried symbols are expected to have a parameter with name **SYMBOL_OFFSETS** which specifies the offsets.
 Default: EMPTY

- **TIMES** (string)

Either a comma-separated list of timestamps, or a special value in the form **SP_<NAME>.**
In the former case timestamps are expected to be in in one of the following formats:

 - YYYYMMDDhhmmss[.Q]: Full timestamp format with up to 9 digits after the decimal point, allowing nanosecond granularity. Timestamps are interpreted in the query time zone.
 - hhmmss[.Q]: Time-of-day format with optional millisecond precision. When this format is used, a point is generated for each day in the query’s time interval at the specified time.

 Note: All entries in the TIMES list must use the same format. Mixing formats within a single list is not allowed.

In the case of **SP_<NAME>**, **<NAME>** refers to a parameter of the current queried symbol. The value of that parameter is expected to carry the comma-separated list of timestamps, just like above. This allows timestamps to be specified on the symbol level. For example, if **TIMES**=**SP_SYMBOL_TIMES**, then queried symbols are expected to have a parameter with name **SYMBOL_TIMES** which specifies the timestamps.

This parameter can be nonempty only if this event processor is a data source of ticks.
 Default: EMPTY

- **INPUT_TS_FIELDS_TO_PROPAGATE** (string)

In case if **TIMES** parameter is empty and timestamps come from input ticks, this parameter may optionally specify a comma-separated of list of input fields to be propagated alongside with ticks from the queried time series. In other words, when the timestamp of a particular input tick is used to locate a tick in the queried time series for a particular offset, that tick is propagated joined not only with **TICK_TIME** and **OFFSET** fields, but also with the specified fields of the input tick.
 Default: EMPTY

- **OTQ_QUERY** (string)

The path to an .otq file, possibly followed by the query name (<otq_file_path>::<query_name>), the latter being needed if the specified .otq file contains multiple queries. The parameter OTQ_FILE_PATH in the OneTick configuration file specifies the set of directories where POINT_IN_TIME looks for the file if the value of this parameter is a relative path.
 Default: EMPTY

- **OTQ_QUERY_PARAMS** (string)

A comma-separated list of <param_name>=<value> pairs, used to override default values of .otq parameters in a specified .otq file.
 Default: EMPTY

- **GO_FORWARD_TO_LAST_TICK_MSEC** (milliseconds)

Number of milliseconds to add to the query end datetime. Used primarily when **OFFSET_TYPE** is set to **NUM_TICKS**. Serves the purpose of supplying the query with sufficient number of data for **POINT_IN_TIME** to be able to receive ticks for positive offsets.

 Default: 0
-

**OTQ_QUERY_TIME_RANGE_SELECTION_METHOD** (enumeration)
Specifies the method to determine the time interval of the executed query. Possible values are **EXTEND_PARENT_QUERY_RANGE**, **EXTEND_TIME_POINTS** and **EXTEND_TIME_POINTS_WITH_OVERLAP_OPTIMIZATION**. In the first case the time interval is that of the parent query (the one to which **POINT_IN_TIME** belongs to), extended with the value of **GO_FORWARD_TO_LAST_TICK_MSEC ** parameter from the right side as well as by values of minimal negative and maximal positive millisecond offsets, as described above. In the second case each time point is processed separately, a small interval around it obtained by applying the value of **GO_FORWARD_TO_LAST_TICK_MSEC ** parameter as well as by applying values of minimal negative and maximal positive millisecond offsets. Choosing between these two depends mainly on two factors. The first factor is whether the intervals around time points cover most of the query interval or not. If not, then voting for the **EXTEND_TIME_POINTS** option may result in a faster query. The second factor is whether the specified query carries some state or not. If it does, then its output may highly depend on whether it is executed for the whole time interval or just the small sub-intervals around the time points. Finally, the third option, **EXTEND_TIME_POINTS_WITH_OVERLAP_OPTIMIZATION**, is just like **EXTEND_TIME_POINTS**, with the exception that overlapping sub-intervals around different time points are merged into one. Note again, that **POINT_IN_TIME** may output different things depending on the value of this parameter.
Default: EXTEND_PARENT_QUERY_RANGE

 **Examples:** See the above examples as well as a few others in point_in_time_examples.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, join, merge, time series, combine, timestamp
