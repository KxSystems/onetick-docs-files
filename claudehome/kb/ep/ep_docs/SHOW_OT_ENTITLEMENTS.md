---
name: SHOW_OT_ENTITLEMENTS
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_OT_ENTITLEMENTS.htm
---

# SHOW_OT_ENTITLEMENTS

**Type:** Other

**Description:** Shows configuration of OT_entitlements module that applies to the database of queried symbol(s). Only a specified part of the entitlements configuration, specified via EP parameter INFO_TYPE, is shown All output ticks have the timestamp of the query's start time.

Python class name: ShowOtEntitlements

**Input:** No input (this EP is a data source and should be the root of the graph).

**Output:** A tick for each entry of each component.

**Parameters:**

- **INFO_TYPE** (enumerated)

This parameter specifies the component to get information about. Possible options are USERNAME_ROLE_MAP, SYMBOL_PE, ROLE_PE_MAP, ROLE_TICK_TYPES_MAP and ROLE_SYMBOL_LIMITS:

 - **USERNAME_ROLE_MAP**

If the SHOW_FOR_ALL_USERS option is not specified, then EP shows the list of username and user role (user group) mappings to which the user has access:

 - OT_ENTITLEMENT_MODULE_ID
 - USERNAME
 - ROLE

Output example:

```
Index,Symbol,Time,OT_ENTITLEMENT_MODULE_ID,USERNAME,ROLE1,DEMO_DATABASE::,2020/01/15,09:30:00.000,OT_ENTITLE,developer,role1
```

If the SHOW_FOR_ALL_USERS option is specified, then the EP shows all username/role mappings.

 - **SYMBOL_PE**

For this parameter SHOW_FOR_ALL_USERS option will be skipped. The EP shows the list of symbol/PE mappings.

 - OT_ENTITLEMENT_MODULE_ID
 - SYMBOL
 - PE

Output example:

```
Index,Symbol,Time,OT_ENTITLEMENT_MODULE_ID,SYMBOL,PE1,DEMO_DATABASE::,2020/01/15 09:30:00.000,OT_ENTITLE,SYMBOL_0,0
```

 - **ROLE_TICK_TYPES_MAP**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the list of role, role type (allow or deny), comma-separated tick types information for the current user:

 - OT_ENTITLEMENT_MODULE_ID
 - ROLE
 - ROLE_TYPE
 - TICK_TYPES

Output example:

```
Index,Symbol,Time,OT_ENTITLEMENT_MODULE_ID,ROLE,ROLE_TYPE,TICK_TYPES1,DEMO_DATABASE::,2020/01/15 09:30:00.000,OT_ENTITLE,role1,allow,PRL,QTE
```

If the SHOW_FOR_ALL_USERS option is set, the EP shows the list of role, role type (allow or deny), comma-separated tick types information for all users

 - **ROLE_SYMBOL_LIMITS**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the list of roles to their symbol limits for the current user:

 - OT_ENTITLEMENT_MODULE_ID
 - ROLE
 - PER_ROLE_LIMIT
 - PER_USER_LIMIT

Output example:

```
Index,Symbol,Time,OT_ENTITLEMENT_MODULE_ID,ROLE,PER_ROLE_LIMIT,PER_USER_LIMIT1,DEMO_DATABASE::,2020/01/15 09:30:00.000,OT_ENTITLE,role1,2,30
```

If the SHOW_FOR_ALL_USERS option is set, the EP shows the list of roles to their symbol limits for all users.

 - **ROLE_PE_MAP**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the list of user roles (user groups) to their permissions for symbol groups for the current user:

 - OT_ENTITLEMENT_MODULE_ID
 - ROLE
 - PE
 - MIN_TICK_AGE

Output example:

```
Index,Symbol,Time,OT_ENTITLEMENT_MODULE_ID,ROLE,PE,MIN_TICK_AGE1,DEMO_DATABASE::,2020/01/15 09:30:00.000,OT_ENTITLE,role1,1,00:20:00
```

If SHOW_FOR_ALL_USERS is set, the EP shows the list of user roles (user groups) to their permissions for symbol groups for all users.

 - **ROLE_SYMBOL_MAP**

If the SHOW_FOR_ALL_USERS option is not set, the EP shows the list of user roles (user groups) to their permissions for symbols for the current user:

 - OT_ENTITLEMENT_MODULE_ID
 - ROLE
 - SYMBOL
 - MIN_TICK_AGE

Output example:

```
Index,Symbol,Time,OT_ENTITLEMENT_MODULE_ID,ROLE,SYMBOL,MIN_TICK_AGE1,FULL_DEMO_L1::,2020/01/15 09:30:00.000,OT_ENTITLE,role1,^A.*,00:20:00
```

If SHOW_FOR_ALL_USERS is set, the EP shows the list of user roles (user groups) to their permissions for symbols for all users.

- **SHOW_FOR_ALL_USERS** (Boolean)

If true, the EP will show information for all roles instead of the current user. Under OTHER_ROLE, the default permissions will be shown. For more details, see its meaning in different types.

Default: false

**Access control:**

By default, all users are allowed to use SHOW_FOR_ALL_USERS=true option. In order to prevent some roles from use of this option, while still allowing other uses of SHOW_OT_ENTITLEMENTS event processor to everyone, the following entry should be added to the access control file (using appropriate role names ):

```
<event_processors> <ep ID="SHOW_OT_ENTITLEMENTS" EXECUTE_ACCESS="true"> <allow role="role_X" SHOW_FOR_ALL_USERS_PERMISSION="false"/> <allow role="role_Y" SHOW_FOR_ALL_USERS_PERMISSION="false"/> </ep></event_processors>
```

**Examples:**

See the examples in show_ot_entitlemens_examples.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
