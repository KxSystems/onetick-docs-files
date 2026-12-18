# Simulated real-time query with CEP_SIMULATOR (minimal)

**What it does:** Turns a historical query into a simulated live (CEP) stream: `CEP_SIMULATOR` runs an inner query from the same file, then polls it every second and passes on only the newly arrived ticks. The inner query merges NBBO quotes with a one-second heartbeat tick.
**Data:** `US_COMP_REPLAY::TSM`, tick type `NBBO`, start `Now()-6h`, end `Now()+1h` (start/end expressions; fixed fallback 2026-10-22 to 2026-10-23, GMT).
**Key EPs:** [CEP_SIMULATOR](../../../../kb/ep/ep_docs/CEP_SIMULATOR.md), [TICK_GENERATOR](../../../../kb/ep/ep_docs/TICK_GENERATOR.md), [MERGE](../../../../kb/ep/ep_docs/MERGE.md), [PASSTHROUGH](../../../../kb/ep/ep_docs/PASSTHROUGH.md)
**File:** [otq/CEP_SIM_EXAMPLE.otq](otq/CEP_SIM_EXAMPLE.otq)

## Graph
```
Inner:
NBBO ──► PASSTHROUGH ─────────────────────────────────┐
TICK_GENERATOR(BUCKET_INTERVAL=1, DUMMYHB=Now()) ─────┴► MERGE(STABILIZE_SCHEMA=true) ──► ROOT

CEP_SIM:
CEP_SIMULATOR(OTQ_FILE_PATH="THIS::Inner", CEP_SIMULATION_INTERVAL=1) ──► ROOT
```

## How it works
1. **Inner NODE_7 `PASSTHROUGH`** reads `NBBO` for the symbol.
2. **Inner NODE_1 `TICK_GENERATOR`** `BUCKET_INTERVAL=1, FIELDS="DUMMYHB=Now()"`: one tick per second of the query interval, so the stream has ticks even when there are no quotes.
3. **Inner ROOT `MERGE(STABILIZE_SCHEMA=true)`**: one time-ordered stream. `STABILIZE_SCHEMA=true` puts every field seen on any input on all output ticks, so the two different tick shapes do not change the schema mid-stream.
4. **CEP_SIM ROOT `CEP_SIMULATOR`**:
   - `OTQ_FILE_PATH="THIS::Inner"`: the `[Inner]` section of this same file.
   - `CEP_SIMULATION_INTERVAL=1`: polling period in seconds.
   - The inner query's unbound symbol is replaced by the symbol of the CEP_SIM query.
   - Start and end are taken from the hosting query unless `START_DATE`/`END_DATE` are set.
5. **`[_meta]`**: `RunningQuery = 1`, `start_expression = Now()-1000*60*60*6`, `end_expression = Now()+1000*60*60` (milliseconds), TZ GMT.

## Run it
```
tickdb_query -context <CONTEXT> -otq_file "otq/CEP_SIM_EXAMPLE.otq::CEP_SIM" -s 20261022000000 -e 20261023000000 -timezone GMT -readable_time true -running_query true
```
Without `-s` / `-e`, the start/end expressions in `[_meta]` apply.

## Sample output
_Run the query in your environment to produce sample output._

## Adapt it
- Symbol: change `SECURITY = US_COMP_REPLAY::TSM 0` in `[CEP_SIM]` (the inner symbol follows it).
- Polling period: `CEP_SIMULATION_INTERVAL=5`.
- Put your own logic after `CEP_SIMULATOR` in the outer graph; keep the inner query a plain data read.
- Heartbeat rate: `BUCKET_INTERVAL` of the TICK_GENERATOR.

## Gotchas
- CEP_SIMULATOR needs server configuration: a `<FEED>` entry in the server-side locator and a `<CEP_TICK_SERVERS>` entry in the client-side locator (see the EP doc).
- Your server must accept running queries for the database you poll; check which databases are set up for real-time access.
- For a full example with state kept across polls, see [30_huge_trades_cep_alert.md](30_huge_trades_cep_alert.md).
