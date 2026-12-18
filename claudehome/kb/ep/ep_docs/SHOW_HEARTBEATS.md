---
name: SHOW_HEARTBEATS
kind: event_processor
category: Filter
source: ep_guide/EP/SHOW_HEARTBEATS.htm
---

# SHOW_HEARTBEATS

**Type:** Filter

**Description:** This event processor generates a tick per heartbeat (timer event). The CURRENT_TIME field carries the time of the heartbeat.

Python class name: ShowHeartbeats

**Input:** A time series of ticks.

**Output:** A tick for each arriving heartbeat.

**Parameters:**

- **HEARTBEAT_LISTEN_MODE** (enum)

The possible values are ACTIVE and PASSIVE. If the listening mode is ACTIVE the EP will show all possible heartbeats which can be passed to the query, otherwise it will show the same frequency of heartbeats which will be actually passed to the query after removing the SHOW_HEARTBEATS EP.
 For example if a query consists of a single aggregation EP with time buckets, then it will get a heartbeat once per each bucket interval. But after adding SHOW_HEARTBEATS EP with ACTIVE heartbeat listening mode to the it the frequency of heartbeats will increase to the maximal possible value and they will be shown by the EP. To see the heartbeats of the same frequency as in initial query the PASSIVE listening mode should be used.
 Default: ACTIVE

**Examples:** Show all arriving heartbeats:

SHOW_HEARTBEATS (HEARTBEAT_LISTENING_MODE = PASSIVE)

See the SHOW_HEARTBEATS example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: system, heartbeat, show, flag
