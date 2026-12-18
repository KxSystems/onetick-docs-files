---
name: OPTION_PRICE
kind: event_processor
category: Aggregation
source: ep_guide/EP/OPTION_PRICE.htm
---

# OPTION_PRICE

**Type:** Aggregation

**Description:** For each bucket, computes call/put option price and (optionally) related Greeks for the last tick in the bucket.

Python class name: OptionPrice

**Input:** A time series of ticks having the PRICE attribute.

This EP requires several parameters to compute the option price. Those are, **OPTION_TYPE**, **STRIKE_PRICE**, **EXPIRATION_DATE** or **DAYS_TILL_EXPIRATION**, **VOLATILITY**, and **INTEREST_RATE**. Each parameter can be specified, either via a symbol parameter with the same name or via a tick field, by specifying the name of that field as an EP parameter, as follows. Besides, **VOLATIITY** and **INTEREST_RATE** can also be specified on EP basis. In either case, the **OPTION_TYPE** value must be set to either **CALL** or **PUT**. **EXPIRATION_DATE** is in YYYYMMDD format, a string in case of a symbol parameter and an integer in case of a tick attribute. Additionally, **NUMBER_OF_STEPS** should be specified on EP basis in case of Cox-Ross-Rubinstein method.

If the underlying instrument pays cash dividends before the option expires, those payments can be supplied via the optional **DIVIDENDS_FILE_NAME** parameter, which names a file of corporate actions reference data. When it is omitted, the underlying is treated as paying no dividends.

**Output:** A time series of ticks, one tick for each bucket interval.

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
- ALL_FIELDS_FOR_RUNNING (Boolean)

Specifies whether all input tick fields should be present in the output ticks of this EP  when IS_RUNNING_AGGR=true
 Default: false

-

**VOLATILITY** (numeric)
 The historical volatility of the asset’s returns.
- **INTEREST_RATE** (numeric)

The risk-free interest rate.

- **COMPUTE_MODEL** (enumeration)

Allowed values are BS and CRR. Choose between Black–Scholes (BS) and Cox-Ross-Rubinstein (CRR) models for computing call/put option price.
 Default: BS

- **NUMBER_OF_STEPS** (integer)

Specifies the number of time steps between the valuation and expiration dates. This is a mandatory parameter for CRR model.

- **COMPUTE_DELTA** (Boolean)

Specifies whether Delta is to be computed or not. This parameter is used only in case of BS model.
 Default: false

- **COMPUTE_GAMMA** (Boolean)

Specifies whether Gamma is to be computed or not. This parameter is used only in case of BS model.
 Default: false

- **COMPUTE_THETA** (Boolean)

Specifies whether Theta is to be computed or not. This parameter is used only in case of BS model.
 Default: false

- **COMPUTE_VEGA** (Boolean)

Specifies whether Vega is to be computed or not. This parameter is used only in case of BS model.
 Default value: false

- **COMPUTE_RHO** (Boolean)

Specifies whether Rho is to be computed or not. This parameter is used only in case of BS model.
 Default: false

- **VOLATILITY_FIELD_NAME** (string)
 Specifies name of the field, which carries the historical volatility of the asset’s returns.
 Default: empty
- **INTEREST_RATE_FIELD_NAME** (string)
 Specifies name of the field, which carries the risk-free interest rate.
 Default: empty
- **OPTION_TYPE_FIELD_NAME** (string)
 Specifies name of the field, which carries the option type (either **CALL** or **PUT**).
 Default: empty
- **UNDERLYING_PRICE_FIELD_NAME** (string)
 Specifies name of the field, which carries the underlying price of the option.
 Default: PRICE
- **STRIKE_PRICE_FIELD_NAME** (string)
 Specifies name of the field, which carries the strike price of the option.
 Default: empty
- **DAYS_IN_YEAR** (numeric)
 Specifies number of days in a year (say, 365 or 252 (business days, etc.). Used with **DAYS_TILL_EXPIRATION** parameter to compute the fractional years till expiration.
 Default: 365
- **DAYS_TILL_EXPIRATION_FIELD_NAME** (string)
 Specifies name of the field, which carries number of days (it can be fractional, represented by the double type) till expiration of the option. If the number of days till expiration is negative, computed options price is returned as NaN.
 Default: empty
- **EXPIRATION_DATE_FIELD_NAME** (string)
 Specifies name of the field, which carries the expiration date of the option, in YYYYMMDD format.
 Default: empty
- **DIVIDENDS_FILE_NAME** (string)

Names a comma-separated file of dividends reference data, with a header line naming its columns, carrying the cash dividends of the underlying instruments. Columns may appear in any order and other columns are ignored.

| Column | Meaning |
|---|---|
| SYMBOL_NAME | The instrument the row applies to. Matched against the queried symbol either as written or stripped of its symbology and database prefix, so data written for A.N is found by a query on TAQ::A.N. |
| EFFECTIVE_DATETIME | When the dividend is paid, as YYYYMMDD or YYYYMMDDhhmmss in GMT, or as milliseconds since epoch. |
| CASH_DIVIDEND | The cash amount per share. |

SYMBOL_NAME,EFFECTIVE_DATETIME,CASH_DIVIDEND
 IBM,20090301000000,0.25

Only dividends effective after the timestamp of the tick being priced and no later than expiration take part; a date given without a time is taken at midnight GMT. Their value as of the tick is subtracted from the underlying price, and the option price and the Greeks are computed on that adjusted price. DELTA, GAMMA and VEGA are with respect to that price; THETA and RHO also carry its own movement, as it falls when the payments draw nearer and rises with the interest rate. An error is reported if the dividends are worth at least as much as the underlying price.

A file named without a directory is looked up along CSV_FILE_PATH, and is uploaded from the client host when absent on the tick server, which requires TICK_SERVER_CSV_CACHE_DIR. The directory must be one the user may read through this event processor, as for [CSV_FILE_QUERY](CSV_FILE_QUERY.md). A URL or an HDFS path is not accepted.

The value may be an expression, in which case it is evaluated for each symbol and a separate file can be named per instrument. Note that a symbol parameter has to be wrapped in expr() for that; written on its own it is taken as a literal file name.

OPTION_PRICE(..., DIVIDENDS_FILE_NAME="expr(_SYMBOL_PARAM.DIV_FILE)")

Each distinct file is read only once, however many symbols name it.
 Default: empty, meaning the underlying pays no dividends

**Notes:** See the [notes on generic aggregations](_reference/GenericAggregations.md).

**Examples:**

Compute option price with 1 minute buckets for the option files specified as input symbols and symbol date for all the symbols in the option file set to 20050103.

[CSV_FILE_LISTING](CSV_FILE_LISTING.md)()

[QUERY_SYMBOLS](QUERY_SYMBOLS.md)(20050103)

OPTION_PRICE(60, SECONDS, ,false, AS_SEPARATE_BUCKET, "0.2","0.05", false, false, false, false, false)

See also [CSV_FILE_LISTING](CSV_FILE_LISTING.md).

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: price, option, options, Black-Scholes, call, put, Greeks, theoretical price, volatility, delta, gamma, theta, vega, rho, dividends, cash dividend, corporate actions, reference data, payment date
