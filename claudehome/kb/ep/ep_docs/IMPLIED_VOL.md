---
name: IMPLIED_VOL
kind: event_processor
category: Aggregation
source: ep_guide/EP/IMPLIED_VOL.htm
---

# IMPLIED_VOL

**Type:** Aggregation

**Description:** For each bucket, computes implied volatility value for the last tick in the bucket, based on the Black-Scholes option pricing model.

Python class name: ImpliedVol

**Input:** A time series of ticks, having the **PRICE** and OPTION_PRICE attributes.

This EP requires several parameters to compute the implied volatility. Those are, **OPTION_TYPE**, **STRIKE_PRICE**, **EXPIRATION_DATE** or **DAYS_TILL_EXPIRATION** and **INTEREST_RATE**. Each parameter can be specified either via a symbol parameter with the same name, or via a tick field, by specifying name of that field as an EP parameter (see below). Besides, **INTEREST_RATE** can also be specified on EP basis. In either case **OPTION_TYPE** must have either **CALL** value, or **PUT**. **EXPIRATION_DATE** is in YYYYMMDD format, a string in case of a symbol parameter and an integer in case of a tick attribute.

If the underlying instrument pays cash dividends before the option expires, those payments can be supplied via the optional **DIVIDENDS_FILE_NAME** parameter, which names a file of corporate actions reference data. When it is omitted, the underlying is treated as paying no dividends.

**Output:** A time series of ticks, one tick for each bucket interval.

**Parameters:** See [parameters common to generic aggregations](_reference/AggregationParams.md).

- [**BUCKET_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**BUCKET_INTERVAL_UNITS**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_INTERVAL**](_reference/AggregationParams.md) (seconds)
- [**OUTPUT_INTERVAL_UNITS**](_reference/AggregationParams.md) (SECONDS/TICKS)
- [**IS_RUNNING_AGGR**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_TIME**](_reference/AggregationParams.md) (Boolean)
- [**BUCKET_END_CRITERIA**](_reference/AggregationParams.md) (expression)
- [**BOUNDARY_TICK_BUCKET**](_reference/AggregationParams.md) (NEW/PREVIOUS)
- [**ALL_FIELDS_FOR_SLIDING**](_reference/AggregationParams.md) (Boolean)
- [**PARTIAL_BUCKET_HANDLING**](_reference/AggregationParams.md) (enumerated type)
- [**OUTPUT_FIELD_NAME**](_reference/AggregationParams.md) (string)
- [**GROUP_BY**](_reference/AggregationParams.md) (string)
- [**GROUPS_TO_DISPLAY**](_reference/AggregationParams.md) (enumerated)
- **[GROUP_END_CRITERIA](_reference/AggregationParams.md)** (expression)
- [**BUCKET_END_PER_GROUP**](_reference/AggregationParams.md) (Boolean)
- **INTEREST_RATE** (numeric)

The risk-free interest rate.

- **PRICE_FIELD_NAME** (string)

The name of the field carrying the price value.
 Default: PRICE

- **OPTION_PRICE_FIELD_NAME** (Boolean)

The name of the field carrying the option price value.
 Default: OPTION_PRICE

- **METHOD** (enumeration)

Allowed values are NEWTON, NEWTON_WITH_FALLBACK and BISECTIONS. Choose between NEWTON and BISECTIONS for finding successively better approximations to the implied volatility value. Choose NEWTON_WITH_FALLBACK to automatically fall back to BISECTIONS method when NEWTON fails to converge.
 Default: NEWTON

- **PRECISION** (numeric)
 Precision of the implied volatility value.
 Default: 1.0e-5
- **VALUE_FOR_NON_CONVERGE ** (enumeration)

Allowed values are NAN_VAL and CLOSEST_FOUND_VAL, where CLOSEST_FOUND_VAL stands for the volatility value for which the difference between calculated option price and input option price is minimal. Choose between NAN_VAL and CLOSEST_FOUND_VAL as implied volatility value, when the root-finding method does not converge within the specified precision.
 Default: NAN_VAL

- **INTEREST_RATE_FIELD_NAME** (string)
 Specifies name of the field, which carries the risk-free interest rate. It is the annualized rate, continuously compounded. The value is 0-based, i.e. 0 stands for 0% interest rate, 0.03 - for 3% interest rate
 Default: empty
- **OPTION_TYPE_FIELD_NAME** (string)
 Specifies name of the field, which carries the option type (either **CALL** or **PUT**).
 Default: empty
- **STRIKE_PRICE_FIELD_NAME** (string)
 Specifies name of the field, which carries the strike price of the option.
 Default: empty
- **DAYS_IN_YEAR** (numeric)
 Specifies number of days in a year (say, 365 or 252 (business days, etc.). Used with DAYS_TILL_EXPIRATION parameter to compute the fractional years till expiration.
 Default: 365
- **DAYS_TILL_EXPIRATION_FIELD_NAME** (string)
 Specifies name of the field, which carries number of days till expiration of the option.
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

Only dividends effective after the timestamp of the tick being processed and no later than expiration take part; a date given without a time is taken at midnight GMT. Their value as of the tick is subtracted from the underlying price, and the implied volatility is solved for against that adjusted price, so a price from OPTION_PRICE is inverted back to its original volatility only when both are given the same file. An error is reported if the dividends are worth at least as much as the underlying price.

A file named without a directory is looked up along CSV_FILE_PATH, and is uploaded from the client host when absent on the tick server, which requires TICK_SERVER_CSV_CACHE_DIR. The directory must be one the user may read through this event processor, as for [CSV_FILE_QUERY](CSV_FILE_QUERY.md). A URL or an HDFS path is not accepted.

The value may be an expression, in which case it is evaluated for each symbol and a separate file can be named per instrument. Note that a symbol parameter has to be wrapped in expr() for that; written on its own it is taken as a literal file name.

IMPLIED_VOL(..., DIVIDENDS_FILE_NAME="expr(_SYMBOL_PARAM.DIV_FILE)")

Each distinct file is read only once, however many symbols name it.
 Default: empty, meaning the underlying pays no dividends

**Notes:** See [notes on generic aggregations](_reference/GenericAggregations.md).

[Generic aggregations](_reference/GenericAggregations.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: price, option, options, Black-Scholes, call, put, implied, volatility, dividends, cash dividend, corporate actions, reference data, payment date.
