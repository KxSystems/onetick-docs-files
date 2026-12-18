---
name: MATCHING_ENGINE_SIMPLE
kind: event_processor
category: Other
source: ep_guide/EP/OM/MATCHING_ENGINE_SIMPLE.htm
---

# MATCHING_ENGINE_SIMPLE

**Type:** Other

**Description:** Implements order matching logic for market, limit, and cancel orders as well as maintains state and performs recovery after a failure. An input tick is interpreted as an order based on the values of some fields. Values of ORDER_TYPE and BUY_SELL_FLAG specify rules for order processing, some orders can be processed only instantly, others can rest in the book until some condition is met. For those resting in the book, cancel orders can be submitted.

The currently supported order types and their behavior in normal processing mode follow:

- **Limit orders**

Limit order is an order to buy BUY_SELL_FLAG=0 or sell BUY_SELL_FLAG=1 the amount ORIG_SIZE at ORIG_PRICE price or better.
 If ORDER_TYPE=L, the part of the order that can be matched immediately is matched and the remainder rests in the book until a suiting order from other side arrives.
 If ORDER_TYPE=LM, order type for market makers, no part of the order can be matched immediately or else it is rejected fully.
 If ORDER_TYPE=LIOC, the part of the order that can be matched immediately is matched and the remainder is canceled.
 If ORDER_TYPE=LFOK, the order is matched only if it can be matched fully and immediately, otherwise it is rejected.

- **Market orders**

Market orders should have ORDER_TYPE = M
 A market buy order is an order to buy some amount by spending ORIG_SIZE amount of money at ORIG_PRICE price or better.
 A market sell order is an order to sell ORIG_SIZE amount at ORIG_PRICE price or better.
 ORIG_PRICE is optional in both cases and if it is not specified any price will qualify. A market order can be matched partially and the rest of the order will be canceled. An order is rejected if it cannot be matched even partially.

- **Stop orders**

Stop orders rest in the "hidden book", until a trade happens with a price which crosses a threshold specified via STOP_PRICE field. A stop order with STOP_PRICE=PRICE1 will rest until a trade happens, which has a price not less than PRICE1 if the stop order was *buy*, and not greater than PRICE1, otherwise.
 Value ORDER_TYPE = LS corresponds to stop limit orders and ORDER_TYPE = MS to stop market orders.
 When the condition is met, the order is turned into a common limit or market order with all fields unchanged except ORDER_TYPE, that is, with ORDER_TYPE = L or ORDER_TYPE = M.

- **Trailing stop orders**

Trailing stop orders rest in the "trailing hidden book" and behave as if they are common stop orders with stop price recalculated on every trade. For example, if the order is buy trailing stop order and trade price is PRICE1, stop price is calculated as PRICE1 + STOP_PRICE, then if trade price goes down to PRICE2, stop price is recalculated for PRICE2 and if trade price reaches stop price without going below price used for stop price calculation, the trailing stop order turns into a common one. Everything is symmetrical in case of a *sell* order.
 Value ORDER_TYPE = LST corresponds to trailing stop limit orders and ORDER_TYPE = MST to trailing stop market orders.

- **Take profit orders**

Take profit orders rest in the "hidden book", until a trade happens with a price that crosses the threshold specified via the STOP_PRICE field. A take profit order with STOP_PRICE=PRICE1 will rest until a trade happens, which has a price not greater than PRICE1 if the take profit order was buy, and not less than PRICE1, otherwise.
 The ORDER_TYPE = LP value corresponds to take profit limit orders and ORDER_TYPE = MP to take profit market orders.
 When the condition is met, the order is turned into a regular limit or market order without changing its fields except for ORDER_TYPE; that is, with ORDER_TYPE = L or ORDER_TYPE = M.

- **One cancels the other**

An order with ORDER_TYPE=OCO order combines a limit order with a stop market order. When either the stop or limit price is reached and the order executed, the other order automatically gets canceled. BUY_SELL_FLAG in such orders refers to limit order and stop market order is considered to be on opposite side. In case of sell limit order, the ORIG_SIZE for associated stop market order is calculated as ORIG_SIZE*ORIG_PRICE. In case of buy limit order ORIG_SIZE is unchanged. If one of orders gets activated, all output ticks should match the case when this order arrived as a separate order plus a message for associated order cancellation.

- **Replace orders**

Replace orders ORDER_TYPE = R are used to replace price and size of a limit order which is currently in the book. They should carry the same ORDER_ID and BUY_SELL_FLAG as the original order which they intend to replace. Replace order implies changing the original size not live size, so if executed part of order is greater or equal than new value of ORIG_SIZE, the replace is rejected.

- **Cancel orders**

Cancel orders are used to cancel an order which is currently in the book and should carry ORDER_TYPE = C. They should carry the same ORDER_ID and BUY_SELL_FLAG as the original order which they intend to cancel.

Besides the normal processing mode, the EP has a frozen processing mode, which is turned on if a tick arrives with ORDER_TYPE=F. In this mode, we accept common limit orders and add them to the book without making an attempt to match them. Cancels are handled as usual. When we return to normal processing mode after receiving ORDER_TYPE=U, all orders added to the book in frozen processing mode are matched respectively to the order they arrived.

Python class name: Om_matchingEngineSimple

**Input:**

Some input fields control EP logic, some are empty on input and set on output and some are ignored and propagated unchanged for corresponding output messages (a single input order can have numerous associated output ticks).

**Input tick samples:**

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 1500 | Propagated unchanged |
| Int32 | ACCOUNT_ID | 4 | Propagated unchanged |
| Int32 | ACCOUNT_GROUP_ID | 4 | Propagated unchanged |
| Int32 | USER_ID | 145 | Propagated unchanged |
| uInt64 | ORDER_ID | 14522 | Propagated unchanged |
| String | ORDER_TYPE | "M" | Order type (L, LM, LIOC, LFOK, M, LS, MS, LP, MP, LST, MST, OCO, R, C) |
| Int32 | TRD_PAIR_ID | 4 | Propagated unchanged |
| uInt64 | FROM_WALLET_ID | 1300 | Propagated unchanged |
| uInt64 | TO_WALLET_ID | 1302 | Propagated unchanged |
| uInt64 | FEE_WALLET_ID | 1301 | Propagated unchanged |
| Double | SIZE | 0.0 | Set on output. |
| Double | PRICE | 0.0 | Set on output. |
| Double | STOP_VAL | NaN | NaN for Market and Limit orders. Represents an absolute or relative stop price. |
| Byte | BUY_SELL_FLAG | 0 | Should be provided for cancellations too. 0 for BID/Buy, 1 for ASK/Sell |
| Double | ORIG_PRICE | 5000.123698 | Order price |
| Double | REMAINING_SIZE | 0.0 | Set on output |
| Double | ORIG_SIZE | 0.10021 | Size of order, interpreted depending on ORDER_TYPE |
| nsec64 | UPDATE_TIME | 0 | Set on output |
| Int32 | TICK_STATUS | 0 | Set on output |
| String | RECORD_TYPE | | Set on output |
| String | TICK_TYPE | | Set on output |
| uInt64 | COUNTER_PARTY_ORDER_ID | 0 | Set on output |
| Byte | MARKET_TAKER_FLAG | 0 | Set on output |
| msec64 | ORIG_TIME | 1540491900000 | Original order's timestamp |
| Int32 | MESEQ | 0 | Set on output |
| Double | VWAP | NaN | Set on output |
| Byte | REASON | 0 | Set on output |

**Output:**

For BOOK,TBOOK,FEEDBACK outputs all fields not mentioned below inherit their value from input order tick associated with them.

BOOK output has the same fields as the input tick, except that the REMAINING_SIZE field is replaced by the EXECUTED_SIZE field and the ORDER_ID field is added as a state key. This output has ticks maintaining the state of the EP book, like PRL, HPRL. The MATCHING_ENGINE_SIMPLE EP uses them to recover its state in case of failure and those ticks can be queried by the user directly or via special book-processing EPs. The output depends on ORDER_TYPE and BUY_SELL_FLAG:

- ORDER_TYPE=L

 1. If an order enters the PRL book without being matched, it has the following values of size fields:
 SIZE=ORIG_SIZE,PRICE=ORIG_PRICE,EXECUTED_SIZE=0.0,RECORD_TYPE=N
 2. If an order rests in the book and is matched by another newly arrived order, a PRL tick is generated with the following values of size fields:
 SIZE=<remaining size of the order after this match>,EXECUTED_SIZE=<size of the current match>,RECORD_TYPE=U.
 3. If the order rests in the book and is canceled a PRL tick is generated with the following values of size fields: SIZE=0.0,EXECUTED_SIZE=<canceled size>,VWAP=<vwap price>,RECORD_TYPE=C.
 4. If a part of an order is matched a group of PRL ticks is recorded starting with B tick and containing an update for each matched level (as described in 2) ). If after match the order has a remaining part, a PRL tick is generated with the following values of size fields: SIZE=<remaining size of the order>, PRICE=ORIG_PRICE, EXECUTED_SIZE=<total executed size>,RECORD_TYPE=N , and the group is ending with the following PRL tick: SIZE=<remaining size of the newly arrived order>,EXECUTED_SIZE=<total executed size for the newly arrived order>,RECORD_TYPE=E.

- ORDER_TYPE=LM

 1. If the order can be matched even partially 2 PRL ticks are generated, first with RECORD_TYPE=B, second with the following fields: SIZE=ORIG_SIZE,PRICE=ORIG_PRICE,EXECUTED_SIZE=0.0,RECORD_TYPE=E.
 2. If the order is not matched and rests in the book point 2) under ORDER_TYPE=L applies.

- ORDER_TYPE=LFOK

 1. If the order cannot be matched fully 2 PRL ticks are generated, first with RECORD_TYPE=B, second with the following fields: SIZE=ORIG_SIZE,EXECUTED_SIZE=0.0,RECORD_TYPE=E.
 2. If the order is matched point 4) under ORDER_TYPE=L applies (as the order is matched only fully no tick with RECORD_TYPE=N will be generated).

- ORDER_TYPE=LIOC or ORDER_TYPE=M,BUY_SELL_FLAG=1

 1. If the order cannot be matched even partially 2 PRL ticks are generated, first with RECORD_TYPE=B, second with the following fields: SIZE=ORIG_SIZE,EXECUTED_SIZE=0.0,RECORD_TYPE=E.
 2. If the order is matched (even partially) point 4) under ORDER_TYPE=L applies except no tick with RECORD_TYPE=N is generated.

- ORDER_TYPE=M,BUY_SELL_FLAG=0(the case of market buy)

 1. Converted size is calculated and we try to fill only that size, here are rules for calculation:

 1. Sum of PRICE*SIZE of PRL orders starting from top of the opposite side of the book is calculated until it exceeds value of ORIG_SIZE of market buy order or until opposite side of the book fades.
 2. Simultaneously sum of SIZE values is calculated for these levels.
 3. Converted size is <sum calculated at b.> - (<sum calculated at a.> - ORIG_SIZE) / (<last level price> in case if ORIG_SIZE is exceeded and just <sum calculated at b.> otherwise.
 4. Converted size value is possibly modified to pass granularity rules specified by MATCHING_ENGINE.SIZE_STEP_PER_TRADING_PAIR_FILE EP parameter.

 2. If available size is zero 2 PRL ticks are generated, first with RECORD_TYPE=B, second with the following fields: SIZE=ORIG_SIZE,EXECUTED_SIZE=0.0,RECORD_TYPE=E.
 3. If the order is matched point 4) under ORDER_TYPE=L applies except remaining size is calculated based on converted size rather than ORIG_SIZE (no tick with RECORD_TYPE=N will be generated).

- ORDER_TYPE=LS/MS/LP/MP

 1. If the order does not pass order validation rules (limit price is expected to be either bigger or smaller than last trade price depending on order type, ORDER_ID value should be unique), 2 PRL ticks are generated, first with RECORD_TYPE=B, second with the following fields: SIZE=ORIG_SIZE,EXECUTED_SIZE=0.0,RECORD_TYPE=E.
 2. If the order is canceled while in the HPRL book, an HPRL tick is generated with the following values of size fields: SIZE=0.0,EXECUTED_SIZE=<canceled size>,RECORD_TYPE=C.
 3. If the order is activated and it exits in the HPRL book, the following HPRL tick is generated: SIZE=0.0,EXECUTED_SIZE=0.0 and RECORD_TYPE = U. Later, the stop/profit order is handled as a common limit or market order.

A pair of hidden ticks with RECORD_TYPE=B and SIZE=ORIG_SIZE,EXECUTED_SIZE=0.0,RECORD_TYPE=E is also produced when:

1. Input tick has RECORD_TYPE=r.
2. Matching is frozen and order isn't a common limit order (has ORDER_TYPE different from L).
3. Order limit price violates the distance specified in file referenced by MATCHING_ENGINE.CONFIGURATION_FILE via MAX_PRICE_DISTANCE parameter.

Above mentioned logic checks for duplicate ORDER_ID value only when adding order to book. Thus, if an order with duplicate ORDER_ID arrives, part of it which can be matched immediately (for appropriate ORDER_TYPE values) is filled and the rest is ignored with an appropriate warning logged.

After matching is unfrozen, for every limit order which entered the book after freeze event an attempt of matching against the previous book state is performed. Rules for handling ORDER_TYPE=L apply except a tick which had RECORD_TYPE=N now has RECORD_TYPE=U and it is generated even if the order is fully matched (in that case E tick has NaN values for size fields and zero value for order id).

ORIG_TIME field for PRL tick type is set to timestamp when the associated order entered the book. UPDATE_TIME field for PRL tick type is set to associated order modification timestamp.

MP,DMP tick types are used for recovery reasons.

TBOOK output has the same schema as input tick except REMAINING_SIZE is replaced by EXECUTED_SIZE, BUY_SELL_FLAG is replaced by SELL_FLAG and ORDER_ID field added as state key.

1. If an input order has ORDER_TYPE=LST/MST a TPRL tick with following fields is generated: SIZE=ORIG_SIZE,EXECUTED_SIZE=0.0,RECORD_TYPE=N.

2. If the order rests in the book and is canceled a TPRL tick is generated with the following values of size fields: SIZE=0.0,EXECUTED_SIZE=<canceled size>,RECORD_TYPE=C.

3. If the order is activated and exits TPRL book the following TPRL tick is generated: SIZE=0.0,EXECUTED_SIZE=0.0 and RECORD_TYPE = U. Later the trailing order is handled as common limit or market order.

FEEDBACK output has several types of ticks.
 Ticks with TICK_TYPE=FILL are generated when a match occurs, a single tick for each of 2 sides having SIZE set to the matched size, PRICE set to the matched price as well as REMAINING_SIZE, MARKET_TAKER_FLAG and COUNTER_PARTY_ORDER_ID set to appropriate values.
 A tick with TICK_TYPE=CNC is generated when a successful cancel occurs with SIZE set to canceled size.
 A tick with TICK_TYPE=RJC is generated when an order is rejected by matching engine with SIZE=ORIG_SIZE.
 A tick with TICK_TYPE=RPL is generated when a successful replace happens with ORIG_SIZE and ORIG_PRICE set to corresponding values from original order and SIZE=<ORIG_SIZE of replacing order> and PRICE=<ORIG_PRICE of replacing order>.

FEEDBACK output schema is the same as input tick:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 1500 | Same as in associated order. |
| Int32 | ACCOUNT_ID | 4 | Same as in associated order. |
| Int32 | ACCOUNT_GROUP_ID | 4 | Same as in associated order. |
| Int32 | USER_ID | 145 | Same as in associated order. |
| uInt64 | ORDER_ID | 14522 | Same as in associated order. |
| String | ORDER_TYPE | "M" | Set to order type associated order had when filled/canceled/rejected. Might be different from original value in associated input order (for example, LS is converted to L when stop order is turned to common limit order). |
| Int32 | TRD_PAIR_ID | 4 | Same as in associated order. |
| uInt64 | FROM_WALLET_ID | 1300 | Same as in associated order. |
| uInt64 | TO_WALLET_ID | 1302 | Same as in associated order. |
| uInt64 | FEE_WALLET_ID | 1301 | Same as in associated order. |
| Double | SIZE | 0.0 | For FILLs set to size of current fill. For CNCs set to live size prior cancel. For RJCs has same value as ORIG_SIZE. |
| Double | PRICE | 0.0 | For FILLs set to fill price. |
| Double | STOP_VAL | NaN | Same as in associated order. |
| Byte | BUY_SELL_FLAG | 0 | Same as in associated order. |
| Double | ORIG_PRICE | 5000.123698 | Same as in associated order. |
| Double | REMAINING_SIZE | 0.0 | For FILLs set to size remaining after this fill. For market buys size remaining after this fill is calculated based on converted size (see section for converted size calculation under ORDER_TYPE=M,BUY_SELL_FLAG=0) |
| Double | ORIG_SIZE | 0.10021 | Same as in associated order. |
| nsec64 | UPDATE_TIME | 0 | Last modification time of the order, for FILLs set to triggering order timestamp. |
| Int32 | TICK_STATUS | 0 | |
| String | RECORD_TYPE | | For RJCs set to R. |
| String | TICK_TYPE | | "FILL","RJC" or "CNC" |
| uInt64 | COUNTER_PARTY_ORDER_ID | 0 | For FILLs set to ORDER_ID of the order on opposite side of the book which matched associated order |
| Byte | MARKET_TAKER_FLAG | 0 | 1 if associated order is more recent than the order it matched, 0 otherwise |
| msec64 | ORIG_TIME | 1540491900000 | Timestamp of associated order entering the book. |
| Int32 | MESEQ | 0 | Used for internal ordering |
| Double | VWAP | NaN | For FILLs set to volume weighted average price of the particular fill. |
| Byte | REASON | 0 | Is set to following rejection reasons:
- 102 - price too distance from last traded price
- 103 - order type is not supported during trading pair freeze
- 104 - an attempt to add an order with duplicate ORDER_ID value
- 105 - price violates rules for order type
- 106 - opposite side size matching specified price is not sufficient
- 107 - market maker order rejected because price allows immediate execution
- 108 - opposite side size matching specified price is zero
- 109 - an attempt to replace missing order
- 110 - replace came for unsupported order type or for order with insufficient size And following cancellation reasons:
- 150 - canceled size which cannot be matched immediately
- 151 - canceled to prevent self trade
- 152 - canceled as part of OCO order |

TRD output is for TRD ticks having SIZE,PRICE,TAKER_SELL_FLAG fields. TAKER_SELL_FLAG field has the value of 1 if a sell order has triggered the trade; and 0, otherwise.

**Parameters:**

- **MAX_EXPECTED_BOOK_ENTRIES_PER_SIDE** (integer)

Maximum expected number of active orders (not canceled or filled) at each side of the book. Needed to optimize the EP order processing time.
 Default value: 30000

- **TRAILING_BOOK_DUMP_INTERVAL** (integer)

The amount of ticks written on trailing book stop price recalculation might be huge and for that reason, the EP does not output ticks for those changes. Instead, it outputs internal data needed to restore that trailing book state. To minimize the time period this "restoring" needs to consider, the state is dumped with some period in seconds specified via this parameter.
 Default value: 3600

- **MAX_INITIALIZATION_DAYS** (integer)

The number of days to go back in search of the full state of a time series, which could be an empty state.
 Default value: 2

- **REQUIRE_INTEGER_SYMBOLS** (boolean)

If set to true, symbol names should be numeric (representing trading pair id). If this EP is used with OM::WALLET_MANAGER EP, this option should be set to true.
 Default value: false

- **STATE_INITIALIZATION_OTQ** (string path)

Path of the query used to retrieve the state of the engine. The query is expected to have MAX_INITIALIZATION_DAYS and TICK_TYPES otq parameters which are set automatically before its invocation. If the query is not specified the default behavior is to retrieve state ticks ordered by ORIG_TIME and MESEQ field values.
 Default value:

- **STATE_INITIALIZATION_OTQ_PARAMS** (string)

Comma-separated list of <name>=<value> pairs representing otq parameters for state initialization query.
 Default value:

**Configuration parameters:**

- **MATCHING_ENGINE.CONFIGURATION_FILE** (string path)

Path of the file specifying configuration parameters: size granularity, max quote distances from the last trading price, flag for self trade prevention. File contents is expected to be in a format where each line consists of the following: <PARAMETER_NAME>,<YYYYmmddhhmmss>,<trd pair id>,<PARAMETER_VALUE>.
 <YYYYmmddhhmmss> should stand for time when a new value comes to effect. Multiple entries for same trading pair id can be specified.

 - For size step PARAMETER_NAME=SIZE_STEP,PARAMETER_VALUE=<size step>, default value for size step is 1e-008.
 - For max quote distance PARAMETER_NAME=MAX_PRICE_DISTANCE,PARAMETER_VALUE="<ask distance>,<bid distance>", default value for distance is NaN(any).
 - For self trade prevention flag PARAMETER_NAME=SELF_TRADE_PREVENTION,PARAMETER_VALUE=<boolean>, default value for flag is true.

 Default value: empty
- **MATCHING_ENGINE.REPORT_MESSAGE_RATE** (boolean)

If set, it turns on logging of book sizes.
 Default value: true

- **MATCHING_ENGINE.NUM_TICKS_BETWEEN_REPORTS** (integer)

Used in combination with the previous parameter. Interval in ticks after in which logging is done.
 Default value: 500000

- **MATCHING_ENGINE.ALLOCATOR_BLOCK_SIZE** (integer)

Block size for the underlying allocator object. Used for performance optimizations.
 Default value: 1024

- **FX_EXCHANGE.FEE_CURRENCY_RATE_REFRESH_INTERVAL_SEC** (integer)

This EP maintains a conversion rate map between currencies refreshed after first tick arrival in the interval specified via this parameter.
 Default value: 900
