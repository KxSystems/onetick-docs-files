---
name: REPLICATE
kind: event_processor
category: Other
source: ep_guide/EP/REPLICATE.htm
---

# REPLICATE

**Type:** Other

**Description:** Creates a replica of all input branches for each symbol bound to this node. Inputs of this node are input streams for each bound symbol. The output of this node is the same as its input. REPLICATE should be used in graphs when the sources of an event processor (EP) need to be replicated for different sets of symbols. In such a case, REPLICATE should be made a source of that EP.

REPLICATE is used when the user wants to replicate many streams that enter merge (or PRESORT) but some securities need to use a different branch. REPLICATE simply replicates its input branches for all symbols bound to it and propagates those branches to MERGE (PRESORT) as if those were directly connected.

Python class name: Replicate

**Input:** One or more time series for each bound symbol.

**Output:** Unchanged series of input ticks.

**Example**: In cases when need replicate specific branch of whole graph for some symbols without changing security list. used **REPLICATE** EP

See the REPLICATE example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, replicate, copy, inputs, input branches, node
