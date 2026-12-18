---
name: VIRTUAL_OB
kind: event_processor
category: Transformer
source: ep_guide/EP/VIRTUAL_OB.htm
---

# VIRTUAL_OB

**Type:** Transformer

**Description:** Creates a series of fake orders from a time series of best bids and asks. The algorithm used is as follows: For a tick with the best bid or ask, create an order tick adding the new best bid or ask and an order withdrawing the old one. Virtual order books can be created for multiple subgroups at once by using the **QUOTE_SOURCE** parameter to specify a list of string fields to be used for grouping. A separate book will be created for each combination.

Typically this would be followed by an order book processor such as [OB_SNAPSHOT](OB_SNAPSHOT.md).

Python class name: VirtualOb

**Input:** A time series of ticks with fields **BID_PRICE, BID_SIZE, ASK_PRICE,** and **ASK_SIZE**.

**Output:** A time series of ticks.

**Parameters:**

- **QUOTE_SOURCE_FIELDS** (string [, string]|)

Specifies a list of string fields for grouping quotes. The virtual order book is then constructed for each subgroup separately and the **SOURCE** field is constructed to contain the description of the group.
 Default: empty

- **QUOTE_TIMEOUT** (seconds)

Specifies the maximum age of a quote that is not stale. A quote that is not replaced after more than QUOTE_TIMEOUT seconds is considered stale, and delete orders will be generated for it.

A value of QUOTE_TIMEOUT can be fractional (for example, 3.51)
 Default: empty (a quote is never considered stale)

- **SHOW_FULL_DETAIL** (Boolean)

If set to TRUE, VIRTUAL_OB will attempt to include all fields in the input tick when forming the output tick.
 **ASK_X**/**BID_X** fields will combine under paired field **X**
 **ASK_X** and **BID_X** must have the same type.
 If only **ASK_X** or **BID_X** exist, output will have **X** and the missing field will be assumed to have its default value

Paired and non-paired fields must not interfere with each other and the fields originally added by this EP

 Default: false
- **OUTPUT_BOOK_FORMAT** (string)

Supported values are PRL and OB. When set to PRL, field SIZE of output ticks represents current size for the tick's source, price, and side, and the EP propagates PRICE and SOURCE as the state keys of its output time series. When set to OB, field SIZE of output ticks represents the delta of size for the tick's source, price, and side, and the state key of the output ticks is empty. 

 Default: OB

**Examples:** Creates an imaginary stream of orders, which would have resulted, into the current stream of best bids and asks for each exchange.

VIRTUAL_OB (EXCHANGE)

See the VIRTUAL_OB_EXAMPLE example in TRANSFORMER_EXAMPLES.otq?VIRTUAL_OB_EXAMPLE.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
