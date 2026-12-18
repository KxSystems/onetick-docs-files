---
name: WALLET_MANAGER_FEEDBACK
kind: event_processor
category: Other
source: ep_guide/EP/OM/WALLET_MANAGER_FEEDBACK.htm
---

# WALLET_MANAGER_FEEDBACK

**Type:** Other

**Description:** Passes ticks back to OM/WALLET_MANAGER EP.

Python class name: Om_walletManagerFeedback

**Input:** Matched orders and cancellations.

EP works directly with [OM/WALLET_MANAGER](WALLET_MANAGER.md) EP, propagating its input ticks to OM/WALLET_MANAGER using an internal queue. The explicit connection between the two EPs does not exist to prevent cycles in the query graph.
