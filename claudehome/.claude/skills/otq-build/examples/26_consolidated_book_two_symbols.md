# Consolidated order book over two bound symbols

**What it does:** Feeds the order-book data of two symbols into one `OB_SNAPSHOT`, so the output is a single book with the top `$LEVEL` price levels, every `$BUCKET_INTERVAL` seconds.
**Data:** `NYMEX::CL\M26` and `NYMEX::CL\N26` (parameters `$DB1::$SN1`, `$DB2::$SN2`), tick type `PRL_FULL`, 2026-04-23 18:00 to 18:10 (America/New_York).
**Key EPs:** [OB_SNAPSHOT](../../../../kb/ep/ep_docs/OB_SNAPSHOT.md)
**File:** [otq/OIL_CONSOLIDATED_BOOK_L2.otq](otq/OIL_CONSOLIDATED_BOOK_L2.otq)

## Graph
```
$DB1::$SN1 PRL_FULL ──┐
$DB2::$SN2 PRL_FULL ──┴► OB_SNAPSHOT(BUCKET_INTERVAL=$BUCKET_INTERVAL, MAX_LEVELS=$LEVEL, SHOW_ONLY_CHANGES=true) ──► ROOT
```
Graph section: `Graph_1`.

## How it works
1. **`ROOT_BIND_SECURITY`** (two lines) binds both symbols to the ROOT node. Bound symbols are merged into one input stream for that node, and the query runs once, not once per symbol. With `SECURITY` (unbound) lines instead, the graph would be cloned per symbol and you would get two separate books.
2. **ROOT `OB_SNAPSHOT`** on `PRL_FULL`:
   - `BUCKET_INTERVAL="$BUCKET_INTERVAL"` (default 60): one snapshot per bucket.
   - `MAX_LEVELS="$LEVEL"` (default 2): top levels per side.
   - `SHOW_ONLY_CHANGES=true`: only changed levels; a removed level has `SIZE` 0 and `LEVEL` 0.
3. `PARAMETER` lines give defaults for `BUCKET_INTERVAL`, `LEVEL`, `DB1`, `DB2`, `SN1`, `SN2`.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/OIL_CONSOLIDATED_BOOK_L2.otq::Graph_1" -s 20260423180000 -e 20260423181000 -timezone America/New_York -readable_time true -otq_params BUCKET_INTERVAL=60,LEVEL=2
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- The usual case is the same instrument from two venues or feeds: set `DB1`/`DB2` to the two databases and `SN1`/`SN2` to the symbol in each. The defaults use two different contract months, so their prices sit in one book together.
- More levels or a faster snapshot: `-otq_params LEVEL=5,BUCKET_INTERVAL=10`.
- More legs: add another `ROOT_BIND_SECURITY` line and parameter pair.
- To tell the legs apart in the output, see `IDENTIFY_SOURCE` in the OB_SNAPSHOT doc (input ticks need a `SOURCE` field).

## Gotchas
- Do not add `SHOW_FULL_DETAIL=true` here: with several bound symbols it fails with `Attribute SOURCE must be present`.
- Symbols contain a backslash (`CL\M26`); quote the `-otq_params` value in your shell if you pass them on the command line.
