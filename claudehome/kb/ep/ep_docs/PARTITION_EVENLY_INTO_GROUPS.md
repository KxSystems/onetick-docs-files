---
name: PARTITION_EVENLY_INTO_GROUPS
kind: event_processor
category: Aggregation
source: ep_guide/EP/PARTITION_EVENLY_INTO_GROUPS.htm
---

# PARTITION_EVENLY_INTO_GROUPS

**Type:** Aggregation

**Description:** For each bucket, this EP breaks ticks into the specified number of groups (NUMBER_OF_GROUPS) by the specified field (FIELD_TO_PARTITION) in a way that the sums of the specified weight fields (WEIGHT_FIELD) in each group are as close as possible.

Python class name: PartitionEvenlyIntoGroups

**Input:** A time series of ticks

**Output:** A time series of ticks

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- **FIELD_TO_PARTITION** (string)

Specifies the tick field that will be partitioned.

- **WEIGHT_FIELD** (string)

Specifies the tick field, the values of which are evaluated as weight; and then, the partitioning is be applied, so that the total weight of the groups are as close as possible.

- **NUMBER_OF_GROUPS** (integer)

Specifies the target number of partitions to which the tick should be divided.

**Example:**

Assuming that we are receiving the following feed:

```
SYMBOL1, SIZE=10, TYPE="A", OTHER_FIELDS...SYMBOL1, SIZE=20, TYPE="B", OTHER_FIELDS...SYMBOL1, SIZE=30, TYPE="C", OTHER_FIELDS...SYMBOL1, SIZE=35, TYPE="D", OTHER_FIELDS...SYMBOL1, SIZE=4, TYPE="E", OTHER_FIELDS...
```

When we execute the following:

PARTITION_EVENLY_INTO_GROUPS(WEIGHT_FIELD=SIZE,FIELD_TO_PARTITION=TYPE,NUMBER_OF_GROUPS=2)

we get the following two groups:

- The first group (with the calculated weight of 50):

```
FIELD_TO_PARTITION="B", GROUP_ID=0FIELD_TO_PARTITION="C", GROUP_ID=0
```

- And the second group (with the calculated weight of 49):

```
FIELD_TO_PARTITION="A", GROUP_ID=1FIELD_TO_PARTITION="D", GROUP_ID=1FIELD_TO_PARTITION="E", GROUP_ID=1
```

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, total, sum, summary, amount
