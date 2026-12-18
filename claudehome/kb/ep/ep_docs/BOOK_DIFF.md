---
name: BOOK_DIFF
kind: event_processor
category: Transformer
source: ep_guide/EP/BOOK_DIFF.htm
---

# BOOK_DIFF

**Type:** Transformer

**Description:** Performs book diffing for every pair of consecutive ticks, each representing a flat book of a fixed depth.

This EP can be thought to be an operation, opposite to [OB_SNAPSHOT_FLAT](OB_SNAPSHOT_FLAT.md) EP. Every input tick, different from the previous one, results in a series of output PRL ticks to be propagated, each carrying information about a level deletion, addition or update.

Python class name: BookDiff

**Input:** A time series of flat book ticks, just like the result of [OB_SNAPSHOT_FLAT](OB_SNAPSHOT_FLAT.md) EP.
 More precisely, for a fixed depth N of the flat book, input ticks should carry the fields BID_<FIELD_NAME>K and ASK_<FIELD_NAME>K, where 1 <= K <= N and <FIELD_NAME> ranges over a specific set of fields F, among which PRICE and SIZE are mandatory.

Tick descriptor changes are not allowed in this event processor.

**Output** A time series of PRL ticks, carrying information about a level deletion, addition, or update.
 Each tick carries the fields from the above-mentioned set F, plus BUY_SELL_FLAG, RECORD_TYPE, TICK_STATUS, and DELETED_TIME. BUY_SELL_FLAG carries the side (0 - bid, 1 - ask), the rest are for internal use.

**Parameters:** 

 INCLUDE_INITIAL_BOOK (Boolean)
- **** If set to true, the output of this EP begins with an initial order book, which consists of a sequence of ticks that have RECORD_TYPE field values, B, Z, R, R, R, ..., E. 

**Example:**

See BOOK_DIFF_EXAMPLE.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: book, flat book, book diffing, PRL
