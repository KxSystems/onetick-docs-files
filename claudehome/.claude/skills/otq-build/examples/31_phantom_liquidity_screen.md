# Phantom liquidity (spoofing) screen on an order-level book

**What it does:** Follows every order on the NASDAQ order-level book and reports large orders that were shown, barely executed and then cancelled, with book and trade context. Four graphs: per-order episodes (history), totals per side and participant, a real-time warning rule, and the warning plus a 5-second look-ahead confirmation.
**Data:** `NASDAQ::MU`, `NASDAQ::AMZN`, tick types `PRL_FULL` and `TRD`, 2026-11-04 09:30 to 16:00 (America/New_York).
**Key EPs:** [OB_SUMMARY](../../../../kb/ep/ep_docs/OB_SUMMARY.md), [OB_SNAPSHOT_FLAT](../../../../kb/ep/ep_docs/OB_SNAPSHOT_FLAT.md), [JOIN_BY_TIME](../../../../kb/ep/ep_docs/JOIN_BY_TIME.md), [JOIN_WITH_AGGREGATED_WINDOW](../../../../kb/ep/ep_docs/JOIN_WITH_AGGREGATED_WINDOW.md), [COMPUTE](../../../../kb/ep/ep_docs/COMPUTE.md), [PER_TICK_SCRIPT](../../../../kb/ep/ep_docs/PER_TICK_SCRIPT.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [WHERE_CLAUSE](../../../../kb/ep/ep_docs/WHERE_CLAUSE.md)
**File:** [otq/PHANTOM_LIQUIDITY.otq](otq/PHANTOM_LIQUIDITY.otq)

## Graph
All four sections share the core stages 1–5 (nodes are repeated in each section).
```
Core (all sections):
PRL_FULL ──► ADD_FIELDS(helpers) [EVENTS] ──┬► OB_SUMMARY(running, $DEPTH_LEVELS) [BOOK] ──┐
                                            ├► OB_SNAPSHOT_FLAT(running, 1 level) [TOB] ───┤
                                            └──────────────────────────────────────────────┴► JOIN_BY_TIME(leader EVENTS) [EVB] ──┐
TRD ──► WHERE_CLAUSE(SIZE>0) [TRD] ──IF──► ADD_FIELDS(BUY/SELL aggressor vol) [TRD_SPLIT] ──────────────────────────────────────┴► JWAW(cumulative volumes)
    ──► ADD_FIELDS(DIST_BPS, DEPTH_SHARE, book before) ──► COMPUTE(running, GROUP_BY=ORIGINAL_ORDER_ID) ──► WHERE_CLAUSE(cancelled, large, unexecuted) ──IF──► ADD_FIELDS(episode measures) [EPIS]

Episodes:          EPIS ──► JWAW(trades in next $AFTER_SEC s, look-ahead) ──► ADD_FIELDS(TRADED_THROUGH_AFTER, MOVE_AFTER_BPS) ──► PASSTHROUGH ──► ROOT
Summary:           EPIS ──► JWAW(look-ahead) ──► ADD_FIELDS ──► COMPUTE(GROUP_BY="SIDE,PART_ID") ──► PASSTHROUGH ──► ROOT
Warnings:          EPIS ──► WHERE_CLAUSE(rule) [WARN] ──► JWAW(warnings per side, $REPEAT_WINDOW_SEC) ──► ADD_FIELDS(ALERT_LEVEL) [ALERT] ──► PER_TICK_SCRIPT(walls) [WALL] ──► PASSTHROUGH ──► ROOT
WarningsConfirmed: ... Warnings up to WALL ──► JWAW(trades in next $AFTER_SEC s, look-ahead) ──► ADD_FIELDS(TRADED_THROUGH_AFTER, MOVE_AFTER_BPS) ──► PASSTHROUGH ──► ROOT
```
(JWAW = JOIN_WITH_AGGREGATED_WINDOW; names in brackets are node names.)

## How it works
1. **Order events (NODE_1 `EVENTS`)**: `PRL_FULL` with helper fields. `UPDATE_TYPE` A add, M replace, P partial fill, F fill, D cancel; `BUY_SELL_FLAG` 0 = bid. `EV_PRICE` / `EV_SIZE` / `EV_LEVEL` are the order's values (for D, the values before the cancel). Also `CXL_SIZE`, `MOVE_AWAY` (replace that moves the price away from the market), `SIZE_CUT`.
2. **Book after each event (NODE_2 `BOOK`, NODE_30 `TOB`, NODE_5 `EVB`)**: `OB_SUMMARY(IS_RUNNING_AGGR=true, MAX_LEVELS=$DEPTH_LEVELS)` gives best bid/ask and depth over the top levels; `OB_SNAPSHOT_FLAT(IS_RUNNING_AGGR=true, MAX_LEVELS=1)` gives top-of-book price and size. `JOIN_BY_TIME(LEADING_SOURCES=EVENTS, SAME_TIMESTAMP_JOIN_POLICY=EACH_FOR_LEADER_WITH_LATEST, ADD_SOURCE_PREFIX=false)` attaches the book after the event to every order event.
3. **Trade volume so far (NODE_3, NODE_4, NODE_6)**: Nasdaq trades split by `AGGRESSOR_SIDE`; a JWAW with default `BUCKET_INTERVAL` (from the start) adds cumulative total / buy / sell volume to every event. Differences between two events give the volume traded in between.
4. **Per-event measures (NODE_7)**: `DIST_BPS` from the opposite best price (0 = would trade), `DEPTH_SHARE` of the order in its side's top-`$DEPTH_LEVELS` depth (the cancelled size is added back, since the book is taken after the event), and the best bid/ask just before the event (`[-1]`).
5. **Order life (NODE_8 `COMPUTE`)**: `IS_RUNNING_AGGR=true, GROUP_BY=ORIGINAL_ORDER_ID, GROUP_END_CRITERIA="UPDATE_TYPE='D' OR UPDATE_TYPE='F'"`. `ORIGINAL_ORDER_ID` stays the same across replaces, so one group = one order chain. One output per event, so the tick at the cancel holds the order's whole history: max size, filled, first/last time, min and final distance, max depth share, volumes at start and end. `FIRST`/`LAST` of `EXCH_TIME` use `EXPECT_LARGE_INTS=true`.
6. **Episode filter (NODE_9, NODE_10 `EPIS`)**: at the cancel, `MAX_SIZE >= $MIN_SIZE` and `FILLED <= $MAX_EXEC_RATIO * MAX_SIZE`. Then `SIDE`, `EXEC_RATIO`, `LIFE_SEC`, `NOTIONAL`, `NEAR_TOUCH` (cancelled within `$NEAR_BPS` bps), `MKT_VOL_LIFE`, `OPP_AGGR_VOL_LIFE` (aggressor trades against the order's own side while it showed), `DISPLAY_X_TRADED`.
7. **Episodes / Summary look-ahead (NODE_11..NODE_13)**: JWAW with `BUCKET_INTERVAL="$AFTER_SEC"` and `PASS_SOURCE_DELAY_MSEC="-${AFTER_SEC}000"` collects Nasdaq trades in the `$AFTER_SEC` seconds after the cancel: `LO_AFTER`, `HI_AFTER`, `VOL_AFTER`, `TRADED_THROUGH_AFTER` (did trades reach the cancelled price), `MOVE_AFTER_BPS`. It is the last join, so it does not disturb the joins before it. **Summary** then totals per `SIDE` and `PART_ID`.
8. **Warnings rule (NODE_11 `WARN`)**: `NEAR_TOUCH = 1 AND MAX_DEPTH_SHARE >= $MIN_DEPTH_SHARE AND LIFE_SEC <= $MAX_LIFE_SEC`, on top of the episode filter. Nothing looks ahead: a row comes out at the cancel.
9. **Repetition (NODE_12, NODE_13, NODE_14 `ALERT`)**: a JWAW over the warnings themselves with `BUCKET_INTERVAL="$REPEAT_WINDOW_SEC"` counts earlier warnings per side; `ALERT_LEVEL` = ESCALATE when this is at least the `$ESCALATE_COUNT`-th on the side in the window, WARN_OPP when opposite-side aggressor trades happened while the order showed, else WARN.
10. **Walls (NODE_31 `WALL`)**: `PER_TICK_SCRIPT` with static per-side state (last time, price, size, wall id). A warning within `$WALL_GAP_SEC` s, `$WALL_BPS` bps and `$WALL_SIZE_TOL` size of the previous one on the same side joins its wall (cancel and re-add under a new order id). Outputs `WALL_ID`, `WALL_SEQ` (1 = new wall), `WALL_SHARES`, `WALL_SEC`. Looks back only.
11. **WarningsConfirmed (NODE_15..NODE_17)**: the Warnings output plus the same `$AFTER_SEC` look-ahead as Episodes, placed last; rows come out `$AFTER_SEC` s after the cancel.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/PHANTOM_LIQUIDITY.otq::Episodes" -s 20261104093000 -e 20261104160000 -timezone America/New_York -readable_time true -otq_params MIN_SIZE=1000,MAX_EXEC_RATIO=0.05,NEAR_BPS=5,DEPTH_LEVELS=5,AFTER_SEC=5
tickdb_query -context <CONTEXT> -otq_file "otq/PHANTOM_LIQUIDITY.otq::Summary" -s 20261104093000 -e 20261104160000 -timezone America/New_York -readable_time true
tickdb_query -context <CONTEXT> -otq_file "otq/PHANTOM_LIQUIDITY.otq::Warnings" -s 20261104093000 -e 20261104160000 -timezone America/New_York -readable_time true -otq_params MIN_DEPTH_SHARE=0.5,MAX_LIFE_SEC=2,ESCALATE_COUNT=3,REPEAT_WINDOW_SEC=600
tickdb_query -context <CONTEXT> -otq_file "otq/PHANTOM_LIQUIDITY.otq::WarningsConfirmed" -s 20261104093000 -e 20261104160000 -timezone America/New_York -readable_time true
```
Order-level data is large; try a one-hour interval first.

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Symbols: edit the `SECURITY = NASDAQ::<ticker> 0` lines in each section.
- Size and speed of the rule: `MIN_SIZE`, `MAX_LIFE_SEC`, `NEAR_BPS`, `MIN_DEPTH_SHARE`.
- Wall grouping: `WALL_GAP_SEC`, `WALL_BPS`, `WALL_SIZE_TOL`.
- A change to the core stages must be made in all four sections, since each repeats the nodes.

## Gotchas
- A warning is a lead to review, not proof of spoofing. Cancelling a large order is normal on its own.
- `JOIN_BY_TIME` drops the fields of a source whose first tick comes after the leader's first tick. That is why trade volume comes in through JWAW (its output fields exist from the start) and not through the JOIN_BY_TIME.
- `FIRST` / `LAST` of a nanosecond time field (`EXCH_TIME`) inside `COMPUTE` needs `EXPECT_LARGE_INTS=true`, otherwise the query fails.
- In NODE_13 of Warnings, `BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW` fails with a `map::at` error when both join inputs come from the same branch; the default is used and NODE_14 adds 1 for the current warning.
- The JWAW repetition count can miss earlier warnings with the same millisecond timestamp; the WALL script handles bursts better.
- Large orders on this feed often carry no `PART_ID`; an empty `PART_ID` in Summary is normal.
- For the SQL version of the warnings and walls, see [32_phantom_liquidity_sql.md](32_phantom_liquidity_sql.md).
