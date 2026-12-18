---
name: ORDER_PROCESSOR
kind: event_processor
category: Other
source: ep_guide/EP/OM/ORDER_PROCESSOR.htm
---

# ORDER_PROCESSOR

**Type:** Other

**Description:** Used to place orders in trading strategies in both real-time (to be released) and back-testing modes. In real-time mode it sends orders to the market. In back-testing mode it sends orders to the exchange simulator or to a child (execution) strategy.

Python class name: OmOrderProcessor

**Input:** Order action ticks

**Output:** The original tick plus CLIENT_REF1 field if it was not present in the original tick. This field should be unique.
