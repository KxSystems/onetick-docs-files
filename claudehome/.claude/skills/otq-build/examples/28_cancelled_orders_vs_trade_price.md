# Cancelled orders versus trade price and best bid/ask

**What it does:** One row per cancelled order: its side, size, price and life time, with the last trade price and the best bid/ask both when the order was created and when it was cancelled.
**Data:** `NASDAQ::TSM` (parameter `$SYMBOL`), tick types `TRD` and `PRL_FULL`, 2026-10-15 09:30 to 16:00 (America/New_York).
**Key EPs:** [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [WHERE_CLAUSE](../../../../kb/ep/ep_docs/WHERE_CLAUSE.md), [OB_SUMMARY](../../../../kb/ep/ep_docs/OB_SUMMARY.md), [TABLE](../../../../kb/ep/ep_docs/TABLE.md), [MERGE](../../../../kb/ep/ep_docs/MERGE.md), [PER_TICK_SCRIPT](../../../../kb/ep/ep_docs/PER_TICK_SCRIPT.md)
**File:** [otq/CancelTradePrice.otq](otq/CancelTradePrice.otq)

## Graph
```
TRD      ──► PASSTHROUGH(PRICE,SIZE) ──► ADD_FIELDS(UPDATE_TYPE='T') ──► TABLE ──┐
PRL_FULL ──► WHERE_CLAUSE(UPDATE_TYPE A/D/F) ──IF──────────────────► TABLE ──┼► MERGE
PRL_FULL ──► OB_SUMMARY(running, 1 level) ──► ADD_FIELDS(UPDATE_TYPE='Q') ──► TABLE ──┘
    ──► PER_TICK_SCRIPT(track orders) ──► WHERE_CLAUSE(cancel, found, size) ──IF──► PER_TICK_SCRIPT(SIDE, LIFE_MS, ...) ──► PASSTHROUGH(FIELDS=...) ──► ROOT
```
Graph section: `CancelTradePrice`.

## How it works
1. **Trades (NODE_1, NODE_2)**: `PRICE, SIZE` from `TRD`, tagged `UPDATE_TYPE = 'T'`.
2. **Order events (NODE_3)**: `PRL_FULL` with `UPDATE_TYPE` A (created), D (cancelled) or F (fully filled).
3. **Best bid/ask (NODE_10, NODE_11)**: `OB_SUMMARY(IS_RUNNING_AGGR=true, MAX_LEVELS=1)` outputs `BEST_BID_PRICE` / `BEST_ASK_PRICE` after every book update; tagged `UPDATE_TYPE = 'Q'`.
4. **NODE_4, NODE_5, NODE_12 `TABLE`**: the same field list on all three branches (missing fields get defaults), so they can be merged.
5. **NODE_6 `MERGE`**: one stream in time order.
6. **NODE_7 `PER_TICK_SCRIPT`**:
   - `static` variables keep the last trade price and the last best bid/ask.
   - `static TICK_SET_UNORDERED LOCAL::ORDERS("LATEST_TICK", 500000, "ORIGINAL_ORDER_ID")` holds open orders keyed by `ORIGINAL_ORDER_ID`.
   - On A: fills `TRADE_PRICE_AT_CREATE`, `CREATED_MS`, `BID/ASK_AT_CREATE` and inserts the output tick into the set.
   - On F: removes the order.
   - On D: looks the order up; if found, sets `FOUND = 1`, copies the creation values, adds the values at the cancel, removes the order.
7. **NODE_8 `WHERE_CLAUSE`**: cancels whose creation was seen (`FOUND = 1`) with `OLD_SIZE >= $MIN_SIZE`.
8. **NODE_9 `PER_TICK_SCRIPT`**: `SIDE` (`BUY_SELL_FLAG` 0 = BID, 1 = ASK), `CANCEL_SIZE = OLD_SIZE` (SIZE is 0 on a delete), `LIFE_MS`, `TRADE_PRICE_CHANGE`.
9. **ROOT `PASSTHROUGH(FIELDS=...)`** keeps the result fields.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/CancelTradePrice.otq::CancelTradePrice" -s 20261015093000 -e 20261015160000 -timezone America/New_York -readable_time true -otq_params SYMBOL=NASDAQ::TSM,MIN_SIZE=1
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Symbol: `SYMBOL=NASDAQ::AAPL`.
- Only large cancels: `MIN_SIZE=1000`.
- Shorter test runs: narrow `-s` / `-e`; order-level data is large.
- The set capacity (500000) bounds how many open orders are tracked; raise it for very active symbols.

## Gotchas
- Orders created before the query start are not in the set, so their cancels are skipped. Start the query early enough.
- On a delete, the cancelled quantity is in `OLD_SIZE`; `SIZE` is 0.
- Check the side convention of your book data; here `BUY_SELL_FLAG` 0 = bid.
