# Phantom liquidity warnings and walls in OneTick SQL

**What it does:** SQL version of the phantom-liquidity warnings. The per-order episodes come from the graph query `PHANTOM_LIQUIDITY.otq::Episodes` through `OTQ_FILES`; the warning rule, wall grouping and alert level are done with SQL window functions. A second query rolls the warnings up to one row per wall.
**Data:** `NASDAQ::GOOGL` (set in the SQL), tick types `PRL_FULL` and `TRD` (through Episodes), `$DAY` = 2026-11-04, 09:30 to 16:00 (EST5EDT).
**Key EPs:** none directly (`TYPE = SQL` sections); the source graph uses the EPs in [31_phantom_liquidity_screen.md](31_phantom_liquidity_screen.md).
**File:** [otq/PHANTOM_LIQUIDITY_SQL.otq](otq/PHANTOM_LIQUIDITY_SQL.otq)

## Graph
No graph; two SQL sections. Data flow:
```
Warnings:
OTQ_FILES."PHANTOM_LIQUIDITY.otq::Episodes" (param_assign ...) ──► e: rule filter + LAG per (SYM, SIDE)
    ──► x: NEW_WALL flag ──► n: WALL_NO = running SUM(NEW_WALL) ──► w: WALL_SEQ, WALL_SHARES, WALL_SEC ──► s: ALERT_LEVEL

Walls:
OTQ_FILES."PHANTOM_LIQUIDITY_SQL.otq::Warnings" ──► GROUP BY SYM, SIDE, WALL_NO ──► HAVING COUNT(*) >= $MIN_ORDERS ──► ORDER BY SHARES DESC
```

## How it works
1. **Level e (innermost)**: reads `Episodes` for `symbol_name = 'NASDAQ::GOOGL'` and the session of `$DAY`; `param_assign('NAME','$NAME') = 1` passes `MIN_SIZE`, `MAX_EXEC_RATIO`, `NEAR_BPS`, `DEPTH_LEVELS`, `AFTER_SEC` to the graph. Rule: `NEAR_TOUCH = 1`, `MAX_DEPTH_SHARE >= $MIN_DEPTH_SHARE`, `LIFE_SEC <= $MAX_LIFE_SEC`, and outside the first `$SKIP_OPEN_MIN` / last `$SKIP_CLOSE_MIN` minutes (`HOUR(TIMESTAMP,'America/New_York')*60 + MINUTE(...)`). `LAG(...) OVER (PARTITION BY SYMBOL_NAME, e.SIDE ORDER BY TIMESTAMP)` gives the previous warning's price, size and time gap; `SYMBOL_NAME` is carried up as `SYM`.
2. **Level x**: `NEW_WALL` = 0 when the previous warning on the side is within `$WALL_GAP_SEC` s, `$WALL_BPS` bps and `$WALL_SIZE_TOL` size, else 1.
3. **Level n**: `WALL_NO` = running `SUM(NEW_WALL)` per symbol and side.
4. **Level w**: `ROW_NUMBER()` = `WALL_SEQ`, running `SUM(MAX_SIZE)` = `WALL_SHARES`, seconds since the wall's first cancel = `WALL_SEC`.
5. **Level s (outer)**: `ALERT_LEVEL` = ESCALATE when `WALL_SEQ >= $ESCALATE_COUNT`, WARN_OPP when `OPP_AGGR_VOL_LIFE > 0`, else WARN. Note this is wall-based, unlike the time-window count in the graph's Warnings section.
6. **Walls**: reads this file's `Warnings` query and aggregates per wall: order count, shares, first/last cancel time and price (`FIRST_TIME`, `LAST_TIME`, `FIRST`, `LAST`), max opposite-aggressor volume, traded-through flag, largest move after.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/PHANTOM_LIQUIDITY_SQL.otq::Warnings" -s 20261104093000 -e 20261104160000 -timezone America/New_York -readable_time true -otq_params DAY=2026-11-04
tickdb_query -context <CONTEXT> -otq_file "otq/PHANTOM_LIQUIDITY_SQL.otq::Walls" -s 20261104093000 -e 20261104160000 -timezone America/New_York -readable_time true -otq_params DAY=2026-11-04,MIN_ORDERS=2
```
The time range used is the one in the SQL (`start_time` / `end_time` built from `$DAY`).

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Day: `DAY=2026-11-05`.
- Symbol: edit `symbol_name = 'NASDAQ::GOOGL'` in the Warnings SQL (and in Walls).
- Only multi-order walls: `MIN_ORDERS=2`.
- Rule thresholds: the `PARAMETER` lines of the Warnings section.

## Gotchas
- `OTQ_FILES."PHANTOM_LIQUIDITY.otq::Episodes"` is a relative name, resolved against the `OTQ_FILE_PATH` setting in your OneTick configuration. Add the `otq` folder to `OTQ_FILE_PATH`, or put a full path there.
- `-- comments` break the SQL when the lines are continued with `\` (the text becomes one line). Put notes in `COMMENT`.
- Nested window-function levels with `SELECT x.*` fail with a duplicate-field error; list the columns at every level.
- `SYMBOL_NAME` exists only at the level that reads `OTQ_FILES`; carry it up as a column (`SYM`) and partition by it, because output of several symbols is merged into one stream.
- Order-book reconstruction has no SQL form, which is why the episodes come from the graph query.
