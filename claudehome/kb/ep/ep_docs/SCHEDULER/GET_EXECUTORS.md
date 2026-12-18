---
name: GET_EXECUTORS
kind: event_processor
category: Other
source: ep_guide/EP/SCHEDULER/GET_EXECUTORS.htm
---

# GET_EXECUTORS

## Scheduler

Scheduler is a module which helps to start and terminate cloud instances, based on current load and configuration.

The SCHEDULER/GET_EXECUTORS EP allows you to request a list of tick servers from the Scheduler for executing tasks. It is useful in scenarios where tasks can be parallelized across multiple servers, such as raw data loading. An example is OneTick Cluster Archive Loader which utilizes this EP under the hood, when configured to use a non-Kubernetes cluster, in order to execute loading commands concurrently, on multiple hosts. 

### Usage

In order to be able to run this EP, Scheduler has to be configured. Please refer to Scheduler documention for more information.

The client locator should have Scheduler Cluster configured. For this, the CLUSTER tag should have JOB_CLIENT set to NATIVE and SCHEDULER attribute should be set to the proper Scheduler address

```
 <CLUSTERS> <CLUSTER ID="SCHEDULER_CLUSTER" JOB_CLIENT="NATIVE" SCHEDULER="address:port" /> </CLUSTERS>
```

When using a client locator file with MASTER_AM_SERVERS section, there is no need to manually configure the cluster, as it will be automatically auto-discovered

Once such a configuration is provided, this EP can be run. As a result, a list of tick servers will be obtained. These tick servers can be used to execute commands using [COMMAND_EXECUTE](../COMMAND_EXECUTE.md) EP

### Response

If there are available tick servers, their addresses will be returned in the ADDRESS:PORT format in an output field TICK_SERVER_ADDRESS. For every requested task, a new tick will be produced.

### Behavior and Error Handling

In case there are not enough already running tick servers, the Scheduler will try to allocate new cloud instances and return addresses of tick servers from these host instances. If the request cannot be immediately fulfilled due to the Scheduler reaching the maximum number of host instances, a per-symbol warning All running instances are busy and a new instance cannot be started for now because the maximum number of instances is reached with error code omd::SymbolError::LIMIT_IS_REACHED will be produced. The Scheduler will then wait until resources become available and propagate the addresses of tick servers as soon as new host instances can be allocated or existing tick server hosts become available.

If the Scheduler for the requested cluster is disabled during the SCHEDULER/GET_EXECUTORS EP run, the request will fail with the message Scheduler was disabled for the cluster and a per-symbol error code omd::SymbolError::EXECUTED_COMMAND_ERROR.

All allocated instances for the current cluster are terminated when the Scheduler becomes disabled for this cluster.

**Type:** Other

**Description:** Request a list of tick servers from the Scheduler for execution of tasks.

Python class name: SchedulerGetExecutors

**Input:** None.

**Output:** A time series of ticks.

**Parameters:**

- **CLUSTER_ID** (string)

The unique ID of a cluster from which tick servers are requested.
 The EP will fail, if the cluster ID of a non-existing cluster is specified or the cluster is not configured to use scheduler.

- **NUM_TASKS** (integer)

A number of tasks which need to be started.
 The scheduler will produce a separate tick for every requested task, with the tick containing the address of the tick server.

- **NUM_TASKS_PER_HOST** (integer)

Maximal number of tasks which can be executed on the same tick server host.

- **USE_PUBLIC_ADDRESSES** (Boolean)

Tells Scheduler whether a public or a private address of the tick server host should be returned.

**Examples:**

See the GET_EXECUTORS_FOR_2_TASKS example in SCHEDULER_GET_EXECUTORS_EXAMPLE.otq.

[Other Processors](../_reference/OtherProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: scheduler, task, executor, worker
