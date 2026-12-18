---
name: CREATE_TICK_BLOCKS
kind: event_processor
category: Other
source: ep_guide/EP/CREATE_TICK_BLOCKS.htm
---

# CREATE_TICK_BLOCKS

**Type:** Other

**Description:** Creates tick blocks (where each field is a vector of values) from stream of ticks (see [TickBlocks.htm](_reference/TickBlocks.md) for the description of tick blocks and their processing). Each tick block consists of up to PERF.MAX_TICK_BLOCK_SIZErows. An exception is thrown if CREATE_TICK_BLOCKS EP is used in the query that includes event processors incompatible with tick blocks, [DECLARE_STATE_VARIABLES](DECLARE_STATE_VARIABLES.md) EP and order book aggregation EPs. An exception is also thrown if CREATE_TICK_BLOCKS EP is used in a CEP query. This EP will simply propagate its input if its input is tick blocks. Creation of tick blocks from a stream of ticks is relatively slow, but if some EPs on the putput of CREATE_TICK_BLOCKS have built-in support of tick blocks, those EPs can produce enough time savings to justify use of CREATE_TICK_BLOCKS EP. Nonetheless, this EP is mostly used for testing purposes (because it makes it easy to test how other EPs handle tick blocks).  

Python class name: CreateTickBlocks

**Input:** Time series of ticks

**Output:** A time series of ticks, propagated in the form of per-field vectors of values.

See CREATE_TICK_BLOCKS.otq.

Tags: Data.Edit, query, node
