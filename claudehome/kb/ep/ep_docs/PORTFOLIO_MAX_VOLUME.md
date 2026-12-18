---
name: PORTFOLIO_MAX_VOLUME
kind: event_processor
category: Guide
source: ep_guide/EP/PORTFOLIO_MAX_VOLUME.htm
---

# PORTFOLIO_MAX_VOLUME

﻿

**Description:** An example aggregation processor to demonstrate portfolio level calculations by computing the volume of the most active security.

**Input:** A time series of ticks containing fields named SIZE.

**Output:** A time series of ticks with two fields named VALUE and SYMBOL_NAME.

**Parameters:**

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)

**Note:** When the parameter IS_RUNNING_AGGR is set to true, corrections and cancellations ARE NOT taken into account and the first is not recomputed - to be added in the future.
