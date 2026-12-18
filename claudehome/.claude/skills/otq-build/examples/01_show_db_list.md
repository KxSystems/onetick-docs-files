# List the databases you can query

**What it does:** Returns one tick per database visible to the process that runs the query, with its symbology and time range.
**Data:** `LOCAL::` (no market data is read), 2003-12-01 00:00 to 2003-12-02 00:00 EST5EDT. The time range does not change the result.
**Key EPs:** [`SHOW_DB_LIST`](../../../../kb/ep/ep_docs/SHOW_DB_LIST.md)
**File:** [otq/SHOW_DB_LIST.otq](otq/SHOW_DB_LIST.otq)

## Graph
```
SHOW_DB_LIST ──► output
```

## How it works
1. `ROOT = SHOW_DB_LIST` with no parameters. The EP has no input, so it must be the only (or first) node. `SECURITY = LOCAL:: 0` runs it once against the `LOCAL` pseudo-database; no symbol is needed.
   - `CEP_ONLY` (default `false`) would restrict the list to CEP databases.
   - `SHOW_DESCRIPTION` (default `false`) would add a `DESCRIPTION` field.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/SHOW_DB_LIST.otq::show_db_list_query" -s 20031201000000 -e 20031202000000 -timezone EST5EDT -readable_time true -separator ,
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Add `SHOW_DESCRIPTION=true` to see each database's description.
- Add `CEP_ONLY=true` to list only real-time (CEP) databases.
- Feed the output into `WHERE_CLAUSE(WHERE="DATABASE_NAME LIKE 'DEMO%'")` to filter by name.

## Gotchas
- `START_TIME` / `END_TIME` are milliseconds since 1970-01-01 UTC.
- Without `-timezone`, `-readable_time true` prints timestamps in the local time zone of the machine running `tickdb_query`.
- `-s` / `-e` take the form `YYYYMMDDHHMMSS`; a value such as `"2003-12-01 09:30:00"` is rejected.
