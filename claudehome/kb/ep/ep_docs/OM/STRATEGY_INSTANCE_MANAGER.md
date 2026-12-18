---
name: STRATEGY_INSTANCE_MANAGER
kind: event_processor
category: Other
source: ep_guide/EP/OM/STRATEGY_INSTANCE_MANAGER.htm
---

# STRATEGY_INSTANCE_MANAGER

**Type:** Other

**Description:** This event processor is a part of the order management framework. It controls trading strategy instance execution processes.

Python class name: OmStrategyInstanceManager

**Input:** None

**Output:** The underlying strategy output that has the **OM_OUTPUT** tag, if applicable.

**Symbols list:** The query that contains the **OM/STRATEGY_INSTANCE_MANAGER** EP must run against the following template database:

```
<db ID="BASE_STRATEGY_DB" SYMBOLOGY="OM" > <FEED TYPE="db_view"> <options view_support="1" pass_symbol_params_in_subscription="true" force_book_inserter_checking="true" /> </FEED> <LOCATIONS> <location access_method="file" location="dummy" start_time="20050101000000" end_time="20200101000000" /> </LOCATIONS></db>
```

You can only change the database ID. A typical query symbol looks like this: BASE_STRATEGY_DB::GOOGL.

The tick type is not critical: any tick type you specify should work.

**Symbol parameters:** All symbol parameters that we specify here are passed to the underlying strategy instance query as symbol parameters.

**Parameters:**

- **STRATEGY_INSTANCE_NAME** (string)

The strategy instance name, that is stored in database, created via the [OM/STRATEGY_DB_MANAGER](STRATEGY_DB_MANAGER.md) EP.

- **ACTION** (string)

The action to be performed with the selected strategy instance. Supported values are:

 - **SUBSCRIBE_SYMBOLS**: Starts the strategy instance for a given set of pure symbols if the strategy is not running; otherwise, if the strategy is already up, it subscribes the set of pure symbols to the running strategy. The start and end times of the query are not critical for this action, since we will execute it for 2 seconds, anyway.
 No output is expected for this action.
 - **VIEW_SYMBOLS**: With this action you can view the output ticks of your strategy instance query.
 Note, that before running a query with VIEW_SYMBOLS, you have to run a query for the same set of symbols with the SUBSCRIBE_SYMBOLS action. You will see the results of your strategy instance in a period specified via the query start/end; hence, as the strategy instance query generates output ticks in the realtime mode, your query also must be a CEP.
 It is also important to note that when the top-level (that is, the **OM/STRATEGY_INSTANCE_MANAGER**) query ends or the user manually stops it, the underlying strategy instance remains up and running. That is because this action does not make any changes to the running strategy: it merely shows the result ticks of the strategy instance query.
 - **UNSUBSCRIBE_SYMBOLS**: Unsubscribes the specified symbols from the strategy instance query.
 Like in the case of the SUBSCRIBE_SYMBOLS action, the start and end times of the query are not critical for this action, since we will execute it for 2 seconds anyway.
 No output is expected for this action.
 - **STOP_STRATEGY**: Stops the strategy instance query; that is, it unsubscribes from all subscribed symbols. For this action, the start and end times of the query are not critical for this action, as well.
 No output is expected for this action.
