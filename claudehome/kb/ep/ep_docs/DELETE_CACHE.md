---
name: DELETE_CACHE
kind: event_processor
category: Other
source: ep_guide/EP/DELETE_CACHE.htm
---

# DELETE_CACHE

**Type:** Other

**Description:** Deletes entire or some part of query cache created by [CREATE_CACHE](CREATE_CACHE.md) event processor (EP) or configured in special file referred by QUERY_CACHES_FILE environment variable.

Python class name: DeleteCache

**Input:** None.

**Output:** Status tick.

**Parameters:**

- **CACHE_NAME** (string)

Name of the cache to be deleted.

- **APPLY_TO_ENTIRE_CACHE** (Boolean)

If true, deletes the cache for all symbols and time intervals.
 Default: true

- **PER_CACHE_OTQ_PARAMS** (string)

Deletes cache that have been associated with this otq parameters during its creation. Value of this parameter should be equal to the value of PER_CACHE_OTQ_PARAMS of READ_CACHE EP

**Access control:** Cache creator has permission to delete cache, limitations for other users should be applied through access control file (QUERY_CACHING operation in REMOTE_OPERATIONS). Only roles, specified in access control file with DELETE_PERMISSION flag set to "true", can use this event processor. If a user has several roles, she has access if it is allowed for at least one of her roles.

Here is an example:

<allow role="developer" CREATE_PERMISSION="YES" DELETE_PERMISSION="YES"/>

**Note:** Database name must be provided in the non-bound symbols list of the query to which this EP belongs. Database name specified in tick type does not overwrite the data of non-bound symbols list.

**Examples:**

DELETE_CACHE (Test,true)

Delete information about all symbols and time intervals from cache named "Test".

See CACHE_EXAMPLE.otq

[READ_CACHE](READ_CACHE.md)

[CREATE_CACHE](CREATE_CACHE.md)
