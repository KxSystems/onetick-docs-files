---
name: OBAggregationParams
kind: reference
category: Guide
source: ep_guide/EP/OBAggregationParams.htm
---

# OBAggregationParams

- **BOOK_UNCROSS_METHOD** (enumerated)

When set to "REMOVE_OLDER_CROSSED_LEVELS", all ask levels that have price lower or equal to the price of a new bid tick get removed from the book, and all bid levels that have price higher or equal to the price of a new ask tick get removed from the book.
 Default: None

- **DQ_EVENTS_THAT_CLEAR_BOOK** (string)

A comma-separated list of names of data quality events arrival of which should clear the order book.
 Default: None

- **INCLUDE_MARKET_ORDER_TICKS** (Boolean)

If set, market order ticks (they have price NaN) are included into the order book, and are at the order book's top level.
 Default: false

- **MAX_DEPTH_FOR_PRICE** (double)

The multiplier, product of which with the price at the top level of the book determines maximum price distance from the top of the book for the levels that are to be included into the book. In other words, only bids at <top_price>*(1-MAX_DEPTH_FOR_PRICE) and above and only asks of <top_price>*(1+MAX_DEPTH_FOR_PRICE) and less will be returned. If the number of the levels that are to be included into the book, according to this criteria , exceeds MAX_LEVELS, only MAX_LEVELS levels of the book will be returned.
 Default: empty

- **MAX_DEPTH_SHARES** (integer)

The total number of shares (i.e., the combined SIZE across top several levels of the book) that determines the number of order book levels that need to be part of the order book computation. If that number of levels exceeds MAX_LEVELS, only MAX_LEVELS levels of the book will be computed. The shares in excess of MAX_DEPTH_SHARES, from the last included level, are not taken into account.
 Default: empty

- **MAX_NOTIONAL_VALUE** (double)

The maximum total notional value (i.e., the combined PRICE × SIZE across top several levels of the book) that determines the number of order book levels that need to be part of the order book computation. If that number of levels exceeds MAX_LEVELS, only MAX_LEVELS levels of the book will be computed. The notional in excess of MAX_NOTIONAL_VALUE, from the last included level, is not taken into account.
 Default: empty

- **MAX_INITIALIZATION_DAYS** (integer)

This parameter specifies how many days back book event processors should go in order to find the latest full state of the book. When book event processors are used after VIRTUAL_OB EP, this parameter should be set to 0.

When set, this parameter takes precedence over the configuration parameter BOOKS.MAX_INITIALIZATION_DAYS.
 Default: 1

- **MAX_LEVELS** (integer)

Number of order book levels that need to be computed. If empty, all levels will be computed.
 Default: empty

- **MAX_SPREAD** (double)

An absolute value, price levels with price that satisfies abs(<MID price> - <order price>) <= MAX_SPREAD/2 contribute to computed book. If MAX_SPREAD is specified, SIDE should not be specified. Empty book is returned when one side is empty.
 Default: empty

- **MIN_LEVELS** (integer)

Minimum number of order book levels, if so many levels are available in the book, that need to be included into the computation when either MAX_DEPTH_SHARES, MAX_NOTIONAL_VALUE, or/and MAX_DEPTH_FOR_PRICE are specified
 Default: empty

- **SIDE** (ASK|BID)

Specifies whether the function is to be applied to sell orders (ASK), buy orders (BID), or both (empty).
 Default: empty

- **SIZE_MAX_FRACTIONAL_DIGITS** (integer)

Specifies maximum number of digits after dot in SIZE, if SIZE can be fractional, Must not be greater than 16. When the value of this parameter is 9 or higher, DECIMAL type is used to represent the size values. Otherwise,  LONG type is used to represent the size values.
 Default: 0

- **STATE_KEY_MAX_INACTIVITY_SEC** (integer)

If set, specifies in how many seconds after it was added a given state key should be automatically removed from the book
 Default: None

[Aggregations specific to Order Books](OBAggregations.md)

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)
