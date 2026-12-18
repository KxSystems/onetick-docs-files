---
name: MODIFY_ACCESS_CONTROL
kind: event_processor
category: Other
source: ep_guide/EP/MODIFY_ACCESS_CONTROL.htm
---

# MODIFY_ACCESS_CONTROL

**Type:** Other

**Description:** Modifies the content of ACCESS_CONTROL_FILE by adding or removing permissions for different users/roles. It can be configured to modify access control recursively on all accessible hosts or on an explicit host by specifying host name as a query symbol (represented as "REMOTE@server_ip:server_port").

In order to update access control file ALLOW_REMOTE_CONTROL should be enabled in OneTick config and user should have permissions for MODIFY_ACCESS_CONTROL remote operation on the host (see The Remote Operation section in OneTick Installation and Administration Guide).

Returns a tick per accessed server with either SUCCESS or FAIL:<error message> in STATUS field. All output ticks have the timestamp of the query start time.

Python class name: ModifyAccessControl

**Input:** No input (this EP is a data source and should be the root of the graph).

**Output:** A tick for each accessed server.

**Parameters:**

- **ENTRY_TYPE** (enumerated)

This parameter the access category to modify. Possible options are:

 - ROLE
 - DATABASE
 - EVENT_PROCESSOR
 - REMOTE_OPERATION
 - RESOURCE

- **ACTION** (enumerated)

The operation to perform for the specified component. Possible options are:

 - ADD
 - MOD
 - REMOVE

Note that MOD will add the entry if the entry is missing in access control file.

- **ROLE_NAME**

The role for which requested action should be performed.

- **USER**

The user for which requested action should be performed. Should be specified only with ROLE entry type.

- **DATABASE**

The database ID for which requested action should be performed. Should be specified only with DATABASE entry type.

- **EVENT_PROCESSOR**

The event processor for which requested action should be performed. Should be specified only with EVENT_PROCESSOR entry type.

A not complete list of supported configurable event processors are added as enumeration options (it is possible to specify any EP).

- **REMOTE_OPERATION**

The remote operation for which requested action should be performed. Should be specified only with REMOTE_OPERATION entry type.

A not complete list of supported remote operations are added as enumeration options (it is possible to specify any remote operation).

- **RESOURCE**

The resource ID for which requested action should be performed. Should be specified only with RESOURCE entry type.

A not complete list of supported monitoring resources are added as enumeration options (it is possible to specify any resource).

- **PROPERTY_VALUE**

The new value of the property specified by PROPERTY_NAME.

- **PROPERTY_NAME**

The property to update for the specified entry/role. The property is dropped if used with REMOVE action, .

- **DEEP_SCAN** (Boolean)

If true, the EP will perform a deeper scan to modify the access control on all accessible host.

Default value: false

- **SKIP_LOCAL_HOST** (Boolean)

If true, the EP will not modify the access control of the host initiating the query (client host or the first tick server host).

Default value: false

**Examples:**

See the examples in modify_access_control_example.otq.

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
