---
name: TRD_QUOTE_JOIN
kind: event_processor
category: Join
source: ep_guide/EP/TRD_QUOTE_JOIN.htm
---

# TRD_QUOTE_JOIN

**Type:** Join

**Description:** Joins trades with prevailing quotes. Appends the trade tick with all fields for the prevailing quote tick and sends the extended trade tick to the output stream.

Python class name: TrdQuoteJoin

**Input:** A time series of trade ticks, and a time series of quote ticks. Both input EPs that connect to TRD_QUOTE_JOIN EP must have node names, and the input EP for the quote branch must have node name QTE. If only one EP is present at the input of TRD_QUOTE_JOIN EP, its tick type must be TRD+QTE.

**Output:** A time series of ticks.

**Parameters:**

- **QUOTE_DELAY** (seconds)

The minimum number of seconds that needs to elapse between the trade and the quote before the quote can be considered for a join with the trade.

- **GO_BACK_TO_FIRST_QUOTE** (seconds)

Specifies how far back to look for an existing quote when the first trade precedes the first quote.

**Examples:** Extend trades with information from the most recent quote at least 5 seconds old and look back up to 300 seconds for the quote preceding the first trade:

TRD_QUOTE_JOIN (5, 300)

See the TRD_QUOTE_JOIN example in JOIN_TICK_TYPES.otq.

[Joins](_reference/Joins.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Data.Edit, merge, combine, join, trades, quotes, look back, link
