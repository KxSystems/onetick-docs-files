# Trade-quote as-of join in OneTick SQL

**What it does:** For each trade of one symbol, attaches the latest quote at or before the trade time from another symbol, written as a OneTick SQL query.
**Data:** `DEMO_L1::A` trades (`TRD`) and `DEMO_L1::AA` quotes (`QTE`), 2003-12-01 09:30 to 16:00 EST5EDT.
**Key EPs:** [`JOIN`](../../../../kb/ep/ep_docs/JOIN.md) (the SQL join with `SAMETIME_AS_EXISTING` uses the same time-restriction function)
**File:** [otq/JOIN_A_TRD_AA_QTE.otq](otq/JOIN_A_TRD_AA_QTE.otq)

## Graph
This is a `TYPE = SQL` section, not a graph. Logical flow:
```
DEMO_L1..TRD (SYMBOL_NAME='A')  ──┐
DEMO_L1..QTE (SYMBOL_NAME='AA') ──┴──► join on SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 0) ──► SELECT columns
```

## How it works
1. `FROM DEMO_L1..TRD AS TRD, DEMO_L1..QTE AS QTE`: two inputs, the trade and quote tables of `DEMO_L1`.
2. `TRD.SYMBOL_NAME = 'A' AND QTE.SYMBOL_NAME = 'AA'`: picks the symbol for each side.
3. `start_time = '2003-12-01 9:30 EST5EDT' AND end_time = '2003-12-01 16:00 EST5EDT'`: the query range is set inside the SQL.
4. `SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 0) = TRUE`: matches each trade with the latest quote that arrived at least 0 ms before it, i.e. the prevailing quote at the trade time.
5. `SELECT`: trade time, `PRICE`, `SIZE`, `EXCHANGE` (renamed `TRADE_*`) and the quote's `BID_PRICE`, `ASK_PRICE`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/JOIN_A_TRD_AA_QTE.otq::Query" -timezone EST5EDT -readable_time true -separator ,
```
The time range comes from the SQL `WHERE` clause.

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Use the same symbol on both sides (`'AA'` and `'AA'`) for the usual trade-with-own-quote join.
- A positive delay, e.g. `SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 15)`, uses only quotes at least 15 ms older than the trade.
- Add more quote columns, e.g. `QTE.BID_SIZE, QTE.ASK_SIZE`.
- In a graph query, the same join is `JOIN(JOIN_CRITERIA="SAMETIME_AS_EXISTING(TRD.TIMESTAMP,QTE.TIMESTAMP,0)")` with input nodes named `TRD` and `QTE`, or the `TRD_QUOTE_JOIN` EP (see [13_prevailing_quote_prefer_exact.md](13_prevailing_quote_prefer_exact.md)).

## Gotchas
- Do not put `-- comments` inside the SQL text: the lines are joined with `\`, so a comment hides the rest of the statement. Put notes in `COMMENT`.
- `SAMETIME_AS_EXISTING` returns one quote per trade (the latest). For all quotes with exactly the same timestamp, see [12_trd_qte_exact_time_join.md](12_trd_qte_exact_time_join.md).
