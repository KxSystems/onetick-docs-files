---
name: TRD_VS_QUOTE
kind: event_processor
category: Filter
source: ep_guide/EP/TRD_VS_QUOTE.htm
---

# TRD_VS_QUOTE

**Type:** Filter

**Description:** Propagates trade ticks based on the comparison of their price to either the prevailing bid-price or the ask-price at the time.

Python class name: TrdVsQuote

**Input:** A time series of ticks containing a field **PRICE;** a time series of ticks containing fields named **ASK_PRICE** and **BID_PRICE**. Both input EPs that connect to TRD_VS_QUOTE EP must have node names, and the input EP for the quote branch must have node name QTE. If only one EP is present at the input of TRD_VS_QUOTE EP, its tick type must be TRD+QTE.

**Output:** A time series of filtered ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **RELATIONSHIP_TO_QUOTE** (LT|LE|EQ|NE|GE|GT)
 Default: GE
- **SIDE** (BID|ASK)

Specifies whether the function is to be applied to buy orders (**BID**) or sell orders (**ASK**).
 Default: ASK

**Examples:** Only keep trade ticks that were done at the prevailing ask price:

TRD_VS_QUOTE (false, EQ, ASK)

See the TRD_VS_QUOTE example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, price, bid-ask, bid-price, ask-price, compare
