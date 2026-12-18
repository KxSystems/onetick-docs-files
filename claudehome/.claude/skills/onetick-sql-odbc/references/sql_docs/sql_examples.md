# OneTick SQL Examples

## list of dbs

Example code

```
SELECT *
FROM
 OTQ_CHAIN."SHOW_DB_LIST"
WHERE
 start_time = '2003-12-01 00:00 GMT'
 AND end_time='2003-12-02 00:00 GMT'
 AND SYMBOL_NAME='DUMMY'
```

## list of tables of DEMO_L1 db

Example code

```
SELECT *
FROM
 OTQ_CHAIN."DB/SHOW_TICK_TYPES"
WHERE
 start_time = '2003-12-01 00:00 GMT'
 AND end_time='2003-12-02 00:00 GMT'
 AND SYMBOL_NAME='DEMO_L1::'
```

## list of DEMO_L1.TRD columns for symbol A

Example code

```
SELECT *
FROM
 OTQ_CHAIN."SHOW_TICK_DESCRIPTOR;TRD"
WHERE
 start_time = '2003-12-01 00:00 GMT'
 AND end_time='2003-12-02 00:00 GMT'
 AND SYMBOL_NAME='DEMO_L1::A'
```

## VWAP by minute on December 1st 2003 for DEMO_L1::A

Example code

```
SELECT
 vwap(PRICE_FIELD_NAME=PRICE, SIZE_FIELD_NAME = SIZE) VWAP
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 and end_time='2003-12-02 00:00'
 and symbol_name = 'A'
GROUP BY
 time_bucket(1m)
```

## 5 minute moving average for price DEMO_L1:A on December 1st 2003

Example code

```
SELECT
 AVG(PRICE) OVER(ORDER BY TIMESTAMP RANGE INTERVAL '5' MINUTE PRECEDING) M_AVG
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## sma price across 5 rows for DEMO_L1:A on December 1st 2003

Example code

```
SELECT
 AVG(PRICE) OVER(ORDER BY TIMESTAMP ROWS BETWEEN 4 PRECEDING AND CURRENT ROW) SMA
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## 5 second sma price for DEMO_L1:A on December 1st 2003

Example code

```
SELECT
 AVG(PRICE) OVER(ORDER BY TIMESTAMP RANGE INTERVAL '5' SECOND PRECEDING) SMA
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## average price by exchange for symbol DEMO_L1::A on 1 December 2003 from 14:00 to 14:30 EST5EDT

Example code

```
SELECT
 AVG(PRICE) AVG
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME = 'A' GROUP BY EXCHANGE
```

## cumulative sum of sizes across day for DEMO_L1:A on the 1st December 2003

Example code

```
SELECT
 SUM(PRICE) OVER(ORDER BY TIMESTAMP)
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## Correlation between prices for DEMO_L1::A and DEMO_L1::AA on 1 December 2003 from 14:00 to 14:30 EST5EDT

Example code

```
SELECT
 CORRELATION(trd1.PRICE, trd2.PRICE) C
FROM
 DEMO_L1.TRD TRD1,
 DEMO_L1.TRD TRD2
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND TRD1.SYMBOL_NAME = 'A'
 AND TRD2.SYMBOL_NAME ='AA'
 AND sametime_as_existing(TRD1.TIMESTAMP,TRD2.TIMESTAMP,0) = TRUE
```

## duration of spread of ask and bid > 0.5 for DEMO_L1:A and DEMO_L1:AA on December 1st 2003

Example code

```
SELECT
 SYMBOL_NAME,
 SUM(DURATION) AS TOTAL_SPREAD_DURATION
FROM (
 SELECT
 SYMBOL_NAME,
 TIMESTAMP,
 CASE
 WHEN ASK_PRICE - BID_PRICE > 0.5 THEN
 LEAD(TIMESTAMP) OVER (
 PARTITION BY SYMBOL_NAME ORDER BY TIMESTAMP
 ) - TIMESTAMP
 ELSE 0
 END AS DURATION
 FROM DEMO_L1.QTE
	WHERE start_time= '2003-12-01 00:00' AND end_time='2003-12-02 00:00' AND SYMBOL_NAME IN ('A', 'AA')
 ) SPREAD_DATA
GROUP BY SYMBOL_NAME
```

## first 1000 rows for symbol DEMO_L1::A on 1 December 2003 from 14:00 to 14:30 EST5EDT

Example code

```
SELECT
 *
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME = 'A'
LIMIT 1000
```

## first and last price per day for symbol DEMO_L1::A in December 2003

Example code

```
SELECT
 first(PRICE) FIRST,
 last(PRICE) LAST
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-31 00:00'
 AND SYMBOL_NAME = 'A'
GROUP BY time_bucket(1d)
```

## average trade price for symbol DEMO_L1::A on 1 December 2003 from 14:00 to 14:30 EST5EDT grouped by 1000 rows

Example code

```
SELECT
 AVG(PRICE) AVG
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME = 'A'
GROUP BY ticks_bucket(1000)
```

## avarage quote ask prices for symbols starting with 'A' in DEMO_L1 database on 1 December 2003 from 14:00 to 14:30 EST5EDT grouped by 5 minutes

Example code

```
SELECT
 AVG(ASK_PRICE) AVG
FROM
 DEMO_L1.QTE
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME LIKE 'A%'
GROUP BY
 SYMBOL_NAME,
 time_bucket(5m)
```

## last 1000 rows for symbol DEMO_L1::A on 1 December 2003 from 14:00 to 14:30 EST5EDT

Example code

```
SELECT *
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME = 'A'
ORDER BY TIMESTAMP DESC LIMIT 1000
```

## latest price for all symbols since 1 December 2003

Example code

```
SELECT
 LAST(PRICE) LATEST,
 SYMBOL_NAME
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time = 'NOW()'
 AND SYMBOL_NAME LIKE '%'
GROUP BY SYMBOL_NAME
```

## latest price for symbol DEMO_L1::A on since 1 December 2003

Example code

```
SELECT
 LAST(PRICE) LATEST
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time = 'NOW()'
 AND SYMBOL_NAME = 'A'
```

## latest record for symbol DEMO_L1::A on 1 December 2003

Example code

```
SELECT *
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
ORDER BY
 TIMESTAMP DESC LIMIT 1
```

## max size across symbols on 1 December 2003 by exchange

Example code

```
SELECT
 EXCHANGE,
 MAX(SIZE) MAX_SIZE
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME LIKE '%'
GROUP BY EXCHANGE
```

## mean trade price for symbol DEMO_L1::A on 1 December 2003

Example code

```
SELECT
 AVG(PRICE) MEAN
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## median price by exchange for symbol DEMO_L1::A on 1 December 2003 from 14:00 to 14:30 EST5EDT

Example code

```
SELECT
 median(PRICE) M
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME = 'A'
GROUP BY EXCHANGE
```

## ohlc by 5 minutes for DEMO_L1:A on December 1st 2003 GMT

Example code

```
SELECT
 first(PRICE) OPEN,
 last(PRICE) CLOSE,
 MAX(PRICE) HIGH,
 MIN(PRICE) LOW
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00 GMT'
 AND end_time='2003-12-02 00:00 GMT'
 AND SYMBOL_NAME = 'A'
GROUP BY time_bucket(5m)
```

## ohlc price by day for DEMO_L1:A in December 2003

Example code

```
SELECT
 first(PRICE) OPEN,
 last(PRICE) CLOSE,
 MAX(PRICE) HIGH,
 MIN(PRICE) LOW
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-31 00:00'
 AND SYMBOL_NAME = 'A'
GROUP BY time_bucket(1d)
```

## Volume Weighted Average Price for 1 day period in December 2003 for DEMO_L1::A

Example code

 SELECT vwap(*) VWAP FROM DEMO_L1.TRD WHERE start_time = '2003-12-01 00:00' AND end_time = '2003-12-31 00:00' AND SYMBOL_NAME = 'A' GROUP BY time_bucket(1d)

## Volume Weighted Average Price for 1 day period in December 2003 for DEMO_L1::A

Example code

```
SELECT
 vwap(PRICE_FIELD_NAME = PRICE, SIZE_FIELD_NAME = SIZE) VWAP
FROM
 DEMO_L1.TRD
WHERE
 start_time = '2003-12-01 00:00'
 AND end_time = '2003-12-31 00:00'
 AND SYMBOL_NAME = 'A'
GROUP BY time_bucket(1d)
```

## prevailing price 1 day before 2024-01-03 08:22:51.848 UTC for symbol LSE::VOD

Example code

```
SELECT
 PRICE
FROM
 LSE.TRD T
WHERE
 SYMBOL_NAME='VOD'
 AND TIMESTAMP = '2024-01-03 08:22:51.848 UTC'
 AND T.init_lookback = 86400
```

## price 5 minutes back for symbol LSE_SAMPLE::VOD between '2024-01-03 08:00:00 UTC' and '2024-01-04 16:00:00 UTC'

Example code

```
SELECT
 TIMESTAMP,
 PRICE
 time_shift('PRICE',-300000) AS PRICE_BACK_300S
FROM
 LSE_SAMPLE.TRD
WHERE
 SYMBOL_NAME = 'VOD'
 AND TIMESTAMP >= '2024-01-03 08:00:00 UTC'
 AND TIMESTAMP < '2024-01-04 16:00:00 UTC'
```

## price 5 minutes forward UTC for symbol LSE_SAMPLE::VOD between '2024-01-03 08:00:00 UTC' and '2024-01-04 16:00:00 UTC'

Example code

```
SELECT
 TIMESTAMP,
 PRICE
 time_shift('PRICE',300000) AS PRICE_FWD_300S
FROM
 LSE_SAMPLE.TRD
WHERE
 symbol_name = 'VOD'
 AND TIMESTAMP >= '2024-01-03 08:00:00 UTC'
 AND TIMESTAMP < '2024-01-04 16:00:00 UTC'
```

## quotes asof join to trades for DEMO_L1:A on December 1st 2003

Example code

 SELECT * FROM DEMO_L1..TRD AS TRD, DEMO_L1..QTE QTE WHERE TRD.SYMBOL_NAME = 'A' AND QTE.SYMBOL_NAME = 'A' AND TRD.EXCHANGE = QTE.EXCHANGE AND start_time = '2003-12-01 0:00' AND end_time = '2003-12-02 0:00' AND sametime_as_existing(TRD.TIMESTAMP,QTE.TIMESTAMP,0) = TRUE

## Match a trade with the most recent quote as of the trade's timestamp for DEMO_L1:A on December 1st 2003

Example code

 SELECT * FROM DEMO_L1..TRD AS TRD, DEMO_L1..QTE QTE WHERE TRD.SYMBOL_NAME = 'A' AND QTE.SYMBOL_NAME = 'A' AND TRD.EXCHANGE = QTE.EXCHANGE AND start_time = '2003-12-01 0:00' AND end_time = '2003-12-02 0:00' AND sametime_as_existing(TRD.TIMESTAMP,QTE.TIMESTAMP,0) = TRUE

## Match a trade with a quote as if the trade occurred 5 seconds later. for DEMO_L1:A on December 1st 2003

Example code

 SELECT * FROM DEMO_L1..TRD AS TRD, DEMO_L1..QTE QTE WHERE TRD.SYMBOL_NAME = 'A' AND QTE.SYMBOL_NAME = 'A' AND TRD.EXCHANGE = QTE.EXCHANGE AND start_time = '2003-12-01 0:00' AND end_time = '2003-12-02 0:00' AND sametime_as_existing(TRD.TIMESTAMP,QTE.TIMESTAMP,5000) = TRUE

## Match a trade with a quote as if the trade occurred 5 seconds earlier. for DEMO_L1:A on December 1st 2003

Example code

```
SELECT *
FROM
 DEMO_L1..TRD AS TRD, DEMO_L1..QTE QTE
WHERE
 TRD.SYMBOL_NAME = 'A'
 AND QTE.SYMBOL_NAME = 'A'
	AND TRD.EXCHANGE = QTE.EXCHANGE
 AND start_time = '2003-12-01 0:00'
 AND end_time = '2003-12-02 0:00'
	AND sametime_as_existing(TRD.TIMESTAMP,QTE.TIMESTAMP,-5000) = TRUE
```

## rank best 10 DEMO_L1::A trades by size for December 1st 2003 allowing ties

Example code

```
SELECT *
FROM
 (
 SELECT
 TRD.*,
 RANK() OVER(ORDER BY SIZE DESC) RANK
 FROM
 DEMO_L1.TRD TRD
 WHERE start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
 )
WHERE RANK >= 10
```

## rank top 10 DEMO_L1::A trades by size for December 1st 2003 no ties

Example code

```
SELECT *
FROM
 (
 SELECT
 TRD.*,
 ROW_NUMBER() OVER(ORDER BY SIZE) R
 FROM
 DEMO_L1.TRD TRD
 WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
 )
WHERE R <= 10
```

## rank top 10 DEMO_L1::A trades by size for December 1st 2003

Example code

```
SELECT *
FROM
 (
 SELECT
 TRD.*,
 ROW_NUMBER() OVER(ORDER BY SIZE DESC) R
 FROM
 DEMO_L1.TRD TRD
 WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND symbol_name = 'A'
 )
WHERE R <=10
```

## rank worst 10 DEMO_L1::A trades by size for December 1st 2003 no ties

Example code

```
SELECT *
FROM
 (
 SELECT
 TRD.*,
 ROW_NUMBER() OVER(ORDER BY SIZE) R
 FROM
 DEMO_L1.TRD TRD
 WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
 )
WHERE R <= 10
```

## return changes in price between 14:00 to 14:30 December 1st 2003 EST5EDT for DEMO_L1::A and DEMO_L1::AA

Example code

```
SELECT
 PRICE,
 PRICE - LAG(PRICE) OVER(PARTITION BY SYMBOL_NAME ORDER BY TIMESTAMP) CHANGE,
 SYMBOL_NAME
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME IN ('A', 'AA')
```

## return prices of the current and previous 2 trades for DEMO_L1:A on the 1st December 2003 between 14:00 to 14:30 EST5EDT

Example code

```
SELECT
 PRICE,
 LAG(PRICE) OVER(ORDER BY TIMESTAMP) PREV,
 LAG(PRICE, 2) OVER(ORDER BY TIMESTAMP) prev2
FROM
 DEMO_L1.TRD trd
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 AND end_time='2003-12-01 14:30 EST5EDT'
 AND SYMBOL_NAME = 'A'
```

## running average price across December 1st 2003 for DEMO_L1:A

Example code

```
SELECT
 AVG(PRICE) OVER(ORDER BY TIMESTAMP) RAVG
FROM
 DEMO_L1.TRD trd
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND symbol_name = 'A'
```

## running high price across December 1st 2003 for DEMO_L1:A

Example code

```
SELECT
 MAX(PRICE) OVER(ORDER BY TIMESTAMP) MAX
FROM
 DEMO_L1.TRD trd
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND symbol_name = 'A'
```

## running max price across December 1st 2003 for DEMO_L1:A

Example code

```
SELECT
 MAX(PRICE) OVER(ORDER BY TIMESTAMP) MAX
FROM
 DEMO_L1.TRD TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## kurtosis of trade price for symbol DEMO_L1::A on 1 December 2003

Example code

```
SELECT
 standardized_moment(INPUT_FIELD_NAME=PRICE, DEGREE=4) AS KURTOSIS
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND SYMBOL_NAME = 'A'
```

## skewness of trade price for symbol DEMO_L1::A on 1 December 2003

Example code

```
SELECT
 standardized_moment(INPUT_FIELD_NAME=PRICE, DEGREE=3) AS SKEW
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND symbol_name = 'A'
```

## stddev of trade price for symbol DEMO_L1::A on 1 December 2003

Example code

```
SELECT
 stddev(PRICE) S
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 00:00'
 and end_time='2003-12-02 00:00'
 and symbol_name = 'A'
```

## rank top 10 trades by size for each symbol in DEMO_L1 db for December 1st 2003 no ties

Example code

```
SELECT *
FROM
 (
 SELECT
 trd.*,
 ROW_NUMBER() OVER(PARTITION BY SYMBOL_NAME ORDER BY SIZE DESC) R
 FROM
 DEMO_L1.TRD trd
 WHERE
 start_time= '2003-12-01 00:00'
 AND end_time='2003-12-02 00:00'
 AND symbol_name like '%'
 )
WHERE R <= 10
```

## get trades outside bid-ask spread for all symbols starting with A from DEM_L1 database for Dec 1 2003

Example code

```
SELECT
 t.TIMESTAMP,
 t.SYMBOL_NAME,
 t.PRICE AS TRADE_PRICE,
 q.BID_PRICE,
 q.ASK_PRICE
FROM
 DEMO_L1.TRD t
JOIN
 DEMO_L1.QTE q on q.SYMBOL_NAME = t.SYMBOL_NAME
 AND SAMETIME_AS_EXISTING(t.TIMESTAMP, q.TIMESTAMP, 0) = TRUE
 AND (t.PRICE < q.BID_PRICE OR t.PRICE > q.ASK_PRICE)
WHERE
 t.SYMBOL_NAME LIKE �A%�
 AND q.SYMBOL_NAME LIKE �A%�
 AND START_TIME = �2003-12-01 9:30 EST5EDT�
 AND END_TIME = �2003-12-01 16:00 EST5EDT�
```

## trades with prevailing price 1 day before 2024-01-03 08:22:51.848 UTC for LSE::VOD

Example code

```
SELECT *
FROM
 LSE.TRD t
WHERE
 SYMBOL_NAME='VOD'
 AND TIMESTAMP = '2024-01-03 08:22:51.848 UTC'
 AND t.init_lookback = 86400
```

## twap price by minute for symbol DEMO_L1::A on 1 December 2003 from 14:00 to 14:05 EST5EDT

Example code

```
SELECT
 tw_avg(PRICE) TWAP
FROM
 DEMO_L1.TRD
WHERE
 start_time= '2003-12-01 14:00 EST5EDT'
 and end_time='2003-12-01 14:05 EST5EDT'
 and symbol_name = 'A'
GROUP BY
 time_bucket(1m)
```
