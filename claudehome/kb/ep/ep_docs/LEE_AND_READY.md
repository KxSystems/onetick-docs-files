---
name: LEE_AND_READY
kind: event_processor
category: Transformer
source: ep_guide/EP/LEE_AND_READY.htm
---

# LEE_AND_READY

**Type:** Transformer

**Description:** Adds a numeric attribute to each tick in the stream of trade ticks, the value of which classifies the trade as a buy, a sell, or undefined.

This is an implementation of the Lee and Ready algorithm: Match up a trade with the most recent good quote that is at least X seconds older than the trade — if the trade's price is closer to the ask price, label trade a buy (1); else, if it is closer to the bid price, label it a sell (-1); else, if trade's price is at the mid-quote, then if it is higher than the last trade's price, classify it as a buy (1); else, if it is less, classify it as a sell (-1); else, if it is the same, classify it the same way as the previous trade was classified. If all of these fail, classify the trade as unknown (0).

Python class name: LeeAndReady

**Input:** LEE_AND_READY expects two sources with names "TRD" and "QTE". While ticks propagated by "TRD" source should have the PRICE,SIZE fields, ticks propagated by QTE source should have the ASK_PRICE,ASK_SIZE,BID_PRICE,BID_SIZE fields.
 Tick type TRD+QTE can be used if sources are streams of trades and quotes.

**Output:** A time series of TRD ticks, with the Lee and Ready indicator (BuySellFlag) added.

**Parameters:**

- **QUOTE_DELAY** (seconds, represented as double)

The minimum number of seconds that needs to elapse between the trade and the quote before the quote can be considered for a join with the trade. The value is a double number. Only the first three digits of the fraction are currently used, thus the highest supported granularity of quote delay is milliseconds. Sub-millisecond parts of the trade's and the quote's timestamps are ignored when computing delay between them.

- **SHOW_QUOTE_FIELDS** (Boolean)

If set to true, the quote fields that classified trade will also be shown for each trade. Note that if there were no quotes before trade, then quote fields will be set to 0.
 Default: false

**Examples:** Outputs a stream with an added buy/sell indicator field computed by using the Lee_and_Ready algorithm with a 5-second delay:

LEE_AND_READY (5)

See the LEE_AND_READY example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
