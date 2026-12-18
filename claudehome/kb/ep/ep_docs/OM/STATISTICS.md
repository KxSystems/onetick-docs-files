---
name: STATISTICS
kind: event_processor
category: Other
source: ep_guide/EP/OM/STATISTICS.htm
---

# STATISTICS

**Type:** Other

**Description:** Allows computing statistics values based on its input ticks, using the corresponding compute_statistics.otq file. Computed statistics values are stored in memory and can be accessed by the [GET_STATISTICS](../_reference/BuiltIn.md) function. See back-testing document for more details.

Python class name: OmStatistics

**Input:** ORDER_UPD, TRADE_UPD, and other ticks that can be used by the provided statistics computer OTQ file to compute the statistics.

**Output:** None.

**Parameters:**

- **DEFAULT_STATISTICS_COMPUTER_OTQ_PARAMS** (string)

Parameters for default statistics computation OTQ file. The default statistics computer OTQ file should reside in $OM_HOME/compute_statistics.otq.
 Default: empty

- **CUSTOM_STATISTICS_COMPUTER_OTQ** (string)

Custom statistics computation OTQ file to compute additional statistics not computed by default.
 Default: empty

- **CUSTOM_STATISTICS_COMPUTER_OTQ_PARAMS** (string)

Parameters for custom statistics computation OTQ file.
 Default: empty

- **COMPUTE_DEFAULT_STATISTICS** (Boolean)

Compute default statistics. The parameter is relevant only if CUSTOM_STATISTICS_COMPUTER_OTQ is given.
 Default: false

- **STATISTICS_COMPUTATION_INTERVAL** (Seconds)

Time interval for computing statistics values.
 Default: 1

**Examples:**

```
OM/STATISTICS()
```

Compute default statistics.
