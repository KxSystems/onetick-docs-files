# Live alert for huge trades (simulated real time)

**What it does:** Real-time alert for huge buys and sells: a trade at least `$MULT` times the session's average trade size so far, after a warm-up, labelled BUY / SELL / UNKNOWN from the prevailing NBBO (or AUCTION for auction prints). Data comes in through two `CEP_SIMULATOR` nodes; nothing looks ahead.
**Data:** `US_COMP_REPLAY::TSM, QCOM, MU, ASML` (`$DB::<ticker>`), tick types `TRD` and `NBBO`, 2026-10-22 09:30 to 16:05 (America/New_York).
**Key EPs:** [CEP_SIMULATOR](../../../../kb/ep/ep_docs/CEP_SIMULATOR.md), [JOIN_WITH_AGGREGATED_WINDOW](../../../../kb/ep/ep_docs/JOIN_WITH_AGGREGATED_WINDOW.md), [WHERE_CLAUSE](../../../../kb/ep/ep_docs/WHERE_CLAUSE.md), [ADD_FIELDS](../../../../kb/ep/ep_docs/ADD_FIELDS.md), [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/HUGE_TRADES_CEP_SIM.otq](otq/HUGE_TRADES_CEP_SIM.otq)

## Graph
```
InnerTRD:   TRD  ──► PASSTHROUGH ──► PASSTHROUGH(PRICE,SIZE,COND,EXCHANGE,EXCH_TIME) ──► ROOT
InnerNBBO:  NBBO ──► PASSTHROUGH ──► PASSTHROUGH(BID_PRICE,ASK_PRICE) ──► ROOT

CEP_SIM:
CEP_SIMULATOR(THIS::InnerTRD) ──┬► WHERE_CLAUSE(avg trades, $AVG_EXCLUDE_COND) [DAY] ──IF──┐
                                └► WHERE_CLAUSE(candidates, $EXCLUDE_COND, $MIN_SIZE) [EV0] ──IF──┴► JWAW(AVG_SIZE, N_TRADES so far) [EV1] ──┐
CEP_SIMULATOR(THIS::InnerNBBO) ──► WHERE_CLAUSE(valid NBBO) ──IF──► ADD_FIELDS(MID) [NBBO] ────────────────────────────────────────────┴► JWAW(prevailing BID/ASK/MID)
    ──► WHERE_CLAUSE(huge after warm-up OR auction) ──IF──► ADD_FIELDS(SIDE, CATEGORY, SIZE_X_AVG, NOTIONAL, SPREAD_BPS) ──► ADD_FIELDS(SIGNAL) ──► PASSTHROUGH(FIELDS=...) ──► ROOT
```

## How it works
1. **Inner sections**: plain reads of `TRD` and `NBBO`, no state. CEP_SIMULATOR runs each once over [start, now] and then again for every new polling window, so any state inside them would restart each poll. They stay separate (see Gotchas).
2. **NODE_20 / NODE_21 `CEP_SIMULATOR`**: `OTQ_FILE_PATH="THIS::InnerTRD"` / `"THIS::InnerNBBO"`, `CEP_SIMULATION_INTERVAL="$SIM_INTERVAL"` (default 5 s). The inner unbound symbol is replaced by the outer symbol.
3. **NODE_1 `DAY`**: trades for the running average, continuous trading only (`$AVG_EXCLUDE_COND`, default `OQ6M59`: opening print, official open, closing print, official close, reopening, corrected close).
4. **NODE_2 `EV0`**: candidates, excluding only duplicate reports (`$EXCLUDE_COND`, default `QM9`: official open, official close, corrected close), so auction prints and QCT can alert; `SIZE >= $MIN_SIZE` is a speed-up.
5. **NODE_5 JWAW** (`AGGREGATION_SOURCE=DAY, PASS_SOURCE=EV0`, default `BUCKET_INTERVAL`, no delay): `AVG_SIZE` and `N_TRADES` from the start up to the trade. Causal, so it works live.
6. **NODE_3, NODE_4 `NBBO`**: valid quotes plus `MID`. **NODE_6 JWAW**: last `BID`, `ASK`, `MID` before the trade.
7. **NODE_7 `WHERE_CLAUSE`**: `(N_TRADES >= $MIN_TRADES AND SIZE >= $MULT * AVG_SIZE) OR` an auction print (COND contains O, 6 or 5). Auction prints always pass, because the opening cross comes before any average exists.
8. **NODE_8 `ADD_FIELDS`**: Lee-Ready `SIDE`, `CATEGORY` (OPEN_AUCTION / CLOSE_AUCTION / REOPEN / QCT / REGULAR), `SIZE_X_AVG`, `NOTIONAL`, `SPREAD_BPS`.
9. **NODE_9 `ADD_FIELDS`**: `SIGNAL` = AUCTION for auction prints, else BUY / SELL / UNKNOWN from `SIDE`.
10. **ROOT `PASSTHROUGH`**: alert fields.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/HUGE_TRADES_CEP_SIM.otq::CEP_SIM" -s 20261022093000 -e 20261022160500 -timezone America/New_York -readable_time true -running_query true -otq_params MULT=100,MIN_TRADES=500,MIN_SIZE=500,SIM_INTERVAL=5
```

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Symbols: edit the `SECURITY = $DB::<ticker> 0` lines in `[CEP_SIM]`; `DB` sets the database.
- Sensitivity: `MULT=50`, or a shorter warm-up with `MIN_TRADES=200`.
- Only regular-session trades: add `O65` to `EXCLUDE_COND` and drop the auction clause in NODE_7.
- Against a real-time feed, replace the two CEP_SIMULATOR nodes with direct `TRD` / `NBBO` reads and run with `-running_query true`.

## Gotchas
- Do not merge TRD and NBBO inside one inner query: the schema changes mid-stream and the simulator fails on its heartbeat ticks. Use one inner query per tick type, as here.
- Keep stateful logic (running average, warm-up count) in the outer graph. Inner queries are re-run for every poll.
- `DATA_DB` is passed to the inner sections through `OTQ_PARAMS`, but they do not use it; the symbol (and so the database) comes from the outer `SECURITY` lines.
- CEP_SIMULATOR needs `<FEED>` / `<CEP_TICK_SERVERS>` configuration and a database your server accepts running queries for (see [29_cep_simulator_basic.md](29_cep_simulator_basic.md)).
