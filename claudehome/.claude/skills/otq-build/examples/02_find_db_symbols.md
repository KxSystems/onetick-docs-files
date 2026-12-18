# List the symbols in a database

**What it does:** Returns every symbol stored in the `DEMO_L1` database, one tick per symbol.
**Data:** `DEMO_L1::` (database name only, no symbol), 2003-12-01 00:00 to 2003-12-02 00:00 EST5EDT.
**Key EPs:** [`FIND_DB_SYMBOLS`](../../../../kb/ep/ep_docs/FIND_DB_SYMBOLS.md)
**File:** [otq/FIND_DB_SYMBOLS.otq](otq/FIND_DB_SYMBOLS.otq)

## Graph
```
FIND_DB_SYMBOLS(PATTERN="%") ──► output
```

## How it works
1. `ROOT = FIND_DB_SYMBOLS(PATTERN="%")`. The EP has no input and must be an input node. It takes the database name from the query symbol, so `SECURITY = DEMO_L1:: 0` (empty symbol part) means "scan DEMO_L1".
   - `PATTERN="%"` matches every symbol. `%` matches any number of characters, `_` matches one character.
   - Output field `SYMBOL_NAME` holds `DB::SYMBOL` because `PREPEND_DB_NAME` defaults to `true`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/FIND_DB_SYMBOLS.otq::Graph_1" -s 20031201000000 -e 20031202000000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Change `SECURITY` to `<YOUR_DB>:: 0` to list another database.
- Narrow the list with a pattern, e.g. `PATTERN="IBM%"`, or `PATTERN="%B"` for symbols ending in B.
- Set `TICK_TYPE=TRD` to return only symbols that have trades.
- Set `PREPEND_DB_NAME=false` to get bare symbol names.
- To run another query over the symbols found, see [10_two_stage_bound_unbound_symbols.md](10_two_stage_bound_unbound_symbols.md).

## Gotchas
- Every output tick has the query start time as its timestamp.
- The EP reads symbol lists from the archives in the query range; a database that covers more than one day can return symbols that have no data on the day you asked for.
