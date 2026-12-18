---
name: STRATEGY_DB_MANAGER
kind: event_processor
category: Other
source: ep_guide/EP/OM/STRATEGY_DB_MANAGER.htm
---

# STRATEGY_DB_MANAGER

**Type:** Other

**Description:** This event processor is a part of the order management framework. It manages the database that is designed to store the Order-Management-System-related strategies, the users, and the relationships among them. The following UML diagram describes the underlying database:

Pay attention to the *strategies* and *strategy_instances* databases:

- In the *strategies* table, we specify strategy OTQ files
- In the *strategy_instances* table, we enrich the strategy query with specific OTQ parameters

The relationships between user accounts and strategies are defined in *the roles_strategy_groups* table.
 Users are grouped in the *roles* table, and strategies are grouped in the *strategy_groups* table; permissions are granted based on what kind of permission does a role have on a strategy group. There are 3 possible permissions:

1. **View permission**
 Users who have this permission can only run queries that view the results of a running strategy.
2. **Execute permission**
 Besides the View permission privileges, users who have this permission can also start and stop strategies.
3. **Edit permission**
 Being the highest permission, besides the aforementioned privileges, users who have it can also edit strategies, add or delete new users, and fully manage this database. This permission must be granted only to a small group of administrators.

There is a special way to add the first admin user with the **Edit** permission. For that, you have to initialize the OM.ROOT_USER ONE_TICK_CONFIG variable. However, once you initialize it, you should specify the already-existing username in OM.ROOT_USER.

The username in the database must match a username of the computer account, as we automatically pick it to identify a user.

Python class name: OmStrategyDbManager

**Input:** None

**Output:** None

**Symbols list:** Specifying the database against which the query that contains **OM/STRATEGY_DB_MANAGER** EP should run is not critical, as we will create the underlying database under the OM.ROOT folder, anyway. Typically, we are using LOCAL::. Specifying the tick type is not critical as well, and you can specify anything for it.

**Parameters:**

- **ACTION** (string)

The action to be performed. Those are the supported actions **ADD_ROLE**, **ADD_STRATEGY**, **ADD_STRATEGY_GROUP**, **ADD_STRATEGY_INSTANCE**, **ADD_USER**, **ATTACH_STRATEGY_GROUP_TO_ROLE**, **DETACH_STRATEGY_GROUP_FROM_ROLE**, **REMOVE_ROLE**, **REMOVE_STRATEGY**, **REMOVE_STRATEGY_GROUP**, **REMOVE_STRATEGY_INSTANCE**, and **REMOVE_USER**
 You have to fill the needed fields according to the UML diagram to perform the action. For example if you want to **ADD_USER** you should specify **USERNAME** and **ROLE**, or if you want to **ATTACH_STRATEGY_GROUP_TO_ROLE** you should specify also **STRATEGY_GROUP**, **ROLE** and **PERMISSION** fields

- **ROLE** (string)

Role name.

- **STRATEGY_GROUP** (string)

Strategy group name.

- **USERNAME** (string)

Accounts table username.

- **STRATEGY** (string)

Strategy name.

- **STRATEGY_INSTANCE** (string)

Strategy instance name.

- **PERMISSION** (integer)

 0 - for no permission
 1 - for view permission
 2 - for execute permission
 3 - for edit permission

 The edit permission should be given to admin group members usually. 

Default:0

- **STRATEGY_PATH** (string)

Strategy otq query path that is visible from our SQL DBs.

- **STRATEGY_INSTANCE_PARAMS** (string)

Comma separated list of strategy otq parameters.
