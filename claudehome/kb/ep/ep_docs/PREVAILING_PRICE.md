---
name: PREVAILING_PRICE
kind: event_processor
category: Aggregation
source: ep_guide/EP/PREVAILING_PRICE.htm
---

# PREVAILING_PRICE

**Type:** Aggregation

**Description:** Computes prevailing security price using closing price from the prior business day, if provided, as well as current trade and quote prices.

Closing price is expected to come from a symbol parameter CLOSING_PRICE. Note that in order to be valid, this price must be adjusted for corporate actions that happened between corresponding close and start time of the query.

If the previous day's closing price is set, it is considered to be the prevailing price at the start time of the query.

This EP allows one or two time series as its input. If two time series are at its input, one of them must be of tick type QTE and must contain fields ASK_PRICE and BID_PRICE. The other (or the only) time series must contain field PRICE and is considered to be a trade time series.

If a time series of trades is the only input to **PREVAILING_PRICE**, then the latest trade price is considered to be the prevailing price.

If a time series of quotes is the input to the event processor, then the latest mid-quote price is considered to be the prevailing price.

If both trade and quote time series are the inputs of the event processor, then the latest mid-quote price is considered the prevailing price until the first trade tick arrives. After the trade tick arrives, the price of the latest trade tick is considered the prevailing price.

Python class name: PrevailingPrice

**Input:** Time series of trade ticks and/or time series of quote ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds/ticks)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**INPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- **BACKFILL_FLAG** (Boolean)

If set to true, the prevailing price at the query start time is assumed to be the price of the very first tick in this input time series. For example, if the first tick for a given security arrived at 9:45:00 am, and the query is done between 9:30:00 am and 4:00:00 pm, the price of the security between 9:30:00 am and 9:45:00 am is assumed to be equal to the price of the tick that arrived at 9:45 am.
 Default: false

**Examples:** Compute the portfolio price with 1 minute buckets for the portfolio files specified as input symbols and symbol date for all the symbols in the portfolio files set to 20050103. Use **PREVAILING_PRICE** to supply the value of price before the arrival of the first tick for each input time series.

```
CSV_FILE_LISTING()QUERY_SYMBOLS (20050103)PREVAILING_PRICE(0, SECONDS, , true, AS_SEPARATE_BUCKET, VALUE, , true)PORTFOLIO_PRICE(60,false,AS_SEPARATE_BUCKET,BOTH
```

See also [CSV_FILE_LISTING](CSV_FILE_LISTING.md) and [QUERY_SYMBOLS](QUERY_SYMBOLS.md).

See the PREVAILING_PRICE example in AGGREGATION_COMPUTE_EXAMPLES.otq.

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: price, latest trade price, mid-quote, latest trade tick, latest trade, current, prevailing
