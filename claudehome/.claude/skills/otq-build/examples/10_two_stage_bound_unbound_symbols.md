# Two-stage query: find symbols, then query them (bound and unbound)

**What it does:** Stage 1 finds the `DEMO_L1` symbols that end in `B`. Stage 2 reads their quotes, once as one merged stream (bound) and once as a separate run per symbol (unbound).
**Data:** `DEMO_L1::` (stage 1), the symbols it returns (stage 2), tick type `QTE`, 2003-12-01 09:30 to 18:00 EST5EDT.
**Key EPs:** [`FIND_DB_SYMBOLS`](../../../../kb/ep/ep_docs/FIND_DB_SYMBOLS.md), [`MERGE`](../../../../kb/ep/ep_docs/MERGE.md)
**File:** [otq/TWO_STAGE_BOUND_UNBOUND_SYMBOLS.otq](otq/TWO_STAGE_BOUND_UNBOUND_SYMBOLS.otq)

## Graph
Three graphs in one file:
```
[FDB]      FIND_DB_SYMBOLS(PATTERN="%B") on DEMO_L1:: ──► SYMBOL_NAME list
[BOUND]    eval(THIS::FDB) symbols ──► ROOT MERGE (bound)   ──► one stream, all symbols
[UNBOUND]  eval(THIS::FDB) symbols ──► ROOT MERGE (unbound) ──► one result per symbol
```

## How it works
1. `[FDB]`: `ROOT = FIND_DB_SYMBOLS(PATTERN="%B")` with `SECURITY = DEMO_L1:: 0`. `%` matches any characters, so the pattern means "ends with B". Output field `SYMBOL_NAME` holds `DEMO_L1::<symbol>`.
2. `[BOUND]`: `ROOT = MERGE`, `ROOT_TICK_TYPE = QTE`, `ROOT_BIND_SECURITY = eval(THIS::FDB) 0`.
   - `eval(THIS::FDB)` runs the `[FDB]` graph of the same file and uses its `SYMBOL_NAME` values as the symbol list.
   - Bound to MERGE, the list gives one MERGE with one input per symbol: a single time-ordered stream.
3. `[UNBOUND]`: same MERGE, but the list is in `SECURITY = eval(THIS::FDB) 0`.
   - An unbound list clones the whole query once per symbol, and each copy runs on its own.
   - The `ROOT_BIND_SECURITY = eval(THIS::FDB) 0 No` line is the bind setting saved by the GUI in its "off" state; the active list is the `SECURITY` line.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/TWO_STAGE_BOUND_UNBOUND_SYMBOLS.otq::FDB" -s 20031201093000 -e 20031201180000 -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/TWO_STAGE_BOUND_UNBOUND_SYMBOLS.otq::BOUND" -s 20031201093000 -e 20031201180000 -timezone EST5EDT -readable_time true -separator ,
tickdb_query -context <CONTEXT> -otq_file "otq/TWO_STAGE_BOUND_UNBOUND_SYMBOLS.otq::UNBOUND" -s 20031201093000 -e 20031201180000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Change `PATTERN` in `[FDB]` (e.g. `"IBM%"`) or its `SECURITY` to another database.
- Any query can be stage 1, as long as it outputs a `SYMBOL_NAME` field.
- Replace `MERGE` in stage 2 with your own analysis; use the bound form when you need all symbols in one stream, the unbound form for independent per-symbol results.

## Gotchas
- Bound output is one stream interleaved by time across symbols. Unbound output comes as a separate block per symbol, not interleaved.
