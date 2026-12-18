# Trade with exact-time quotes, falling back to the prevailing quote

**What it does:** For each trade, uses the quotes with exactly the same timestamp when there are any; otherwise uses the prevailing quote (latest quote at or before the trade). A `MATCH_TYPE` field says which rule supplied the row.
**Data:** `DEMO_L1::AAPL`, tick types `TRD` and `QTE`, 2003-12-01 09:30 to 10:00 EST5EDT.
**Key EPs:** [`PASSTHROUGH`](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [`JOIN`](../../../../kb/ep/ep_docs/JOIN.md), [`TRD_QUOTE_JOIN`](../../../../kb/ep/ep_docs/TRD_QUOTE_JOIN.md), [`ADD_FIELD`](../../../../kb/ep/ep_docs/ADD_FIELD.md), [`COALESCE`](../../../../kb/ep/ep_docs/COALESCE.md)
**File:** [otq/TRD_QTE_PREVAILING_PREFER_EXACT.otq](otq/TRD_QTE_PREVAILING_PREFER_EXACT.otq)

## Graph
```
TRD ──► NODE_1 PASSTHROUGH (name TRD) ─┬─► NODE_3 JOIN(TRD.TIMESTAMP = QTE.TIMESTAMP) ──► NODE_4 ADD_FIELD(MATCH_TYPE="EXACT") (name EXACT) ──────────┐
QTE ──► NODE_2 PASSTHROUGH (name QTE) ─┴─► NODE_5 TRD_QUOTE_JOIN(GO_BACK_TO_FIRST_QUOTE=3600) ──► NODE_6 ADD_FIELD(MATCH_TYPE="PREVAILING") (name PREVAILING) ──┴──► ROOT COALESCE(PRIORITY_ORDER="EXACT,PREVAILING")
```
Both readers feed both joins.

## How it works
1. `NODE_1 = PASSTHROUGH` (`TRD`, name `TRD`) and `NODE_2 = PASSTHROUGH` (`QTE`, name `QTE`). JOIN needs named inputs, and TRD_QUOTE_JOIN needs the quote input to be named `QTE`.
2. `NODE_3 = JOIN(JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP",JOIN_TYPE=INNER,LEFT_SOURCE=TRD)`: EXACT branch, as in [12_trd_qte_exact_time_join.md](12_trd_qte_exact_time_join.md).
3. `NODE_4 = ADD_FIELD(FIELD=MATCH_TYPE,VALUE="\"EXACT\"")`, node name `EXACT`.
4. `NODE_5 = TRD_QUOTE_JOIN(GO_BACK_TO_FIRST_QUOTE=3600)`: PREVAILING branch. Appends the prevailing quote to every trade. `GO_BACK_TO_FIRST_QUOTE=3600` sets how far back (in seconds) to look for a quote when the first trade comes before the first quote. `QUOTE_DELAY` is not set.
5. `NODE_6 = ADD_FIELD(FIELD=MATCH_TYPE,VALUE="\"PREVAILING\"")`, node name `PREVAILING`.
6. `ROOT = COALESCE(PRIORITY_ORDER="EXACT,PREVAILING")`: COALESCE treats ticks from several inputs with the same time as the same tick and passes them only from the input with the highest priority. So at a trade time with EXACT rows, the PREVAILING rows are dropped; at other times the PREVAILING row is kept.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/TRD_QTE_PREVAILING_PREFER_EXACT.otq::PREVAILING_QUOTE_PREFER_EXACT" -s 20031201093000 -e 20031201100000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Change `SECURITY` for another symbol, and widen `GO_BACK_TO_FIRST_QUOTE` if quotes can be sparse.
- Set `QUOTE_DELAY` (seconds) on `TRD_QUOTE_JOIN` to require quotes to be older than the trade by that amount.
- Use `MAX_SOURCE_DELAY` on `COALESCE` to treat ticks a little apart in time as the same tick.

## Gotchas
- The EXACT branch outputs one row per same-timestamp quote, so a trade can appear several times. This query does not give exactly one row per trade.
- The two branches output different field sets (the PREVAILING rows have no `TRD.TIMESTAMP`), so the columns change between rows.
- COALESCE adds `SOURCE` and `SYMBOL_NAME` fields; do not add a `SOURCE` field after it.
