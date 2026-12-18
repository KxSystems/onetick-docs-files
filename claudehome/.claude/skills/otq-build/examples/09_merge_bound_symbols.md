# Merge trades of two symbols into one stream

**What it does:** Reads the trades of two symbols and returns them as one stream ordered by time, with `SYMBOL_NAME` on each tick.
**Data:** `DEMO_L1::A` and `DEMO_L1::AA`, tick type `TRD`, 2003-12-01 15:00 to 15:02 America/New_York.
**Key EPs:** [`MERGE`](../../../../kb/ep/ep_docs/MERGE.md)
**File:** [otq/DEMO_L1_MERGE_BIND_A_AA.otq](otq/DEMO_L1_MERGE_BIND_A_AA.otq)

## Graph
```
DEMO_L1::A  TRD ──┐
DEMO_L1::AA TRD ──┴──► ROOT MERGE (bound symbol list)
```

## How it works
1. `ROOT = MERGE` with `ROOT_TICK_TYPE = TRD` and two `ROOT_BIND_SECURITY` lines (`DEMO_L1::A 0`, `DEMO_L1::AA 0`).
   - A bound symbol list on a node clones everything above that node once per symbol. MERGE is the top node, so it acts as if a `PASSTHROUGH` per symbol fed into it.
   - All symbols go into one MERGE, so the output is a single stream ordered by timestamp.
   - MERGE adds `SYMBOL_NAME` and `TICK_TYPE` (default `IDENTIFY_INPUT_TS=TRUE`) so you can tell the symbols apart.
   - There is no `SECURITY` line: when every leg is bound, there is no unbound symbol list.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/DEMO_L1_MERGE_BIND_A_AA.otq::Graph_1" -s 20031201150000 -e 20031201150200 -timezone America/New_York -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Add more `ROOT_BIND_SECURITY = DB::SYMBOL 0` lines for more symbols.
- Set `ROOT_TICK_TYPE = TRD+QTE` to merge trades and quotes.
- Add `ADD_SYMBOL_INDEX=TRUE` for a numeric symbol index, or `SEPARATE_DB_NAME=TRUE` to split `DB_NAME` from `SYMBOL_NAME`.
- To build the symbol list with a query instead of typing it, see [10_two_stage_bound_unbound_symbols.md](10_two_stage_bound_unbound_symbols.md).

## Gotchas
- Putting the symbols in `SECURITY` instead of `ROOT_BIND_SECURITY` makes them unbound: the query runs once per symbol and you get a separate result per symbol, not one merged stream.
