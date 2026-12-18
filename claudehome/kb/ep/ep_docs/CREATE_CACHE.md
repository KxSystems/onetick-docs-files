---
name: CREATE_CACHE
kind: event_processor
category: Other
source: ep_guide/EP/CREATE_CACHE.htm
---

# CREATE_CACHE

## Query result caches

A family of event processors consisting of CREATE_CACHE, [READ_CACHE](READ_CACHE.md), [DELETE_CACHE](DELETE_CACHE.md) allow creation and manipulation of query result caches.

### The cache

Query result cache is a named in-memory object maintained on the server. As the name suggests, the object keeps query results, similar to how a database would. Series can be retrieved from a cache using the [READ_CACHE](READ_CACHE.md) event processor. The objective is usually to avoid repeated costly computation by caching the result of a query and reading the series from the cache when needed.

### Basic flow

The first step is to create a cache . The creation step does NOT populate the cache, it is only populated when an attempt is made to read the data from it. A simple way to create a cache CREATE_CACHE event processor takes a query name (file.otq::Query). This query will be used to populate the cache with data, when needed. Again, the cache is not populated by CREATE_CACHE.

There are alternative ways of creating the cache. For the cases where you're not sure where to put the CREATE_CACHE event processor (maybe there's ambiguity as to which query should create the cache), READ_CACHE has an option to specify the query to perform the creation on an as-needed basis.

There's also a configuration parameter QUERY_CACHES_FILE (see config_vars.html) that allows creating the caches from a description in the file (the format is described below. Conceptually, all these methods do the same thing as invocation of CREATE_CACHE.

The cache is populated when an attempt to read the data is made using the READ_CACHE event processor. If you read from the same cache twice in a row (using the exact same parameters, times, symbols in your READ_CACHE EP), the first time around READ_CACHE will run the query in question and return the data, but also store the data in the cache (unless explicitly told not to cache, see parameters). The second invocation of the same READ_CACHE request will return the data from the cache. (This is the behavior for value AUTOMATIC of the [READ_MODE](READ_CACHE.md) parameter of READ_CACHE, see its documentation for other options.)

So the idea is to always use READ_CACHE to fetch the data, knowing that it will run the underlying query only when needed, otherwise returning the cached results.

The cache can be disposed of using the DELETE_CACHE EP.

### Caching granularity and different time intervals

In the previous section, we described the case when READ_CACHE is invoked with the exact same parameters, symbols, times, etc. In this case, the cache naturally assumes that the result should be the same and returns that result. What happens when the query invocation is slightly different?

First off, if the values of $-parameters of the query are different across invocations (which is possible as READ_CACHE has an OTQ_PARAMS parameter), the results are assumed to be unrelated and are cached separately.

When only the symbols specified to the query differ across invocations, the query will need to be run for the previously missing symbols. The results for the symbols that were already cached from previous executions (assuming other parameters are the same) aren't recomputed.

**The most complicated question is: what happens when the start/end times specified are different across calls to READ_CACHE?**

By default (when INHERITABILITY parameter is set to 'true'), READ_CACHE will only run the query for intervals that are not already present in the cache. Note that this may mean that an invocation of READ_CACHE can cause the query to be executed for disjoint intervals.

For example, let's assume that we have times **T1 < T2 < T3 < T4**. If we run the query for interval **[T2, T3)** first, the result for that interval will be cached. If we then run the query for the interval **[T1, T4)**, the query will be run for intervals **[T1, T2)** and **[T3, T4)**, while the part in between will be fetched ("inherited") from the cache.

You can witness this behavior using the CACHE_EXAMPLE.otq. In this example, the underlying query is set to add the time when each tick is generated to the output. You can therefore see whether the tick comes from the cache or is computed when you run READ_CACHE. If you play with different intervals, you'll see that "older" ticks can be mixed with "new" ones.

This behavior introduces important requirements on the queries used in caching, discussed in the next section.

Note that this behavior of reusing existing intervals can be turned off (using INHERITABILITY), in which case you have to specify explicit time intervals that will be used in READ_CACHE.

### Underlying query requirements

While READ_CACHE will run any query, the way it coalesces intervals to minimize querying when INHERITABILITY is set to true, described in the previous section, implies requirements on the query. Since READ_CACHE will fetch previously computed time intervals from the cache, the results of the query must be consistent with respect to this partial computation. Namely:

**If the query is run for any intervals [A1, A2) and [B1, B2) and the results of these runs overlap in time, the overlapping parts of the result series should be the same.**

In other words, the query results should be invariant to the start/end times used. If the query doesn't satisfy this requirement, the query results will be inconsistent depending on what intervals were used and in what sequence, leading to strange, non-recurring results.

IMPORTANT: when caching with INHERITABILITY=true, only use queries whose results are invariant to start/end times specified.

It is interesting to note that the cached query in CACHE_EXAMPLE.otq (called slow_query) does not satisfy this requirement as it produces a field "computed_time" whose value obviously changes for every two executions. This field indicates which ticks were created via query execution and which were fetched from the cache.

When INHERITABILITY is false, CREATE_CACHE mandates that a predefined list of intervals that will be queried be specified via TIME_INTERVALS_TO_CACHE parameter. The cache will be maintained separately for every interval from the list. There's no issue of consistency in that case and the query semantics becomes less important.

### Query caches file

The caches can be pre-declared in a file specified by QUERY_CACHES_FILE parameter (see config_vars.html). In this case, there's no need to explicitly invoke CREATE_CACHE. The format of the file is as follows:

```
<VERSION_INFO VERSION="1"> </VERSION_INFO><CACHES> <CACHE ID="cache_name" OTQ_PATH="otq_file_path" ...> <TIME_INTERVALS> <TIME_INTERVAL START_TIME="YYYYMMDDhhmmss[.msec]" END_TIME="YYYYMMDDhhmmss[.msec]" /> ... <TIME_INTERVAL START_TIME="YYYYMMDDhhmmss[.msec]" END_TIME="YYYYMMDDhhmmss[.msec]" /> </TIME_INTERVALS> <OTQ_PARAMS> <OTQ_PARAM NAME="string" VALUE="string" /> ... <OTQ_PARAM NAME="string" VALUE="string" /> </OTQ_PARAMS> </CACHE></CACHES>
```

Supported properties for <CACHE> tag are INHERITABILITY, TIME_GRANULARITY, TIME_GRANULARITY_UNITS, TIMEZONE, ALLOW_SEARCH_TO_EVERYONE, ALLOW_DELETE_TO_EVERYONE and ALLOW_UPDATE_TO_EVERYONE - the same as [CREATE_CACHE](CREATE_CACHE.md) EP parameters. An example:

```
<VERSION_INFO VERSION="1"></VERSION_INFO><CACHES> <CACHE ID="test" OTQ_PATH="./queries.otq::test_query" INHERITABILITY="true" CACHE_EXPIRATION_INTERVAL=60> </CACHE></CACHES>
```

**Type:** Other

**Description:** Creates and configures a query result cache object but does not populate it.

To populate the cache and access the query results, it should first be created using CREATE_CACHE EP. Created cache would then be used by queries that include [READ_CACHE](READ_CACHE.md) EP with [READ_MODE](READ_CACHE.md) parameter set to QUERY_ONLY or AUTOMATIC.

Python class name: CreateCache

**Input:** None.

**Output:** Status tick.

**Parameters:**

- **CACHE_NAME** (string)

Name of the cache to be created. The cache names are global on the server that runs it, i.e. a cache created by one user can be used by another user who knows its name. See parameters below that allow controlling access to the cache. If the cache already exists, a corresponding status tick will be returned. If you intend the cache to be 'local' to the user, you can use an expression that computes a cache name based on the user's name.

- **OTQ_FILE_PATH** (string)

Path to the query that will be used to populate the cache, in **filename.otq::QueryName** (of course, THIS:: and [?THIS_DIR?](_reference/EvalStatements.md) can also be used) format. Only queries residing on the server that runs the CREATE_CACHE/READ_CACHE event processors are currently supported.

See the section on query requirements above to ensure that your query satisfies them.

- **INHERITABILITY** (Boolean)

Indicates whether results can be obtained by combining time intervals that were cached with intervals freshly computed to obtain results for larger intervals. See the section above that describes this behavior. Note that when this option is off, you are required to specify the allowed query intervals explicitly via TIME_INTERVALS_TO_CACHE parameter.

 Default: true
- **TIME_GRANULARITY** (integer)

Value N for seconds/days/months granularity means that start and end time of the query have to be on N second/day/month boundaries relative to start of the day/month/year. This doesn't affect the frequency of data within the cache, just the start and end dates.

For example,the combination of parameter values TIME_GRANULARITY=15, TIME_GRANULARITY_UNITS=DAYS indicates that the query's start/end time should be the 15th or the 30th day of any month.

Ignored, if TIME_GRANULARITY_UNITS=NONE.

- **OTQ_PARAMS** (string)

Otq params of the query to be cached.

- **TIME_GRANULARITY_UNITS** (enum)

Units used in TIME_GRANULARITY parameter. Possible values: NONE, DAYS, MONTHS, SECONDS.
 Default: NONE

- **TIMEZONE** (string)

Timezone of the query to be cached.
 Default: Local

- **TIME_INTERVALS_TO_CACHE** (string)

New line separated list of query start/end times in <start_time>,<end_time> format, where <start_time> and <end_time> should be in YYYYMMDDhhmmss[.msec] format. If specified only these time intervals can be cached. Ignored if INHERITABILITY=true.

- **ALLOW_DELETE_TO_EVERYONE** (Boolean)

When set to true everyone is allowed to delete the cache.
 Default: false

- **ALLOW_UPDATE_TO_EVERYONE** (Boolean)

When set to true everyone is allowed to update the cache.
 Default: false

- **ALLOW_SEARCH_TO_EVERYONE** (Boolean)

When set to true everyone is allowed to read the cached data.
 Default: true

- **CACHE_EXPIRATION_INTERVAL** (integer)

If set to a non-zero value determines the periodicity of cache clearing, in seconds. The cache will be cleared every X seconds, triggering new query executions when data is requested.
 Default: 0

**Access control:** Ability to run this event processor is regulated through the access control file (see QUERY_CACHING in REMOTE_OPERATIONS in OneTickInstallation&AdministrationGuide.html). Only roles specified in the access control file with CREATE_PERMISSION flag set to "true"/"YES" can use this event processor. If a user has several roles, she has access if it is allowed for at least one of her roles.
 Here is an example:

```
<remote_operations> ... <op id="QUERY_CACHING"> <allow role="developer" CREATE_PERMISSION="YES"/> </op> ...</remote_operations>
```

**Examples:**

CREATE_CACHE (Test,"query_path.otq::Query",true,0,,NONE,,)

Create cache named "Test" with otq file path "query_path.otq", with inheritability attribute, with no time granularity constraint.

See CACHE_EXAMPLE.otq

[READ_CACHE](READ_CACHE.md)

[DELETE_CACHE](DELETE_CACHE.md)
