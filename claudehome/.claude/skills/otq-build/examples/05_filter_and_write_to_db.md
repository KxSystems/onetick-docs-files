# Filter trades and write them to a database

**What it does:** Splits the trades of one symbol by size and writes the trades with `SIZE <= 1000` into database `MYDB` as the archive for 2003-12-01.
**Data:** `DEMO_L1::AA`, tick type `TRD`, 2003-12-01 00:00 to 16:00 EST5EDT. Writes to `MYDB`.
**Key EPs:** [`PASSTHROUGH`](../../../../kb/ep/ep_docs/PASSTHROUGH.md), [`WHERE_CLAUSE`](../../../../kb/ep/ep_docs/WHERE_CLAUSE.md), [`WRITE_TO_ONETICK_DB`](../../../../kb/ep/ep_docs/WRITE_TO_ONETICK_DB.md)
**File:** [otq/FILTER_AND_WRITE_TO_DB.otq](otq/FILTER_AND_WRITE_TO_DB.otq)

## Graph
```
TRD ──► NODE_3 PASSTHROUGH ──► NODE_1 WHERE_CLAUSE(SIZE>1000) ──ELSE──► ROOT WRITE_TO_ONETICK_DB(MYDB, 20031201)
```

## How it works
1. `NODE_3 = PASSTHROUGH`, tick type `TRD`: reads all trade fields.
2. `NODE_1 = WHERE_CLAUSE(WHERE="SIZE>1000")`: splits trades into `IF` (`SIZE > 1000`) and `ELSE` (`SIZE <= 1000`).
3. `ROOT = WRITE_TO_ONETICK_DB(DATABASE=MYDB,DATE=20031201)` with `ROOT_SOURCE = NODE_1..ELSE`: writes the small trades.
   - `DATE` is set, so an archive is created for that day. Ticks outside the day are ignored (`OUT_OF_RANGE_TICK_ACTION` default `IGNORE`).
   - `APPEND_MODE` defaults to `false`.
   - The symbol name and tick type come from the query (`AA`, `TRD`).
   - `PROPAGATE_TICKS` defaults to `true`, so the written ticks also appear in the query output.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/FILTER_AND_WRITE_TO_DB.otq::Graph_1" -s 20031201000000 -e 20031201160000 -timezone EST5EDT -readable_time true -separator ,
```
This query writes data. Point `DATABASE` at a test database before you run it.

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Use `NODE_1..IF` instead of `..ELSE` to write the large trades.
- Change `DATABASE` and `DATE` to your target database and day; `DATE` must match the day of the query range.
- Set `APPEND_MODE=true` to add ticks to an existing archive instead of creating a new one.
- Leave `DATE` out to write to an accelerator or memory database instead of an archive.

## Gotchas
- `MYDB` must exist in your OneTick configuration and you need write access to it. That is set on the server, not in the `.otq` file.
