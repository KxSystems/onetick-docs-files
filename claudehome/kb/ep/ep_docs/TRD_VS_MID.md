---
name: TRD_VS_MID
kind: event_processor
category: Filter
source: ep_guide/EP/TRD_VS_MID.htm
---

# TRD_VS_MID

**Type:** Filter

**Description:** Propagates trade ticks based on the comparison of their price the prevailing mid-quote at the time. **MID_QUOTE = (ASK_PRICE+BID_PRICE) / 2**

Python class name: TrdVsMid

**Input:** A time series of ticks containing a field **PRICE**, and a time series of ticks containing fields named **ASK_PRICE** and **BID_PRICE**. Both input EPs that connect to TRD_VS_MID EP must have node names, and the input EP for the quote branch must have node name QTE. If only one EP is present at the input of TRD_VS_MID EP, its tick type must be TRD+QTE.

**Output:** A time series of filtered ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **RELATIONSHIP_TO_QUOTE** (LT|LE|EQ|NE|GE|GT)
 Default value: GE

**Examples:** Only keep trade ticks that were made below the mid-spread:

TRD_VS_MID (false, LT)

See the TRD_VS_MID example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, comparison, filter, screen, price, mid-quote, logical test
