---
name: READ_CACHE
kind: event_processor
category: Other
source: ep_guide/EP/READ_CACHE.htm
---

# READ_CACHE

**Type:** Other

**Description:** Returns cached results of a query from a **[query result cache](CREATE_CACHE.md)** or performs a new query if appropriate parameters are set. The cache should first be created, usually via [CREATE_CACHE](CREATE_CACHE.md) event processor (EP). There are alternative options for cache creation, including a [QUERY_CACHES_FILE](CREATE_CACHE.md) or by setting the parameter CREATE_CACHE_QUERY of this event processor.

If symbols have _PARAM_START_TIME/_PARAM_END_TIME symbol parameters defined, these are used to define the caching/querying interval. These parameters, as well as the _CLOSURE symbol parameter, are not used to differentiate the series in the result. In other words, if there are identical symbols **A** in the query with different values of _PARAM_START_TIME and _PARAM_END_TIME, these will map to the same cached series and the parameter values will be dropped in the result, as they are used to determine the query/caching interval.

When symbol date is specified, symbol is translated and stored in cache in its database's symbology.

The cache is stored on the machine where the READ_CACHE EP is executed.

Python class name: ReadCache

**Input:** None.

Database name must be provided in the non-bound symbols list of the query to which this EP belongs. Database name specified in the tick type (e.g. DB::TRD) does not overwrite the database specified in the non-bound symbols list.

**Output:** A time series of ticks, one for each security.

**Parameters:**

- **CACHE_NAME** (string)

Name of the cache to be created. See [CACHE_NAME in CREATE_CACHE](CREATE_CACHE.md).

- **READ_MODE** (enum)

If set to CACHE_ONLY, only cached results are returned and queries are not performed. If set to QUERY_ONLY the query is run irrespective of whether the result is already available in the cache. AUTOMATIC mode performs the query if the data is not found in the cache (see the section on caching [granularity](CREATE_CACHE.md) for a description of how various parts of the result are cached).
 Default: AUTOMATIC

- **UPDATE_CACHE** (Boolean)

 If set to true, updates the cached data if READ_MODE=QUERY_ONLY or if READ_MODE=AUTOMATIC and the result data not found in the cache. Otherwise, the cache remains unchanged.
 Default: true

- **PER_CACHE_OTQ_PARAMS** (string)

A comma-separated list of otq parameters values of which should override the values specified for those otq parameters as part of OTQ_PARAMS that was specified during creation of this cache. The query result will be cached separately for each unique combination of values of these otq parameters

- **CREATE_CACHE_QUERY** (string)

If a cache with the given name is not present, the query provided in this param will be invoked, which should contain [CREATE_CACHE](CREATE_CACHE.md) EP to create the corresponding cache.

**Access control:** Cache creator has permission to read and update the cache, limitations for other users should be applied through access control file (QUERY_CACHING in Remote Operations section of OneTickInstallation&AdministrationGuide.html).
 Roles specified in the access control file with UPDATE_PERMISSION flag set to "true" can read or modify a cache through this event processor.
 Roles specified in the access control file with SEARCH_PERMISSION flag set to "false" do not have read permission.

If a user has several roles, she has access if it is allowed for at least one of her roles.

Here is an example where the role 'developer' has permission to read from the cache but not to modify it:

```
<remote_operations> ... <op id="QUERY_CACHING"> <allow role="developer" UPDATE_PERMISSION="NO" SEARCH_PERMISSION="YES"/> </op> ...</remote_operations>
```

**Examples:**

Return cached values for the input symbols from a cache named "Test", do not perform a query if the data is missing:

READ_CACHE (Test,CACHE_ONLY)

 

See CACHE_EXAMPLE.otq

[CREATE_CACHE](CREATE_CACHE.md)

[DELETE_CACHE](DELETE_CACHE.md)
