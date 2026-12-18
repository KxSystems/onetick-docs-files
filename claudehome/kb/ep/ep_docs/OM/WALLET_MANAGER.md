---
name: WALLET_MANAGER
kind: event_processor
category: Other
source: ep_guide/EP/OM/WALLET_MANAGER.htm
---

# WALLET_MANAGER

**Type:** Other

**Description:** Implements wallet management logic for various types of orders, including limit and market orders, and for cancellations. Every order is to trade specified amount of currency, in exchange for money in another currency. Thus, every order involves two currencies. These pairs of currencies are referred below as trading pairs.

LOAD_OM config parameter should be set in order to be able to use this EP.

#### Reservation process

Every trading pair consists of a market currency (there may be more than one market currencies), and non-market currency. FROM_WALLET_ID always represents market currency, and TO_WALLET_ID represents non-market currency.

This is how PRICE and SIZE are interpreted for limit and market orders submitted into this EP:

limit sell - sell SIZE of non-market currency coins at PRICE
 limit buy - buy SIZE of non-market currency coins at PRICE
 market sell - sell SIZE of non-market currency coins
 market buy - buy non-market currency coins for total amount of SIZE market coins

For limit sell and market sell orders, this EP reserves SIZE currency from TO_WALLET_ID, and adds SIZE * PRICE (of the fill) to FROM_WALLET_ID when gets fills from matching engine. For limit buy orders, this EP reserves SIZE * PRICE from FROM_WALLET_ID, and adds SIZE currency to TO_WALLET_ID when gets fills from matching engine. For market buy orders, this EP reserves SIZE from FROM_WALLET_ID, and adds the value of SIZE of the fill, which represents amount of bought non-market currency coins), multiplied by PRICE (of the fill) to TO_WALLET_ID when it gets fills. Orders may execute partially, in partially executed fill SIZE fields is the executed size, and REMAINING_SIZE field is the remaining size.

In the above mentioned reservation process EP doesn't check PRICE and SIZE fields for NaN.

#### Rejections

EP will reject the order in the following cases. A RJC tick will be generated for each case.

- When source wallet doesn't exist
- When trading is frozen for the trading pair
- When source wallet exists and trading is frozen for it
- When source wallet exists and withdrawals from it are frozen
- When destination wallet exists and trading is frozen for it
- When trading pair for that order isn't found in TRD_PAIR_FEE_MAP_OTQ query (all trading pairs should be listed in that mapping)
- When for a limit buy order reservation size is smaller than 10e-8
- When source wallet doesn't have enough balance

EP will reject the cancellation in the following cases. No RJC tick will be generated.

- When source wallet doesn't exist (such scenario can happen if at the moment EP processes the cancellation the order was already fully executed, wallet became empty and got removed)
- When trading is frozen for the trading pair
- When source wallet exists and trading is frozen for it
- When destination wallet exists and trading is frozen for it

#### Applying fees

For each user, this EP should get a fee message, which specifies what percentage (floating point value in the range of 0 to 100) of filled order should be charged as a fee for taker and maker orders. This message is not mandatory. No exception will be thrown if it was not provided for a given user. The fee will be assumed to be 0 if fee message was not submitted for the user.

An additional wallet can be supplied via FEE_WALLET_ID field. For maker orders EP doesn't check PAY_FROM_FEE_WALLET flag, it always tries to take fee from fee wallet. If there isn't enough balance, the remaining fee will be taken from the destination wallet. For taker orders, if PAY_FROM_FEE_WALLET=1, fee will be taken from fee wallet. If balance isn't sufficient, the remaining fee will be taken from destination wallet. If PAY_FROM_FEE_WALLET=0, fee will be taken from the destination wallet. Fees can also be negative, which means that EP will add money to the fee or destination wallet. If fee wallet is missing, and EP is going to add money to it, it'll implicitly create the wallet. Fee wallets for all users should have the same currency.

For taker orders, when PAY_FROM_FEE_WALLET=1 is set, but fee wallet doesn't have enough balance, fee taken from the destination wallet will be multiplied with DEST_WALLET_FEE_MULTIPLIER value (see it documented here).

When a fee is taken from fee wallet, EP performs currency conversion. If destination wallet is the one with market currency, EP first tries to get the rate between market currency and fee currency from the matching engine. If it's missing there, EP will try to get default rate. Default rates between market currencies and fee currency should be specified via DFLT_FEE_RATE_TRD_PAIR_MAP_OTQ EP parameter. Returned ticks from the query should have TRD_PAIR_ID and DEFAULT_RATE fields. Additionally, it's possible to pass otq parameters to that query via DFLT_FEE_RATE_TRD_PAIR_MAP_OTQ_PARAM EP parameter.

Example output of default fee rate trading pair map query:

```
#TRD_PAIR_ID,DEFAULT_RATE1, 500.12251, 1000.366
```

If rate is missing from both matching engine and from default rates map, EP will throw an exception. If destination wallet is the one with non-market currency, two conversions should be done. The rate between market currency and non-market currency EP gets from the arrived fill. The rate between market currency and fee currency will be calculated as mentioned above. In order to get the rate between currencies from matching engine, EP needs to know the trading pair for them. For that purpose, users are required to set FEE_TRD_PAIR_MAP_OTQ EP parameter, to point to the query which has those mappings. Output ticks of that query should have TRD_PAIR_ID and FEE_TRD_PAIR_ID fields. Additionally, it's possible to pass otq parameters to that query via FEE_TRD_PAIR_MAP_OTQ_PARAMS EP parameter.

Example output of fee trading pair map query:

```
#TRD_PAIR_ID,FEE_TRD_PAIR_ID1, 12, 13, 14, 15, 110, 211, 212, 213, 214, 2
```

#### Configuration file

WALLET_MANAGER.CONFIGURATION_FILE is a mandatory configuration parameter, where all time based parameters should be configured. Currently supported parameters are:

- DEST_WALLET_FEE_MULTIPLIER - the multiplier which should be used for taker orders when PAY_FROM_FEE_WALLET=1 and fee wallet doesn't have enough balance. The format is DEST_WALLET_FEE_MULTIPLIER,<YYYYMMDDhhmmss>,<multiplier>

#### Dummy symbols

CEP adapter starts replaying heartbeats after getting the first tick for the symbol. If after the restart none of the symbols within partition tick, no heartbeat for that partition will be submitted, and the whole system will hang. To avoid this problem, FEE ticks should be submitted for dummy symbols periodically. Any non-numeric symbol is considered as dummy by the EP. EP propagates heartbeats for them, and ignores all the other messages (which means the values of the fields in those FEE ticks don't matter). Dummy symbols should be configured as other symbols, except that they don't need to be configured in the account group thread id map query.

#### Fill processing

In order to ensure both chronological and fully repeatable processing of all input data, EP should take care of random real-time delays with which feedback messages (filled orders, successful cancellations and rejections) arrive at wallet manager. For this reason, value specified for FILL_PROCESSING_DELAY parameter is added to the primary timestamp of all messages that arrive from the feedback connection. If a tick from orders input arrives at EP with timestamp greater than the timestamp of last arrived feedback event (primary timestamp + FILL_PROCESSING_DELAY), EP delays processing of all its input events until it gets feedback event, for which primary timestamp + FILL_PROCESSING_DELAY is higher than received order's timestamp.

**Input:** EP has 5 inputs:

### Orders input

Orders input includes various types of orders, including limit and market orders, and cancellations. In case of cancellations, this EP simply propagates ticks to OM::MATCHING_ENGINE_SIMPLE. Matched orders and successfully applied cancellations reach OM::WALLET_MANAGER EP indirectly, via OM::WALLET_MANAGER_FEEDBACK EP which helps close a feedback loop of the trading application. For the incoming orders, OM::WALLET_MANAGER first checks if wallet has enough currency to process the order. If not, marks order as rejected ( RECORD_TYPE='r') and propagates the order to the matching engine. If the order isn't rejected, EP reserves money from wallet, which will be confirmed after OM::WALLET_MANAGER EP gets a corresponding fill message from the feedback (after order will be executed in OM::MATCHING_ENGINE_SIMPLE).

For performance reasons, it's advisable to have fields in order input ordered by size, and all string fields at the end. That'll eliminate the need of reordering fields during recording the data.

Mandatory fields for this input are the following:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt64 | ORDER_ID | 14522 | Unique identifier of the order |
| uInt64 | FROM_WALLET_ID | 1300 | |
| uInt64 | TO_WALLET_ID | 1302 | |
| uInt64 | FEE_WALLET_ID | 1301 | |
| uInt64 | CORRELATION_ID | 14522 | |
| Double | SIZE | 1.099998 | Cancellations should have SIZE=0 |
| Double | PRICE | 5000.123698 | NaN for Market, Buy-Stop, Sell-Stop, and Trailing Stop orders. Represents a limit price. |
| Double | STOP_VAL | NaN | NaN for Market and Limit orders. Represents a stop price. |
| uInt32 | OMDSEQ | 1500 | |
| Int32 | ACCOUNT_GROUP_ID | 4 | |
| Int32 | ACCOUNT_ID | 145 | |
| Int32 | USER_ID | 145 | |
| Int32 | TRD_PAIR_ID | 4 | |
| Byte | PAY_FROM_FEE_WALLET | 1 | Used only for taker orders, should be either 0 or 1. |
| Byte | BUY_SELL_FLAG | 0 | 0 for BID/Buy, 1 for ASK/Sell |
| Byte | REASON | 215 | Used only for cancellations. Values from 200-255 are reserved for users. |
| String | ORDER_TYPE | "M" | L - common limit order
 LIOC - immediate-or-kill limit order
 LFOK - fill-or-kill limit order
 LS - stop limit order
 LST - limit trailing stop
 LP - take profit limit order
 LM - market maker limit order
 MST - market trailing stop
 M - common market order
 MS - stop market order
 MP - take profit market order
 C - cancel order |

#### Wallet input

From this input EP gets wallet deposit, withdrawal, transfer and freeze messages. EP implicitly creates wallets after getting:

- wallet deposit messages
- wallet transfer messages (for destination wallet only)
- wallet freeze messages
- orders (for destination wallet only)

In other cases EP will complain about using non-existing wallet. EP removes wallets when both available and reserved balances are smaller than 10e-8, and neither of trading_frozen and withdrawal_frozen flags are set.

#### Wallet deposit tick schema

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 2000 | |
| uInt64 | CORRELATION_ID | 14522 | |
| Int32 | ACCOUNT_ID | 200 | |
| String | WALLET_MSG_TYPE | "DPST" | |
| uInt64 | WALLET_ID | 5000 | |
| uInt64 | FROM_WALLET_ID | 0 | Not used, value doesn't matter |
| Double | SIZE | 100000 | |
| Byte | WITHDRAWAL_FROZEN | 0 | Not used, value doesn't matter |
| Byte | TRADING_FROZEN | 0 | Not used, value doesn't matter |

#### Wallet withdrawals tick schema

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 2000 | |
| uInt64 | CORRELATION_ID | 14522 | |
| Int32 | ACCOUNT_ID | 200 | |
| String | WALLET_MSG_TYPE | "WTHD" | |
| uInt64 | WALLET_ID | 5000 | |
| uInt64 | FROM_WALLET_ID | 0 | Not used, value doesn't matter |
| Double | SIZE | 100000 | |
| Byte | WITHDRAWAL_FROZEN | 0 | Not used, value doesn't matter |
| Byte | TRADING_FROZEN | 0 | Not used, value doesn't matter |

#### Wallet transfer tick schema

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 2000 | |
| uInt64 | CORRELATION_ID | 14522 | |
| Int32 | ACCOUNT_ID | 200 | |
| String | WALLET_MSG_TYPE | "TRNS" | |
| uInt64 | WALLET_ID | 5000 | |
| uInt64 | FROM_WALLET_ID | 5002 | |
| Double | SIZE | 100000 | |
| Byte | WITHDRAWAL_FROZEN | 0 | Not used, value doesn't matter |
| Byte | TRADING_FROZEN | 0 | Not used, value doesn't matter |

#### Wallet freeze tick schema

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 2000 | |
| uInt64 | CORRELATION_ID | 14522 | |
| Int32 | ACCOUNT_ID | 200 | |
| String | WALLET_MSG_TYPE | "FRZ" | |
| uInt64 | WALLET_ID | 5000 | |
| uInt64 | FROM_WALLET_ID | 0 | Not used, value doesn't matter |
| Double | SIZE | 0 | Not used, value doesn't matter |
| Byte | WITHDRAWAL_FROZEN | 1 | When this flag is set, withdrawals for a wallet aren't allowed |
| Byte | TRADING_FROZEN | 0 | When this flag is set, orders and cancellations will be rejected |

### Fee input

From this input EP gets fees, in percentages. Tick schema is the following:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 2000 | |
| Int32 | ACCOUNT_ID | 125 | |
| Double | TAKER_FEE | 0.2 | For taker orders |
| Double | MAKER_FEE | -0.1 | For maker orders |

### Freeze input

From this input EP gets freeze and unfreeze messages for trading pair. EP expects to get trading pair freeze messages under one of symbol names that are processed by a thread which is executing a given instance of EP. Unfreeze of the same trading pair should come under the same symbol name. If EP is processed by multiple threads, a freeze and corresponding unfreeze message should be reported to one symbol processed by a given thread, for all threads.

When trading is frozen (TRADING_FROZEN=1), EP will reject all orders/cancellations for that trading pair, until it gets unfreeze message for that treading pair (TRADING_FROZEN=0). When matching is frozen (MATCHING_ENGINE_FROZEN=1), OM::MATCHING_ENGINE_SIMPLE will add orders to the book, but will not do matching, until it receives unfreeze message for that trading pair (MATCHING_ENGINE_FROZEN=0). EP processes TRADING_FROZEN flag, and propagates MATCHING_ENGINE_FROZEN flag to OM::MATCHING_ENGINE_SIMPLE as an order (ORDER_TYPE=F to freeze and ORDER_TYPE=U to unfreeze).

Tick schema is the following:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| uInt32 | OMDSEQ | 2000 | |
| Int32 | TRD_PAIR_ID | 2 | |
| Byte | TRADING_FROZEN | 1 | |
| Byte | MATCHING_ENGINE_FROZEN | 0 | |

Python class name: Om_walletManager

**Output:** EP has 6 outputs.

#### Orders output

Orders output has the same fields as input order, but for rejected orders/cancellations has additional RECORD_TYPE='r' field.

#### Wallet output

For each wallet change EP propagates a wallet update tick. Those updates should be stored under WLTU tick type, for recovery purpose. State key for wallet updates is WALLET_ID. State keys are described in datamodeling.html (section: Non-order book time series with state keys).

Wallet updates have the following fields:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| Int32 | ACCOUNT_GROUP_ID | 3 | |
| Int32 | ACCOUNT_ID | 240 | |
| uInt64 | CORRELATION_ID | 20040 | |
| Uint64 | WALLET_ID | 1550 | |
| Double | AVAILABLE_SIZE | 12000.000000 | |
| Double | RESERVED_SIZE | 4.123988 | |
| Byte | WITHDRAWAL_FROZEN | 0 | |
| Byte | TRADING_FROZEN | 0 | |
| Byte | UPDATE_CAUSE | 1 | |

UPDATE_CAUSE field can have the following values:

- 1 - deposit
- 2 - withdrawal
- 3 - transfer from
- 4 - transfer to
- 5 - freeze
- 6 - reservation
- 7 - rejection
- 8 - cancellation
- 9 - fill
- 10 - fee

#### Confirmations output

If wallet transfer or wallet withdrawal messages fail (either becuase the wallet doesn't exist, or withdrawals for that wallet are frozen, or there isn't sufficient money to withdraw), EP generates a confirmation tick. Confirmation ticks should be stored under CNFR tick type, for recovery purpose. Tick schema is the following:

| Field type | Field name | Example value | Description |
|---|---|---|---|
| Int32 | ACCOUNT_GROUP_ID | 2 | |
| Int32 | ACCOUNT_ID | 1220 | |
| uInt32 | OMDSEQ | 15600 | |
| uInt64 | CORRELATION_ID | 1222500 | |

#### Fills output

After processing a fill from Matching Engine, EP generates a fill tick with the following fields. Fill ticks should be stored under FILL tick type, for recovery purpose.

| Field type | Field name | Example value | Description |
|---|---|---|---|
| Int32 | ACCOUNT_GROUP_ID | 3 | |
| Int32 | ACCOUNT_ID | 2200 | |
| Int32 | USER_ID | 2600 | |
| uInt64 | FROM_WALLET_ID | 51000 | |
| uInt64 | TO_WALLET_ID | 51002 | |
| uInt64 | FEE_WALLET_ID | 51001 | |
| Int32 | TRD_PAIR_ID | 6 | |
| Byte | BUY_SELL_FLAG | 0 | |
| Double | SIZE | 0.999896 | Executed size |
| Double | ORIG_SIZE | 1.000896 | Original size of the order |
| Double | REMAINING_SIZE | 0.001000 | Remaining size of the order |
| Double | PRICE | 5000.899965 | Executed price |
| Double | STOP_VAL | NaN | Represents an absolute or relative stop price |
| Double | VWAP | NaN | Volume weighted average price of the particular fill |
| Double | ORIG_PRICE | 5000.899965 | Original order's price |
| String | ORDER_TYPE | "M" | |
| uInt64 | ORDER_ID | 563320 | |
| uInt32 | OMDSEQ | 4500 | |
| uInt64 | CORRELATION_ID | 1222500 | |
| |
| Byte | PAY_FROM_FEE_WALLET | 1 | |
| Double | FROM_WALLET_AVAILABLE_SIZE | 4000.666000 | Available size of market currency wallet after applying the fill. |
| Double | FROM_WALLET_RESERVED_SIZE | 0.563000 | Reserved size of market currency wallet after applying the fill. |
| Double | TO_WALLET_AVAILABLE_SIZE | 10000.456329 | Available size of non-market currency wallet after applying the fill. |
| Double | TO_WALLET_RESERVED_SIZE | 500.123998 | Reserved size of non-market currency wallet after applying the fill. |
| Double | FEE_WALLET_PAYMENT | 0.004599 | Fee taken from fee wallet (negative when EP adds fee to the fee wallet), 0 if fee was taken to destination wallet |
| Double | DEST_WALLET_FEE | 0 | Fee taken from destination wallet, 0 if fee was taken from fee wallet |
| uInt64 | COUNTER_PARTY_ORDER_ID | 1256 | |
| Byte | MARKET_TAKER_FLAG | 0 | |
| msec64 | CURRENT_TIME | 1540492000000 | |
| nsec64 | ORIG_TIME | 1540491900000 | Original order's timestamp |

#### Rejection output

For rejected orders (by both OM::WALLET_MANAGER and OM::MATCHING_ENGINE_SIMPLE EPs) EP generates a tick with input ORD tick schema + ORIG_TIME fields. Ticks from this output should be stored under RJC tick type, for recovery purpose. For orders rejected by OM::WALLET_MANAGER REASON field will have one of the following values.

- 1 - source wallet wasn't found
- 2 - for buy limit orders SIZE * PRICE < 10e-8
- 3 - wallet doesn't have enough balance
- 4 - trading for source wallet is frozen
- 5 - trading for destination wallet is frozen
- 6 - trading for trading pair id is frozen
- 7 - withdrawals for source wallet are frozen
- 8 - trading pair id is missing from TRD_PAIR_FEE_MAP_OTQ query

#### Cancellation output

For successfully canceled orders EP generates a tick with input ORD tick schema + ORIG_TIME + CANCELLED_SIZE + VWAP fields. If WALLET_MANAGER.SUBMIT_FULL_CNC_TICKS configuration parameter is set to false, CNC ticks will have only ORDER_ID, ORIG_TIME and VWAP fields. Ticks from this output should be stored under CNC tick type, for recovery purpose.

#### Fee and freeze outputs

Fee and freeze outputs has the same information as input fee and freeze messages, those outputs are only for recovery purposes. Fee ticks should be stored under FEE tick type, freeze ticks should be stored under FRZ tick type, for recovery purpose.

**Parameters:**

- USER_STATE_DB_NAME - used for recovery, should point to the database where EP output was written before the restart
- MAX_ACCOUNT_GROUP_ID - maximum account group id
- MAX_ACCOUNT_ID - maximum account id
- MAX_TRADING_PAIR_ID - maximum value of trading pair id
- FILL_PROCESSING_DELAY - specifies the delay for feedback events in milliseconds
- MAX_INACTIVITY_INTERVAL - maximum allowed internal for input partition inactivity in seconds. Default: 30
- MAX_INITIALIZATION_DAYS - the number of days to go back in search of the full state of a time series. Default: 2
- TRD_PAIR_FEE_MAP_OTQ - otq query, which contains mappings between trading pair ids and fee trading pair ids. This is a mandatory option. Default: ""
- TRD_PAIR_FEE_MAP_OTQ_PARAMS - otq parameters for fee trading pair map otq query. Default: ""
- DFLT_FEE_RATE_TRD_PAIR_MAP_OTQ - otq query, which contains default currency rates between market currencies and fee currency. This is a mandatory option. Default: ""
- DFLT_FEE_RATE_TRD_PAIR_MAP_OTQ_PARAMS - otq parameters for default fee rate trading pair map otq query. Default: ""
- ORDER_TICK_SCHEMA_FILE - specifies the file which contains order/cancellation tick schema in the format type field_name1 = default_value,.... This is a mandatory parameter. If file isn't found in the current directory, it's searched in the CSV_FILE_PATH.

**Configuration parameters:**

- WALLET_MANAGER.CONFIGURATION_FILE - path of the wallet manager configuration file
- WALLET_MANAGER.REPORT_MESSAGE_RATE - enables message rate reporting. Default: true
- WALLET_MANAGER.NUM_TICKS_BETWEEN_REPORTS - number of ticks between two reports. Default: 500,000
- WALLET_MANAGER.MAX_INTERNAL_ERRORS_TO_SURVIVE - number of internal errors to survive. Default: 0
- WALLET_MANAGER.MAX_ACCUMULATED_MESSAGE_COUNT - maximum number of input ticks to accumulate. When accumulated messages' count exceeds configured value, wallet manager will sleep until queue size gets decreased. Default: 1,000,000
- WALLET_MANAGER.SLEEP_INTERVAL_WHEN_QUEUE_IS_FULL - sleep interval in milliseconds to sleep when queue is full. Default: 100 msec
- WALLET_MANAGER.SUBMIT_FULL_CNC_TICKS - if set, EP will submit CNC ticks with full tick schema. Default: true
