---
name: AggregationParams
kind: reference
category: Guide
source: ep_guide/EP/AggregationParams.htm
---

# AggregationParams

- **BUCKET_INTERVAL_UNITS**

Default: SECONDS

Specifies the units for the size of the bucket interval.
 The units can be either SECONDS, TICKS, DAYS, MONTHS, or FLEXIBLE. When the units are set to FLEXIBLE, BUCKET_END_CRITERIA must be specified.

- **BUCKET_INTERVAL** (seconds/ticks)

Determines the length of each bucket (seconds or ticks, depending on the value of BUCKET_INTERVAL_UNITS):

 - If BUCKET_INTERVAL_UNITS is set to SECONDS, buckets are defined by a [start_time, end_time] pair of timestamps.
 A tick is included in the calculation of the bucket's value if its timestamp is greater than or equal to *start_time* and less than *end_time*.
 A tick which timestamp equals to *end_time* is also included in the ended bucket only if this tick was produced by another non-running aggregation with a time-based BUCKET_INTERVAL. The output tick has a timestamp of end_time.
 - If BUCKET_INTERVAL_UNITS is set to TICKS, bucket size is defined by the *n* number of ticks. Each bucket, except the last one, will contain *n* ticks. The last bucket can contain less than *n* ticks.
 The output tick has the timestamp of the last tick in the bucket.
 - If BUCKET_INTERVAL_UNITS is set to DAYS, buckets are defined by the *n* number of days. Each bucket starts at [*query_start_time* + *i* days] and each bucket, besides the last one, ends at [*query_start_time* + *i* days + *n* days]. The last bucket ends at [*query_end_time*] and can be smaller than the bucket size of *n* days.
 *i* represents the number of days (bucket interval units in general) in the query before the current bucket, which is calculated as follows:

i = (bucket number -1) * (n days)

**Example:**

```
query_start_time = 01/01/2010 09:30:00.000query_end_time = 01/10/2010 09:30:00.000; (10 days)n = 2; (days in each bucket)
```

The third bucket in the series is found as follows:

i = ( 3 - 1 ) * ( 2 ) = 4 days

Third bucket start:

(01/01/2010 09:30:00.000 + 4 days ) = 01/05/2010 09:30:00.000

Third bucket end:

(01/01/2010 09:30:00.000 + 4 days + 2 days) = 01/07/2010 09:30:00.000

Daylight savings are taken into account for bucket time calculation. The date and time of the DST change is determined according to the timezone of the query. In other words, if daylight saving shifts occurred during the query, each bucket is calculated taking into account the shifts and the affected buckets duration are shortened or extended (for example, for one hour).

 - If BUCKET_INTERVAL_UNITS is set to MONTHS, the bucket is defined by the *n* number of months. Each bucket starts at [query_start_time + *i* months] and ends at [query_start_time + *i* months + *n* months] or [end_time], whichever is smaller. The last bucket can contain less than *n* months. Daylight savings are taken into account. The date and time of the DST change is determined according to the timezone of the query. The output tick has the timestamp of the bucket end.

The daylight saving note, mentioned above for DAYS, also applies for MONTHS.

- **BUCKET_TIME**

Default: BUCKET_END

Possible values are BUCKET_START and BUCKET_END. If the value is BUCKET_START, the timestamp assigned to the bucket is the start time of the bucket. If the value is BUCKET_END, the timestamp assigned to the bucket is the end time of the bucket.

 Notice that, in case of CEP queries, use of BUCKET_START prevents propagation of heartbeats from the output of the aggregation EP, since otherwise the timestamps of heartbeats would be out of order with timestamps of output ticks (which are bucket start times, in this case). The less frequent heartbeats may lead to higher latency of results of CEP queries.

- **BUCKET_END_CRITERIA** (expression)

Specifies the criteria for when to compute the value for the current bucket/start the next aggregation bucket. The expression is built with Boolean operators AND, OR, and NOT. Accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are not quoted, are case sensitive, and have to be present in the tick. String literals must be surrounded by single or double quotes.

The special field TIMESTAMP can be used in WHERE. It represents the value of the tick timestamp.
 WHERE accepts OneTick built-in functions (see [Catalog of Built-in functions](BuiltIn.md) for details).
 OneTick event processors that act as a filter can be used, as well.

Fields of preceding ticks (those that already arrived) can also be involved in computations. In such cases, field names are followed by a negative integer index in square brackets, specifying how far to look back (for example, PRICE[-1], SIZE[-3], and so on). The expression can involve state variables.

The following special attributes can be used in BUCKET_END_CRITERIA:

 - **TIMESTAMP**

The value of the tick timestamp.

 - **_START_TIME**

The query start time. The start time for a query for a given day when the *apply times daily* flag is set.

 - **_END_TIME**

The query end time. The end time for a query for a given day when the *apply times daily* flag is set.

- **BUCKET_END_PER_GROUP** (Boolean)

Default: false

If set to true, the condition for ending an old bucket/starting a new one is evaluated on every input tick. When the GROUP_BY value is set and BUCKET_END_PER_GROUP is set to true, the result of this evaluation affects only a group to which this input tick belongs. If BUCKET_END_PER_GROUP is set to false, the result of this evaluation affects the starting of a new bucket for all groups.

- **BOUNDARY_TICK_BUCKET** (NEW/PREVIOUS)

Default: NEW

If BOUNDARY_TICK_BUCKET is set to PREVIOUS and BUCKET_END_CRITERIA is set, the tick that matches the criteria and thus causes the creation of a new bucket, belongs to the bucket being closed.

When BUCKET_INTERVAL_UNITS is set to FLEXIBLE, and BOUNDARY_TICK_BUCKET is set to NEW, the tick is the first tick of the new bucket, but when BUCKET_INTERVAL_UNITS is set to FLEXIBLE and BOUNDARY_TICK_BUCKET is set to PREVIOUS, the tick is the last tick of the old bucket.

- **OUTPUT_INTERVAL_UNITS**

Default: SECONDS

Specifies the units for the size of the output interval. The units can be either SECONDS or TICKS.

- **OUTPUT_INTERVAL** (seconds)

The frequency in which the current aggregated value is outputted, in seconds or ticks.
 If OUTPUT_INTERVAL_UNITS is set to SECONDS, this parameter can be specified if BUCKET_INTERVAL is set to 0 or IS_RUNNING_AGGR is set to true and BUCKET_INTERVAL is not set to 0 (sliding window aggregation), or when BUCKET_END_CRITERIA is set. The OUTPUT_INTERVAL can also be used when IS_RUNNING_AGGR is set to false and BUCKET_INTERVAL is divisible by OUTPUT_INTERVAL.

If OUTPUT_INTERVAL_UNITS is set to TICKS, this parameter can be specified in all cases except when BUCKET_INTERVAL is set to 0 and IS_RUNNING_AGGR is set to true.

This parameter can be used if the aggregation is to be constantly calculated and an output tick with the current value is required on a periodic basis, as opposed to a per-tick basis.

- **IS_RUNNING_AGGR** (Boolean)

Default: false

Determines when new buckets are created. When set to false, buckets partition the [start_time, end_time) interval into non-overlapping intervals of size BUCKET_INTERVAL (with the last interval possibly of a smaller size). If BUCKET_INTERVAL is set to 0, a single bucket for the entire interval is created.

When the parameter IS_RUNNING_AGGR is set to true, a new output tick is created for each new arriving tick (an arrival event). When [BUCKET_INTERVAL](AggregationParams.md) is not set to 0, a new output tick is also created when one or multiple ticks with the earliest timestamp in the bucket drops out of the front of the sliding window due to an elapsed time (exit events), if no new tick has arrived with the same timestamp.

A single output tick is created for each bucket, with an aggregate value for all ticks in that bucket, and a timestamp set to the end time of the time window.

**Examples:**

The following examples show how buckets are created for different combinations of settings of these two parameters:

| Parameterization | Description | Output |
|---|---|---|
| BUCKET_INTERVAL: 0 IS_RUNNING_AGGR: false | A single bucket is created for the entire interval [start_time, end_time). | One tick, with an aggregation value. |
| BUCKET_INTERVAL: 0 IS_RUNNING_AGGR: true | For each input tick *t*, arriving at time *t_time,* within the interval [start_time, end_time); a bucket gets created corresponding to the time window [start_time, *t*_time]. | One output tick for each input tick. |
| BUCKET_INTERVAL: N (N > 0) IS_RUNNING_AGGR: false | *k* buckets are created corresponding to time windows [start_time, start_time+N), [start_time+N, start_time+2N), …, [start_time+kN, end_time), where start_time+kN < end_time <= start_time+(k+1)N. In other words, [start_time, end_time) is divided into *k* buckets, each *N* long, and aggregation is calculated over each bucket. | *k* ticks. |
| BUCKET_INTERVAL: N (N > 0) IS_RUNNING_AGGR: true | A tick arriving at time t_time can cause up to two events—an arrival event at time t_time and an exit event at time t_time+N (that is a sliding window of interval N). A new bucket with a timestamp t_time, corresponding to the time window [(max (start_time, t_time-N), t_time] is created for each arrival event. A new bucket with a timestamp (min (t_time+N, end_time)), corresponding to the time window (t_time, (min (t_time+N, end_time))) is created for each exit event, unless t_time+N > end_time (in which case no bucket are created, or there is an arrival event exactly at t_time+N, in which case a single bucket for both events is created). | One output tick for every arrival or exit event; except when arrival and exit events occur at exactly the same time, in which case only one tick is produced. |

- **ALL_FIELDS_FOR_SLIDING** (Boolean)

Default: false

When ALL_FIELDS_FOR_SLIDING is set to false and IS_RUNNING_AGGR is set to true (sliding window), an output tick is generated for both arrival and exit events and has a single attribute. When set to true, an output tick is generated only for arrival events, but all attributes from the input tick causing an arrival event are copied over to the output tick and the aggregation is added as another attribute. When set to WHEN_TICKS_EXIT_WINDOW, an output tick is generated only for exit events, but all attributes from the exiting tick are copied over to the output tick and the aggregation is added as another attribute. Note, that an exiting tick has the timestamp of when the tick exited window (e.g. tick time + BUCKET_INTERVAL, if the sliding window is defined by time, rather than by the number of ticks). Also notice that multiple output ticks can have the same timestamp.

- **PARTIAL_BUCKET_HANDLING** (Boolean)

Default: AS_SEPARATE_BUCKET

When the [start_time, end_time) is not the exact multiple of BUCKET_INTERVAL, this parameter determines whether to form a separate bucket for the last interval (which will be shorter than others) or include these ticks in the previous (complete) bucket. When set to AS_SEPARATE_BUCKET, a new, shorter bucket is formed. When set to MERGE_WITH_PREVIOUS, ticks are processed as part of the previous bucket. When set to DISCARD, the last interval is discarded if it is less than BUCKET_INTERVAL. In case of a sliding window aggregation, setting this parameter to DISCARD causes initial ticks that are computed over the incomplete window to be discarded.

- **INPUT_FIELD_NAME** (string)

The name of the field in the input stream whose value is to be used by the aggregation. For [SUM](../SUM.md) EP, the default value is SIZE. For all other aggregation EPs the default is PRICE. If there is only one available field in the input, the default value is the available field.

- **OUTPUT_FIELD_NAME** (string)

The name of the field in the output stream containing the computed aggregation.

- **GROUP_BY** (string)

When specified, each bucket is broken further into additional sub-buckets based on specified field values.

- **GROUPS_TO_DISPLAY** (enumerated)

Default: ALL

Specifies for which sub-buckets (groups) ticks should be shown for each bucket interval or output interval, when either of those values is greater than zero. By default, all groups that received at least one tick since the start time are shown at the end of each bucket/output interval. If this parameter is set to EVENT_IN_LAST_BUCKET, only the groups that received at least one tick within a given bucket (sliding window) produce ticks at the end of this bucket or at the end of the output interval that falls into this sliding window.

- **GROUP_END_CRITERIA** (expression)

Serves the purpose of optimizing memory usage of aggregations with GROUP_BY. Once the expression results in a true value for a certain tick, it serves as a hint to the aggregation that the respective group will not receive ticks anymore and that it may freely drop the memory, associated with that group after the end of the respective bucket in case of non sliding window aggregations and after the current tick exits in case of sliding window aggregations. The expression is built with Boolean operators AND, OR, and NOT. Accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are not quoted, are case sensitive, and have to be present in the tick. String literals must be surrounded by single or double quotes.

The special field TIMESTAMP can be used in WHERE. It represents the value of the tick timestamp.
 The expression accepts OneTick built-in functions (see [Catalog of Built-in functions](BuiltIn.md) for details).
 OneTick event processors that act as a filter can be used, as well.

Fields of preceding ticks (those that already arrived) can also be involved in computations. In such cases, field names are followed by a negative integer index in square brackets, specifying how far to look back (for example, PRICE[-1], SIZE[-3], and so on). The expression can involve state variables.

The following special attributes can be used in BUCKET_END_CRITERIA:

 - **TIMESTAMP**

The value of the tick timestamp.

 - **_START_TIME**

The query start time. The start time for a query for a given day when the *apply times daily* flag is set.

 - **_END_TIME**

The query end time. The end time for a query for a given day when the *apply times daily* flag is set.

 

See AGGREGATION_BUCKET_SPECIFICATIONS_EXAMPLES.otq.

See AGGREGATION_PARAMETER_EXAMPLES.otq.

[Aggregations specific to Order Books](OBAggregations.md)

[Generic aggregations](GenericAggregations.md)

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)

Tags: Parms.GA, Parms.OB, Parms.Common, Parms.Extern
