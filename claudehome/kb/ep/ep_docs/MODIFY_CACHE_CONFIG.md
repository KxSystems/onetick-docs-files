---
name: MODIFY_CACHE_CONFIG
kind: event_processor
category: Other
source: ep_guide/EP/MODIFY_CACHE_CONFIG.htm
---

# MODIFY_CACHE_CONFIG

**Type:** Other

**Description:** Modifies configuration of a cache object created using CREATE_CACHE, but does not populate it. Note that the contents of the cache object for which configuration modification was applied are not modified.
 If a cache object with specified name is not found, an exception is thrown. 

 Configuration parameters supported by this EP are OTQ_FILE_PATH, INHERITABILITY, TIME_GRANULARITY, OTQ_PARAMS, TIME_GRANULARITY_UNITS, TIMEZONE, TIME_INTERVALS_TO_CACHE, ALLOW_DELETE_TO_EVERYONE, ALLOW_SEARCH_TO_EVERYONE, ALLOW_UPDATE_TO_EVERYONE. You can find more information on these configuration parameters in [CREATE_CACHE](CREATE_CACHE.md).

Python class name: ModifyCacheConfig

**Input:** None.

**Output:** A single tick with a string field named STATUS, the value of which should be SUCCESS.

**Parameters:**

- **CACHE_NAME** (string)

 The name of the cache whose configuration should be changed.

- **CONFIG_PARAMETER_NAME** (string)

 The name of the configuration parameter to be changed.

- **CONFIG_PARAMETER_VALUE** (string)

 New value of configuration parameter.
