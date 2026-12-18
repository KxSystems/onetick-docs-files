---
name: UPDATE_TIMESTAMP
kind: event_processor
category: Transformer
source: ep_guide/EP/UPDATE_TIMESTAMP.htm
---

# UPDATE_TIMESTAMP

**Type:** Transformer

**Description:** Assigns alternative timestamps to input ticks and propagates resulting time series sorted in ascending order of those timestamps. Ticks with equal alternative timestamps are sorted in ascending order of the respective original timestamps, and equal ones among those are further sorted by ascending values of the **OMDSEQ** field, if such a field is present. Alternative timestamps are taken from specified input fields and are assumed to be either in milliseconds or in nanoseconds (if the field has nsectime type explicitly). Optionally, for lower than millisecond granularity alternative timestamps, fractional (< 1msec) parts of alternative timestamps can be taken from an additional input field and will be assumed to be in picoseconds. If the picoseconds' field is specified, then even if alternative timestamps have nanosecond granularity, only millisecond parts of them will be taken.

To put it more simply, UPDATE_TIMESTAMP is used to replace the timestamp originally assigned to the tick with a timestamp value from non-TIMESTAMP fields in the tick.

Currently, there are several issues related to UPDATE_TIMESTAMP that should be noted:

- Since the PICOS field is a logical extension of the timestamp, it should be possible to update both the milliseconds and PICOS portions of the new timestamp.
- The query must analyze ticks that may be in the DB before the query start time and after the query end time whose replacement timestamp lies between the start and end times.
- The replacement timestamps may not be greater than or equal to the replacement timestamp of the previous tick for all ticks in the input. In order to run aggregations, all ticks must have timestamps greater than or equal to the timestamp of the previous tick.
- The fields holding the replacement timestamp may not be populated for all input ticks (the default value for a missing timestamp field is 0).

To avoid issues that may arise due to the time drift of involved machines, network delays, or when subsequent ticks in the input hold smaller timestamp values, UPDATE_TIMESTAMP conducts the following procedures:

1. It changes the start time of the query to original start time - MAX_DELAY_OF_ORIGINAL_TIMESTAMP to make sure it processes all possible ticks that might have a new timestamp in the range of [start, end).
2. It changes the end time of the query to original end time + MAX_DELAY_OF_NEW_TIMESTAMP to make sure it processes all possible ticks that might have a new timestamp in the range of [start, end).
3. It filters all ticks by their new timestamps to make sure they are in the range [start, end).
4. If MAX_OUT_OF_ORDER_INTERVAL_MSEC is specified, it delays the ticks for the specified amount of time in order to have an opportunity to sort them into proper sequence by time.

While designing the query, please take into consideration that UPDATE_TIMESTAMP does not propagate ticks, alternative timestamps of which do not belong to the original query interval. Therefore, in order to avoid possible side effects resulting from processing of such ticks by source (input) subgraphs of UPDATE_TIMESTAMP EPs, it is generally advised to place UPDATE_TIMESTAMP EPs as close to source (input) nodes of the query graph as possible.

Python class name: UpdateTimestamp

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **TIMESTAMP_FIELD_NAME** (string)

Specifies the name of the input field, which is assumed to carry alternative timestamps in milliseconds or nanoseconds (see above). In other words, it is used to supply the milliseconds portion of the new timestamp or simply the new timestamp in nanoseconds.

- **TIMESTAMP_PSEC_FIELD_NAME** (optional, numeric)

Specifies the name of the input field, which is assumed to carry fractional (< 1msec) parts of alternative timestamps (in picoseconds). In other words, it is used to supply the PICO portion of the timestamp.
 Default: empty

- **MAX_OUT_OF_ORDER_INTERVAL_MSEC** (numeric, in milliseconds)

Specifies the maximum out-of-order interval for alternative timestamps, in other words minimum delay, after which output ticks can be propagated sorted by ascending values of alternative timestamps.

Consider the following:
 In order to handle out-of-order timestamps, the ticks need to be sorted by the new timestamp before being sent on to the rest of the query. Normally, in order to sort ticks, all of the ticks would need to be accumulated, sorted when the end of the input is reached, and then all of the ticks are released once the sort is complete. This process is extremely inefficient (in terms of both space and CPU time) and it also means that this couldn't be used with complex event processing (CEP). Instead, this EP requires that the user specify the maximum amount of delay that an out-of-order tick might incur in MAX_OUT_OF_ORDER_INTERVAL_MSEC. This means that as soon as MAX_OUT_OF_ORDER_INTERVAL_MSEC milliseconds have passed (based on the timestamps of later ticks), a tick can be sent along for processing by later steps. In addition, this means that we only need to sort at most the number of ticks in each MAX_OUT_OF_ORDER_INTERVAL_MSEC interval. Since the data might have a tick that is delayed by more than the MAX_OUT_OF_ORDER_INTERVAL_MSEC interval, the OUT_OF_ORDER_TIMESTAMP_HANDLING parameter tells the EP what to do with these ticks.
 Default: 0

- **MAX_DELAY_OF_ORIGINAL_TIMESTAMP** (numeric, in milliseconds)

Let us say the alternative timestamp is greater than the original one for a particular tick, i.e., the original timestamp is *delayed*. **MAX_DELAY_OF_ORIGINAL_TIMESTAMP** defines at most how far back it can be. Hence, it also defines how far to look back from the query start time in order to capture the minimal possible value of an alternative timestamp, which would still not be less than the query start time, i.e., how much earlier than the query start time to look in order to find ticks that may lie between the query start time and end time (affecting _START_TIME and _END_TIME). This parameter is used to adjust the query start time earlier. The only parameter that leads to accumulation of ticks in the EP is MAX_OUT_OF_ORDER_INTERVAL_MSEC.
 Default: 0

- **MAX_DELAY_OF_NEW_TIMESTAMP** (numeric, in milliseconds)

Let us say the alternative timestamp is less than the original timestamp for a particular tick, i.e., the alternative timestamp is *delayed*. MAX_DELAY_OF_NEW_TIMESTAMP defines at most how far back it can be. Hence, it also defines how far to look forward from the query end time in order to capture the maximal possible value of the alternative timestamp, which would still be less than the query end time, i.e., how much later than the query end time to look in order to find ticks that may lie between the query start time and end time (affecting _START_TIME and _END_TIME). This parameter is used to adjust the query end time later. The only parameter that leads to accumulation of ticks in the EP is MAX_OUT_OF_ORDER_INTERVAL_MSEC.
 Default: 0

- **OUT_OF_ORDER_TIMESTAMP_HANDLING** (enumerated type)

When only occasional, discrete values prevent alternative timestamps in the input time series from having a much lower out-of-order interval, it may be desirable not to complain on such values, but rather handle them in some way to achieve lower delay. Two possible values, USE_PREVIOUS_VALUE and USE_ORIGINAL_TIMESTAMP, of this parameter suggest two possible ways to handle such timestamps: either by assigning a previous propagated alternative timestamp to them, or by assigning the original timestamp respectively. Note that the latter still does not guarantee proper order in general, since the out-of-order interval may still be insufficient, in which case an exception will be thrown.
 Default: COMPLAIN

- **MAX_DELAY_HANDLING** (enumerated type)

Specifies the handling of alternative timestamps for which one of the maximal allowed delays is exceeded, in other words the alternative timestamp is out of the closed surroundings of the original timestamp defined by MAX_DELAY_OF_NEW_TIMESTAMP from the left and MAX_DELAY_OF_ORIGINAL_TIMESTAMP from the right. By default, an exception will be thrown in such cases. Three possible values of this parameter suggest three possible ways to handle such timestamps:
 DISCARD causes the respective tick to be thrown out.
 For USE_ORIGINAL_TIMESTAMP, the corresponding original timestamp is assigned.
 For USE_NEW_TIMESTAMP a new timestamp is tried. In this case, if a previous propagated timestamp is greater than the new timestamp, then the previous propagated timestamp is preferred. **NOTE: A previously propagated timestamp could be from a heartbeat.** When there is no previous propagated tick and the new timestamp falls behind the query start time, the latter is preferred, while query end time is preferred if the new timestamp exceeds it.

NOTE: the action, assumed by MAX_DELAY_HANDLING, is performed before any action is assumed by the OUT_OF_ORDER_TIMESTAMP_HANDLING parameter.
 Default: COMPLAIN

- **ZERO_TIMESTAMP_HANDLING** (enumerated type)

Specifies the handling of alternative timestamps for which the millisecond part is equal to 0. In other words, it tells the EP what to do with ticks that don't have replacement timestamps. Usually such timestamps are problematic and should be eliminated in some way. Currently, the PRESERVE_SEQUENCE value of this parameter allows for replacing such a timestamp by a maximal value among the least possible exchange time for it (TIMESTAMP-MAX_DELAY_OF_NEW_TIMESTAMP) and exchange time of the previous tick in the input sequence. These heuristics will allow for preserving the order of such a tick in output sequence if MAX_OUT_OF_ORDER_INTERVAL_MSEC is 0. Note that this handling takes place prior to any action assumed by the values of [OUT_OF_ORDER_TIMESTAMP_HANDLING](UPDATE_TIMESTAMP.md) and [MAX_DELAY_HANDLING](UPDATE_TIMESTAMP.md) parameters. In case if ZERO_TIMESTAMP_HANDLING parameter is set to NONE, alternative timestamp is treated as the day start time of the original timestamp. After than, actions, assumed by [OUT_OF_ORDER_TIMESTAMP_HANDLING](UPDATE_TIMESTAMP.md) and [MAX_DELAY_HANDLING](UPDATE_TIMESTAMP.md) parameters are performed, if applicable.
 Default: NONE

- **LOG_SEQUENCE_VIOLATIONS** (Boolean)

If set to true, then warnings about actions, assumed by non-default values of parameters OUT_OF_ORDER_TIMESTAMP_HANDLING, MAX_DELAY_HANDLING and ZERO_TIMESTAMP_HANDLING, are logged into the log file.
 Default: false

- **PROPAGATE_HEARTBEATS** (Boolean)

Specifies the way UPDATE_TIMESTAMP EP treats heartbeats. The value **NEVER** causes UPDATE_TIMESTAMP to ignore them. This is to eliminate the sometimes unlikely behavior of how heartbeats affect output tick timestamps (see above). The value **ALWAYS** causes UPDATE_TIMESTAMP to accept and propagate them. The empty value, the default behavior, causes UPDATE_TIMESTAMP to behave as if the value **ALWAYS** is specified, if the query is a CEP query, and as if the value **NEVER** is specified, if the query is not a CEP query.
 Default: empty

Examples:

```
UPDATE_TIMESTAMP(TIMESTAMP_FIELD_NAME="EXCHANGE_TIME")UPDATE_TIMESTAMP(TIMESTAMP_FIELD_NAME="EXCHANGE_TIME", MAX_OUT_OF_ORDER_INTERVAL_MSEC=2000, MAX_DELAY_OF_ORIGINAL_TIMESTAMP=5000, MAX_DELAY_OF_NEW_TIMESTAMP=5000)
```

See the UPDATE_TIMESTAMP_EXAMPLE example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
