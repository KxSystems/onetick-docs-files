---
name: OBAggregations
kind: reference
category: Guide
source: ep_guide/EP/OBAggregations.htm
---

# OBAggregations

Order Book aggregations are:

1. [OB_NUM_LEVELS](../OB_NUM_LEVELS.md)
2. [OB_SIZE](../OB_SIZE.md)
3. [OB_SNAPSHOT](../OB_SNAPSHOT.md)
4. [OB_SNAPSHOT_FLAT](../OB_SNAPSHOT_FLAT.md)
5. [OB_SNAPSHOT_WIDE](../OB_SNAPSHOT_WIDE.md)
6. [OB_SUMMARY](../OB_SUMMARY.md)
7. [OB_VWAP](../OB_VWAP.md)

# Filtering of book data

To apply filtering to order book ticks, you can implement one of the following approaches:

1. Use [OB_SNAPSHOT](../OB_SNAPSHOT.md) EP with SHOW_ONLY_CHANGES to compute the order book with the desired parameters, apply the needed filtering logic on the output of this EP, then apply the OB_... EP that will produce the output in the desired format. Notice that the latter OB_... EP can accept multiple inputs, so you can use different filtering for different sources of book data. This approach does not have negative impact on performance of book queries. Also, with this approach filtering can be applied not only to the fields that are a part of the book's state key, but also to other fields, as long as a user makes sure that delete ticks (ticks with SIZE=0) are not deleted for a state key for which some ticks with non-zero SIZE were propagated.
2. Use filtering logic before the first OB... EP. In this case, filtering must be applied only to the fields that are a part of the book's state key.

See also, [notes on Aggregations specific to Order Books](Aggregations.md)

[Aggregations](Aggregations.md)

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)
