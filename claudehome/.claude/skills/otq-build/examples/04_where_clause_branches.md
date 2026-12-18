# Filter one stream and merge it with another

**What it does:** Keeps only trades with `SIZE > 100` (the IF branch of `WHERE_CLAUSE`) and merges them with all quotes of the same symbol into one time-ordered stream.
**Data:** `DEMO_L1::A`, tick types `TRD` and `QTE`, 2003-12-01 09:30 to 18:00 EST5EDT.
**Key EPs:** [`PASSTHROUGH`](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [`WHERE_CLAUSE`](../../../../kb/ep/ep_docs/WHERE_CLAUSE.md), [`MERGE`](../../../../kb/ep/ep_docs/MERGE.md)
**File:** [otq/WHERE_CLAUSE_BRANCHES.otq](otq/WHERE_CLAUSE_BRANCHES.otq)

## Graph
```
TRD ──► NODE_2 PASSTHROUGH(FIELDS="PRICE,SIZE") ──► NODE_5 WHERE_CLAUSE(SIZE>100) ──IF──┐
QTE ──► NODE_3 PASSTHROUGH ──────────────────────────────────────────────────────────────┴──► ROOT MERGE
```

## How it works
1. `NODE_2 = PASSTHROUGH(FIELDS="PRICE,SIZE")`, tick type `TRD`: reads trades and keeps only `PRICE` and `SIZE`.
2. `NODE_5 = WHERE_CLAUSE(WHERE="SIZE>100")`: a filter EP has two outputs. `IF` carries ticks that match the condition, `ELSE` carries the rest.
3. `NODE_3 = PASSTHROUGH`, tick type `QTE`: reads all quote fields, unfiltered.
4. `ROOT = MERGE` with `ROOT_SOURCE = NODE_5..IF NODE_3`: the `..IF` suffix picks the matching branch of `NODE_5`. MERGE orders both inputs by timestamp and adds `SYMBOL_NAME` and `TICK_TYPE` so you can tell trades from quotes.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/WHERE_CLAUSE_BRANCHES.otq::Graph_1" -s 20031201093000 -e 20031201180000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Change `NODE_5..IF` to `NODE_5..ELSE` to keep the trades that fail the condition (`SIZE <= 100`).
- Use both branches: wire `NODE_5..IF` and `NODE_5..ELSE` to different nodes, e.g. two different aggregations.
- Any logical expression works in `WHERE`, e.g. `PRICE*SIZE >= 500000 AND EXCHANGE != 'N'`.
- Add `STABILIZE_SCHEMA=true` to `MERGE` if a consumer needs one fixed set of columns.

## Gotchas
- A `*_SOURCE` that reads from a `WHERE_CLAUSE` node names the branch: `NODE_5..IF` or `NODE_5..ELSE`. Single-output EPs such as `PASSTHROUGH` take no suffix.
