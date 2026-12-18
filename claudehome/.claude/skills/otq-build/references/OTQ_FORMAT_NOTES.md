# OTQ Format & EP Reference Notes

Durable, docs-verified reference for generating `.otq` files, built by re-reading all 47
`.otq` files in this folder against the real OneTick Event Processor documentation at
`<OT_INSTALL_DIR>\docs\ep_guide\EP\*.htm`, and cross-checked against the
~90 **official OneTick example `.otq` files** shipped at
`<OT_INSTALL_DIR>\docs\otqs\*.otq` (added 2026-08-31 — see Tier E below).
Every claim below is tagged with either a specific `.otq` file (ground truth for syntax) or
a specific `.htm` doc page (ground truth for semantics), or both. Where the docs don't
settle something, that is stated explicitly rather than guessed.

Provenance tiers used throughout, based on the `[_meta] app_version` field:

| Tier | app_version pattern | Meaning |
|---|---|---|
| A (GUI ground truth) | `OneTick Display Build tag: ...` / `QueryDesigner Build timestamp: ...` | Actually opened/saved by a real OneTick GUI tool. Syntax is ground truth. |
| B (tool-generated, unverified) | `otqtool (generated)` | Produced by a local script, not round-tripped through the GUI. Structurally plausible but not GUI-confirmed. |
| C (LLM-generated, unverified) | `Claude (Cowork) - generated OTQ` | Hand-authored by the earlier Claude session without EP docs. Highest risk of error. |
| D (no tag) | *(absent)* | Older/simple files, mostly hand-edited or SQL-only. Field-format still usually matches Tier A. |
| E (official example, GUI ground truth) | any file under `docs\otqs\*.otq` | Ships with the OneTick install as reference/tutorial material for the EP guide. Not from this working folder, but the same Tier-A app_version tags appear on many of them (e.g. `excel_regular.otq`), so treat E as **Tier A strength evidence from a different, larger corpus** — it settles several open questions Tiers A–D in this folder couldn't. |

---

## 1. File format spec

### 1.1 Two container formats exist in this folder

**Format v1 ("classic INI", ~43 of 45 files).** Plain `key = value` lines grouped under
`[SectionName]` headers, one section per graph plus a mandatory `[_meta]` section. This is
the format documented below and used by every GUI-confirmed (Tier A) file.

**Format v2 ("EP_ID/JSON-ish", 1 file: `SHOW_DB_LIST.otq`).** Starts with `version=2`, has no
`[_meta]` section at all, and nests everything under dotted sub-sections:
```
version=2

[show_db_list_query]
COMPRESSION_TYPE=NATIVE_PLUS_GZIP
SAVED_QUERY_TYPE=REGULAR
EVENT_PROCESSORS=1
PINNED_NODE_IDS=

[show_db_list_query.event_processors.0]
EP_NAME=SHOW_DB_LIST
EP_ID=0
PATTERN=.*

[show_db_list_query.connections]

[show_db_list_query.pinned_eps]
0=OUT

[show_db_list_query.symbols]
LOCAL::
```
No app_version tag is present, so there is no Tier-A confirmation either way for this
format. **Open question (docs don't resolve this):** whether `version=2` is a genuine,
independently loadable OneTick serialization or an artifact of whatever tool wrote this one
file. Treat Format v1 as the safe default for new files; only reuse Format v2 if you can
confirm your target OneTick build accepts it.

### 1.2 Format v1 structure (confirmed, field by field)

```ini
[Graph_1]                                                     ; section = one query/graph
COMMENT = free-text description (backslash-continued lines)
CPU_NUMBER = 1
DB_HINT_FOR_PROCESSING_HOST =
NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE
one_to_many_symbol_mapping = 0
ROOT = WHERE_CLAUSE(WHERE="(BID_PRICE>0) AND (ASK_PRICE>0)")   ; the top-declared node
ROOT_EP_PARAMETERS_FLAG = -2
ROOT_NESTED_INPUT =  IN                                        ; note the double space after "="
ROOT_NESTED_OUTPUT =  OUT
ROOT_TICK_TYPE = QTE                                           ; [DB::]TICK_TYPE, see TickTypes.htm
ROOT_X = 1151                                                  ; canvas position, cosmetic only
ROOT_Y = 454
SECURITY = US_COMP::AAPL 0                                     ; unbound symbol + trailing symbol-date/offset
SHOW_TEMPLATE =
TYPE = GRAPH                                                   ; or TYPE = SQL, see 1.4

[_meta]
app_version = QueryDesigner Build timestamp: 20260420120000    ; tool provenance, see tiers above
ApplyTimesDaily = 0
end = 20260514000000000                                        ; YYYYMMDDHHMMSSmmm, local/query TZ
execute_based_on_query_structure = 1
file_version = 1.0
RunningQuery = 0
start = 20260513000000000
SYMBOL_DATE =
TZ = America/New_York                                          ; IANA name or POSIX-style (EST5EDT)
USER_NAME = 
```

Confirmed fields:

- **`ROOT = EP_NAME` or `ROOT = EP_NAME(PARAM="value",PARAM2=val2,...)`** — the initially
  declared node. **Important correction:** ROOT is not necessarily the graph's final output.
  See `PINNED_NODE_ID`/`PINNED_NODE_IDS` below — the GUI can redirect the actual "sink" of
  the graph to any `NODE_n`, with `ROOT` simply being where node numbering starts.
- **`NODE_n = EP_NAME(...)`** — non-root nodes; `n` is an arbitrary tag (integer in every
  file seen, not necessarily sequential — `constantvolumebucketend.otq` uses `NODE_2`,
  `NODE_5`, `NODE_6`, `NODE_8`).
- **Two confirmed node-wiring conventions**, both seen in Tier-A files, so both are real:
  1. `NODE_n_SOURCE =  <upstream_node_name>` (note the double space) — used by the large
     majority of files, e.g. `NODE_5_SOURCE =  NODE_2` in `constantvolumebucketend.otq`.
     Multiple upstreams are space-separated on one line for multi-input EPs:
     `ROOT_SOURCE =  NODE_6 NODE_8` (`constantvolumebucketend.otq`, feeding `MERGE`).
  2. `NODE_n_INPUT = SINK <upstream_id> <output_pin_name>` — an alternate, numeric-ID-based
     wiring form paired with `PINNED_NODE_ID(S)`, confirmed Tier A in `AaplWideLast10.otq`
     (`NODE_1_INPUT = SINK 0 OUT`, where `0` = ROOT) and `FindVodSample.otq` (older
     `NODE = <id> <EP_NAME>` / `NODE_INPUT = <id> SINK <upstream_id> <pin>` / `NODE_X = <id> <val>`
     triple-numbered variant). This is the same mechanism Format v2 uses for its
     `[...connections]`/`[...pinned_eps]` sections — the ID-based model is the GUI's native
     representation; `NODE_n_SOURCE = name` is a name-based convenience form the GUI also
     emits.
- **`NODE_NAME..PIN_NAME`** appended to any entry in a `*_SOURCE` line selects a specific
  *named output branch* of a multi-output upstream EP instead of its default output. See
  Section 2.3 — this is the `..IF` / `..ELSE` syntax called out in the task brief.
- **`NODE_n_TICK_TYPE` / `ROOT_TICK_TYPE`** — format `[DB_NAME::]TICK_TYPE`, confirmed by
  `TickTypes.htm`. Multiple bound tick types are concatenated with `+` (e.g. `TRD+QTE`),
  confirmed by `TickTypes.htm` ("Multiple bound tick types").
- **`NODE_n_X` / `NODE_n_Y`, `ROOT_X` / `ROOT_Y`** — GUI canvas coordinates only, no
  functional effect. Safe to omit or set to any value when hand-authoring.
- **`NODE_n_NAME = <name>` / (root has no equivalent — a root is implicitly the query's own
  name)** — assigns a *source name* to a node's output, used when an EP needs its inputs
  distinguished by name rather than by position. Confirmed by `JOINWITHAGREGATION.otq`
  (`NODE_1_NAME = OB`, `NODE_3_NAME = P`, then
  `ROOT = JOIN_WITH_AGGREGATED_WINDOW(...,AGGREGATION_SOURCE=OB,PASS_SOURCE=P)`), and
  required in general by `JOIN.htm` ("Both of the input time series must have associated
  names... this is accomplished by assigning a node name to each input EP") and
  `TRD_QUOTE_JOIN.htm` ("the input EP for the quote branch must have node name QTE").
- **`NODE_n_COMMENT` / `NODE_n_SHOW_COMMENT`, `ROOT_COMMENT` / `ROOT_SHOW_COMMENT`** — free
  per-node documentation strings and a GUI display toggle; no functional effect on
  execution. Seen throughout `MAG7_SIZE_MA_15_200_CROSSOVER.otq` and
  `VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq` (Tier C).
- **`SECURITY = <DB>::<SYMBOL> <date_or_0>`** — an *unbound* symbol. Repeatable (one line
  per symbol; `FindVod.otq` lists 15). Per `Bound_Unbound_Symbols.htm`, the whole query is
  cloned once per unbound symbol and each copy runs independently. Confirmed empirically:
  across the corpus, 92 of 95 `SECURITY`/`ROOT_BIND_SECURITY` lines end in the literal
  token `0` — a symbol-date/offset field, always `0` (meaning "use the query's own
  SYMBOL_DATE") in every sample file. Special/edge forms seen:
  - `SECURITY = DEMO_L1:: 0` — DB name with empty symbol. Valid because `FIND_DB_SYMBOLS`
    has `Input: None` and derives which DB to scan purely from the DB-name part of the
    bound symbol (confirmed: `FIND_DB_SYMBOLS.htm`, "The name of the database to query is
    extracted from the input symbol").
  - `SECURITY = LOCAL:: 0` — the virtual `LOCAL` pseudo-database, used by `ShowDbList.otq`
    for `SHOW_DB_LIST` (also `Input: None`).
  - `SECURITY = LOCAL` (no `::`, no trailing date) — `VERIFY_DEMO_L1_AA.otq` (Tier C, no
    app_version). This does not match the `<DB>::<SYMBOL> <date>` shape used everywhere
    else in the corpus and is flagged in Section 4 as a probable authoring mistake.
- **`ROOT_BIND_SECURITY = <security_or_eval> <date> [No]`** — a *bound* symbol list. See
  Section 2 for full semantics.
- **`PARAMETER = NAME value`** (repeatable) declares a query parameter referenced as
  `$NAME` inside EP parameter strings, e.g. `PARAMETER = BUCKET_INTERVAL 3600` then
  `ROOT = OB_SNAPSHOT(BUCKET_INTERVAL="$BUCKET_INTERVAL",...)` (`OIL_CONSOLIDATED_BOOK_L2.otq`,
  `ACC_BLV_CONSOLIDATED_BOOK_1H.otq`). **Doc gap:** no page in `ep_guide/EP/` documents the
  `PARAMETER = ` line or `$NAME` substitution syntax itself (it likely lives in a separate
  "Query Parameters" guide not included in this doc set) — this convention is confirmed by
  file usage only, not by a doc citation.
- **`PINNED_NODE_ID = <id>` / `PINNED_NODE_IDS = <id>[,<id>...]`** — marks which node(s) are
  the actual displayed/returned output(s) of the graph, overriding the default assumption
  that `ROOT` is the sink. Confirmed Tier A in `AaplWideLast10.otq` (`PINNED_NODE_ID = 1`,
  pinning `NODE_1 = LAST_TICK(...)` as the real output even though `ROOT = WHERE_CLAUSE(...)`
  is declared first) and `FindVodSample.otq` (`PINNED_NODE_IDS = 2`). Format v2's
  `[...pinned_eps]` section (`0=OUT`) is the same concept.
- **`TYPE = GRAPH`** vs **`TYPE = SQL`** — see 1.4.

### 1.3 `[_meta]` section fields (confirmed by cross-file comparison)

| Field | Meaning |
|---|---|
| `app_version` | Tool provenance — see tiers table above. Absent in Tier-D files. |
| `start` / `end` | `YYYYMMDDHHMMSSmmm`, in the query's `TZ`. This is the normal, GUI-confirmed encoding (every Tier-A file uses it). |
| `TZ` | Timezone: either a POSIX-style name (`EST5EDT`, `GMT`) or an IANA name (`America/New_York`). Both forms appear in Tier-A files, so both are valid. |
| `USER_NAME` | Free text; GUI populates it with the OS/OneTick username. |
| `file_version` | Always `1.0` in this corpus. |
| `SYMBOL_DATE` | Overrides the symbol date when non-empty (`VERIFY_DEMO_L1_AA.otq` sets `20031201`). |
| `ApplyTimesDaily`, `execute_based_on_query_structure`, `RunningQuery`, `CPU_NUMBER`, `DB_HINT_FOR_PROCESSING_HOST`, `NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT`, `one_to_many_symbol_mapping`, `graph_reuse`, `QUERY_BATCH_SIZE`, `SHOW_TEMPLATE` | Present in essentially every Tier-A file with the same defaults; safe to copy verbatim into new files. |

**Anomalous time encoding found — since CONFIRMED valid.** `PASSTHROUGH_SIZE_FILTER.otq` and
`VERIFY_MYDB.otq` / `VERIFY_DEMO_L1_AA.otq` (all Tier D, no app_version) use
`start = UT1070222400.0.0` / `end = UT1070280000.0.0` instead of the standard
`YYYYMMDDHHMMSSmmm` form (`UT<unix-epoch-seconds>.0.0`). No Tier-A/D file *in this folder*
uses this form, which is what led the original pass here to flag it as a probable mistake.
**Resolved via Tier E:** `docs\otqs\excel_regular.otq` carries a genuine Tier-A
`app_version = OneTick Display Build tag: 1.8.0 Build timestamp : 20130228130646` tag *and*
uses `start = UT1070258400.0.0` / `end = UT1070323200.0.0` — so `UT<seconds>.0.0` is a real,
GUI-round-tripped encoding, not a leftover or mistake. Both forms are valid; prefer the
standard `YYYYMMDDHHMMSSmmm` form for new files anyway since it's the more common one across
both corpora and self-documents the date/time without needing epoch math.

### 1.4 `TYPE = SQL` sections — and the difference from a "SQL-shaped .otq file"

A `TYPE = SQL` section is a **real, valid part of Format v1** — it replaces the
`ROOT=`/`NODE_n=` graph-node keys with a single `SQL = SELECT ...` parameter (line
continuations via trailing backslash `\`), while keeping the same `[SectionName]` /
`[_meta]` envelope as a graph query. Confirmed present, well-formed, and consistent across
6 files: `DEMO_L1_AA_SIZE_GT_1000.otq`, `JOIN_A_TRD_AA_QTE.otq`, 
`NASDAQ_EQ_EOD.otq`, `NASDAQ_IDX_PROBE.otq`, `NASDAQ_IDX_SYMBOLS.otq`. This is OneTick's SQL
front-end, and it is a legitimate alternative to a graph — **not** a workaround.

By contrast, **`sametime_as_existing_diag.otq` and `MAG7_MA_15_200_CROSSOVER.otq` are NOT
valid `.otq` files at all** — they are bare SQL/pseudo-SQL text with no `[Section]` /
`[_meta]` structure whatsoever, saved with a `.otq` extension as a deliberate workaround
(explicitly admitted in `sametime_as_existing_diag.otq`'s own header comment). These two
files will not load in OneTick; they are reference/scratch text only. See Section 4 for
what a real graph-based (or `TYPE = SQL`-based) equivalent should look like.

One more EP-vs-section-type wrinkle worth flagging: `VERIFY_DEMO_L1_AA.otq` uses
`ROOT = SQL(QUERY="select ...")` **inside a `TYPE = GRAPH` section** — i.e., it treats `SQL`
as if it were an EP name with a `QUERY` parameter. **No `SQL.htm` page exists anywhere in
`ep_guide/EP/`.** This looks like a conflation of the real `TYPE = SQL` section mechanism
with an invented "SQL EP" that has no doc support. Treat this as unconfirmed/likely invalid
(see Section 4).

### 1.5 `TYPE = CHAIN` and `TYPE = PER_TICK_SCRIPT` — two more real section types (not in this folder, found via Tier E)

None of the 47 files in this folder use either of these, so they went undocumented until the
official example corpus (`docs\otqs\*.otq`, Tier E) was checked. Both are real, common
alternatives to `TYPE = GRAPH`/`TYPE = SQL` — a census across all ~90 Tier-E files found
**233 `TYPE = GRAPH` sections, 145 `TYPE = CHAIN` sections, and 4 `TYPE = PER_TICK_SCRIPT`
sections**, so `CHAIN` in particular is mainstream, not a rarity.

**`TYPE = CHAIN`** — a linear pipeline of EPs declared as one comma-separated `QUERY = `
value instead of `ROOT`/`NODE_n` graph wiring. Confirmed Tier E,
`AGGREGATION_BASIC_EXAMPLES.otq` (`[STAT1]`):
```ini
[STAT1]
SECURITY = DEMO_L1::AA 0
TICK_TYPE = TRD                          ; bare key, not ROOT_TICK_TYPE
TYPE = CHAIN
QUERY = COMPUTE(COMPUTE="AVERAGE,MEDIAN,HIGH,LOW",BUCKET_INTERVAL=1800) , ADD_FIELD(FIELD=RANGE,VALUE="HIGH.VALUE-LOW.VALUE") , RENAME_FIELDS(RENAME_FIELDS="AVERAGE.VALUE=AVERAGE,MEDIAN.VALUE=MEDIAN") , PASSTHROUGH(FIELDS="AVERAGE,MEDIAN,RANGE")
QUERY_ALIAS = STAT1                      ; matches the section name in this example
QUERY_ENTRY_FLAG = 1 1 1 1               ; one flag per comma-separated stage (4 stages here)
```
This is confirmed byte-for-byte identical in structure to `excel_regular.otq`'s
`[Query]`/`TYPE = CHAIN` section (2-stage `QUERY = PASSTHROUGH , FIRST_TICK(BUCKET_INTERVAL=7200)`
with matching `QUERY_ENTRY_FLAG = 1 1`), which also carries a Tier-A-pattern
`app_version = OneTick Display Build tag: 1.8.0 ...` tag — so `CHAIN` is GUI-round-tripped,
not a doc-only curiosity. Each comma-separated stage feeds the next positionally (no node
names needed, since a chain has no branching); use it instead of `TYPE = GRAPH` for a purely
linear pipeline. **Open question:** `QUERY_ENTRY_FLAG`'s exact meaning is not documented
anywhere in `ep_guide/` — the flag count always matches the stage count in every Tier-E
sample seen, and every observed value is `1`, consistent with a per-stage
enabled/breakpoint toggle the GUI serializes, but that reading is inferred, not confirmed.

**`TYPE = PER_TICK_SCRIPT`** — the entire section *is* a single `PER_TICK_SCRIPT` EP; there
is no `ROOT` key at all. Confirmed Tier E, `PER_TICK_SCRIPT_EXAMPLES.otq` (`[num_ticks]`):
```ini
[num_ticks]
SECURITY = DEMO_L1::AAA 0
TICK_TYPE = TRD                          ; bare key, same convention as CHAIN
TYPE = PER_TICK_SCRIPT
PER_TICK_SCRIPT = static long LOCAL::num_ticks = 1;\
long NUM_TICKS = LOCAL::num_ticks;\
LOCAL::num_ticks += 1;
```
Same `LOCAL::`/`static` state syntax as the `PER_TICK_SCRIPT` EP (Section 3), just promoted
to being the section's only stage — a shorthand for a one-node graph. Prefer `TYPE = GRAPH`
with a `ROOT = PER_TICK_SCRIPT(...)` node whenever the script needs to sit downstream of
other EPs; this whole-section form only fits when the script *is* the entire query.

---

## 2. Multi-graph / multistage / bound-symbol patterns

### 2.1 `THIS::SectionName` — referencing a sibling query in the same file

`THIS` is a general self-reference keyword used throughout OneTick wherever an OTQ
reference is expected, not something specific to security binding. Confirmed by:
- `PER_TICK_SCRIPT.htm`: `import "THIS::imported_functions" as f;`
- `DECLARE_STATE_VARIABLES.htm`: `TICK_LIST TLIST=eval("file.otq|THIS[::myquery]")`
- `EventProcessorParameters.htm`: general eval-statement syntax `eval(<otq query>).<field name>`,
  and OTQ-as-parameter syntax like `OTQ_QUERY="THIS::inner"`.

So `eval(THIS::FDB)` means "run the query in section `[FDB]` of this very file, and use its
output." `MULTISTAGE_QUERIES.htm` names this the "eval statement... used in multistage graph
queries to compute the bound or non-bound list of the symbols to query" and states the
general multistage contract: every stage but the last must emit a field called
`SYMBOL_NAME` (or a single field treated as one). `FIND_DB_SYMBOLS.htm` confirms its output
tick's single field is in fact named `SYMBOL_NAME`, and even gives this exact usage as a
canonical example: *"This is often used in an .otq file for `eval(<otq>, params)` statements
when binding symbols."* — i.e., the `[FDB]` / `ROOT_BIND_SECURITY = eval(THIS::FDB)` pattern
in this folder's files is the textbook use case from the docs.

### 2.2 Bound vs. unbound — worked example from `2stagequeryboundsymbols.otq` (Tier A)

```ini
[FDB]                                            ; stage 1: produce a symbol list
ROOT = FIND_DB_SYMBOLS(PATTERN="%B")
ROOT_TICK_TYPE = TRD
SECURITY = DEMO_L1:: 0                           ; scan DEMO_L1 for symbols matching %B

[BOUND]                                          ; stage 2, BOUND variant
ROOT = MERGE
ROOT_BIND_SECURITY = eval(THIS::FDB) 0           ; MERGE's symbol list IS bound to FDB's output
ROOT_TICK_TYPE = QTE
                                                  ; no SECURITY line at all

[UNBOUND]                                        ; stage 2, UNBOUND variant
ROOT = MERGE
ROOT_BIND_SECURITY = eval(THIS::FDB) 0 No        ; bind widget present but disabled
ROOT_TICK_TYPE = QTE
SECURITY = eval(THIS::FDB) 0                     ; same eval, wired as an UNBOUND list instead
```

- **BOUND**: `Bound_Unbound_Symbols.htm` — "For bound symbols... enter... An eval() function
  to generate a list of symbols." With *only* `ROOT_BIND_SECURITY` set and no `SECURITY`
  line, this is a query with all legs bound: per the docs, *"If all of the legs in a query
  are bound to individual symbols... then you cannot use an unbound symbols list."* MERGE
  gets every symbol FDB found as parallel inputs to a single MERGE instance —
  "a single graph analyzing many securities with no opportunities for parallelism" (docs),
  which is exactly MERGE's purpose here (produce one combined stream).
- **UNBOUND**: has *both* a `ROOT_BIND_SECURITY` line (with a trailing `No`) and a `SECURITY`
  line using the identical `eval(THIS::FDB) 0` expression. **Inferred (not verbatim
  documented) reading:** the GUI serializes the bind-security widget's on/off state even
  when off, so `... No` marks "bind is present in the UI but not actually active"; the
  query's real symbol list comes from the ordinary `SECURITY = eval(...)` line instead, which
  makes it *unbound* — per `Bound_Unbound_Symbols.htm`, "the whole query is cloned per
  symbol and each copy of the query runs independently." This reading is corroborated by
  (a) the section being explicitly named `UNBOUND`, (b) `otqtool_multistage_selftest.otq`
  (Tier B, self-generated) independently reproducing byte-for-byte the same `FDB`/`BOUND`/
  `UNBOUND` structure, and (c) the trailing-token census in Section 1.2 showing `No` occurs
  nowhere else in the corpus except this exact bind-disabled context. **Open question:** the
  literal string `No` (vs. e.g. `0`/`false`) is not spelled out in any fetched doc page —
  flagging this explicitly as inferred, not confirmed.

**Practical takeaway for generating new bound/unbound multistage files:** put the
symbol-producing query in its own `[Section]` (typically `FIND_DB_SYMBOLS` or any query
whose single/primary output field is `SYMBOL_NAME`), then reference it from the consuming
section with `ROOT_BIND_SECURITY = eval(THIS::SectionName) 0` (bound — single shared graph
instance covering all returned symbols) or `SECURITY = eval(THIS::SectionName) 0` (unbound —
graph cloned once per returned symbol). Don't bother emitting the disabled counterpart line
(`... No` / redundant `ROOT_BIND_SECURITY`) by hand — it appears to be GUI round-trip noise,
not a functional requirement.

### 2.3 `NODE_NAME..PIN_NAME` — selecting a named output branch (the `..IF` / `..ELSE` syntax)

**Confirmed mechanism.** Some EPs — specifically `Type: Filter` EPs — produce two named
output branches instead of one default output. `CORRECT_TICK_FILTER.htm` documents this
explicitly for its own EP: *"On IF output branch, a time series of ticks... On the ELSE
output branch, the correct ticks..."* `WHERE_CLAUSE.htm` (same `Type: Filter` category)
does **not** spell this out on its own page — a genuine gap in that specific doc page — but
the corpus confirms by direct usage that `WHERE_CLAUSE` behaves the same way: a
`*_SOURCE` field can reference `<where_clause_node>..IF` (ticks that satisfied `WHERE`) or
`<where_clause_node>..ELSE` (ticks that did not). EPs with a single, unnamed default output
(`PASSTHROUGH`, `MERGE`, aggregations, etc.) are referenced with no `..PIN` suffix at all —
confirmed by the fact that no `..OUT` or similar suffix appears anywhere in the 45 files.

Three confirmed worked examples:

1. **Simple `..IF` filter-then-aggregate** — `AaplStrangeQuotesLast10.otq` (Tier A):
   ```ini
   NODE_2 = WHERE_CLAUSE(WHERE="(BID_PRICE>0) AND (ASK_PRICE>0) AND ((BID_PRICE>=ASK_PRICE) OR (ASK_PRICE>1.05*BID_PRICE))")
   ROOT = LAST_TICK(NUM_TICKS=10)
   ROOT_SOURCE =  NODE_2..IF
   ```
   Only ticks that matched the WHERE condition ("strange" quotes) feed `LAST_TICK`.

2. **`..ELSE` to capture the exceptions** — `PASSTHROUGH_SIZE_FILTER.otq` (Tier D):
   ```ini
   NODE_1 = WHERE_CLAUSE(WHERE="SIZE>1000")
   NODE_1_SOURCE =  NODE_3
   ROOT = WRITE_TO_ONETICK_DB(DATABASE=MYDB,DATE=20031201)
   ROOT_SOURCE =  NODE_1..ELSE
   ```
   This deliberately writes to `MYDB` only the trades that did **not** exceed size 1000 —
   an intentional "small trades only" archive, using the ELSE branch as the useful one.

3. **The `MERGE` `..IF` pattern from the task brief** — `wherclouse.otq` (Tier A) /
   `otqtool_pin_selftest.otq` (Tier B, structurally identical):
   ```ini
   NODE_2 = PASSTHROUGH(FIELDS="PRICE,SIZE")   ; TRD reader
   NODE_3 = PASSTHROUGH                        ; QTE reader (unfiltered)
   NODE_5 = WHERE_CLAUSE(WHERE="SIZE>100")
   NODE_5_SOURCE =  NODE_2
   ROOT = MERGE
   ROOT_SOURCE =  NODE_5..IF NODE_3
   ```
   `MERGE` here combines (a) only the TRD ticks with `SIZE>100` (the `IF` branch of the
   `WHERE_CLAUSE`) with (b) the *entire, unconditional* QTE `PASSTHROUGH` stream. The `..IF`
   is required specifically because `WHERE_CLAUSE` never has a single default output — you
   must always pick `..IF` or `..ELSE` explicitly; `NODE_3` needs no suffix because
   `PASSTHROUGH` has exactly one, unnamed output (`PASSTHROUGH.htm`: "Output: A time series
   of ticks, one for each input tick" — no named branches). This is the general rule: use
   `..IF`/`..ELSE` only when sourcing from a `Type: Filter` EP with two named branches;
   never use it (and never need to) for single-output EPs.

### 2.4 Naming inputs for `JOIN`-family EPs (distinct from `..PIN` selection)

`JOIN`, `TRD_QUOTE_JOIN`, `DIFF`, and `JOIN_WITH_AGGREGATED_WINDOW` all require their
multiple inputs to be **named**, via `NODE_n_NAME = <name>`, and then reference those names
inside the EP's own parameters — this is a different mechanism from `..PIN` selection.
Confirmed:
- `JOIN.htm`: "Both of the input time series must have associated names. In graph queries,
  this is accomplished by assigning a node name to each input EP."
- `TRD_QUOTE_JOIN.htm`: "the input EP for the quote branch must have node name QTE."
- `JOIN_WITH_AGGREGATED_WINDOW.htm`: `AGGREGATION_SOURCE` / `PASS_SOURCE` params are "Name
  of the input time series that will be [fed into the aggregation / joined with the
  aggregation result]."

Worked example, `JOINWITHAGREGATION.otq` (Tier D):
```ini
NODE_1 = OB_SNAPSHOT_FLAT(BUCKET_INTERVAL=5,MAX_LEVELS=2)
NODE_1_NAME = OB
NODE_3 = PASSTHROUGH
NODE_3_NAME = P
ROOT = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="SUM(INPUT_FIELD_NAME=ASK_SIZE1),HIGH(INPUT_FIELD_NAME=ASK_PRICE1),LOW(INPUT_FIELD_NAME=BID_PRICE1)",BUCKET_INTERVAL=10,AGGREGATION_SOURCE=OB,PASS_SOURCE=P)
ROOT_SOURCE =  NODE_3 NODE_1
```
Which physical wire plays which logical role is determined by `AGGREGATION_SOURCE=OB` /
`PASS_SOURCE=P` (the node names), **not** by the left-to-right order in `ROOT_SOURCE`.

---

## 3. EP catalog actually used in this folder

For each EP: real parameters per the docs, then how the sample files used it.

### FIND_DB_SYMBOLS (`FIND_DB_SYMBOLS.htm`, Type: Other)
Real params: `PATTERN` (`%`/`_` wildcards, default `%`), `IGNORE_CASE_IN_PATTERN`,
`SYMBOLOGY`, `SHOW_ORIGINAL_SYMBOLS`, `TICK_TYPE`, `SHOW_TICK_TYPE`, `DISCARD_ON_MATCH`,
`CEP_METHOD`, `POLL_FREQUENCY`, `SYMBOLS_TO_RETURN`, `PREPEND_DB_NAME`. `Input: None` — must
be a graph's input node; DB to scan comes from the bound/unbound symbol's DB-name part.
Usage: `FIND_DB_SYMBOLS.otq`/`FIND_DB_SYMBOLS_CME.otq` use `PATTERN="%"` (list everything);
`2stagequeryboundsymbols.otq`/`otqtool_multistage_selftest.otq` use `PATTERN="%B"` as the
stage-1 leg of a bound-symbol multistage query — exactly the doc's own canonical example.
`FindVod*.otq` call it bare (`ROOT = FIND_DB_SYMBOLS`, no parens) relying on the default
`PATTERN="%"`, which is valid since all params are optional. All usages are correct;
no file uses `SYMBOLOGY`/`SHOW_ORIGINAL_SYMBOLS` (translation) or `CEP_METHOD` (unneeded for
historical queries).

### SHOW_DB_LIST (`SHOW_DB_LIST.htm`, Type: Other)
Real params: `CEP_ONLY` (default false), `SHOW_DESCRIPTION` (default false). `Input: None`.
Usage: `ShowDbList.otq` calls it bare against `SECURITY = LOCAL:: 0`; `SHOW_DB_LIST.otq`
(Format v2) sets no params either. Both correct, but neither exercises
`SHOW_DESCRIPTION=true`, which would be a useful addition if a caller wants DB descriptions
in the output.

### SHOW_TICK_DESCRIPTOR (`SHOW_TICK_DESCRIPTOR.htm`, Type: Filter)
Real params: `LEVEL_OF_DETAIL` (`PER_FIELD` default, or `PER_TICK_DESCRIPTOR`). Usage:
`NASDAQ_IDX_SCHEMA.otq` calls it bare (default `PER_FIELD`) against `NASDAQ_IDX::COMP` DAY
tick type — correct, idiomatic use for schema discovery. Note it is `Type: Filter` like
`WHERE_CLAUSE`, but the docs don't describe it as having IF/ELSE branches — it is not used
with a `..PIN` suffix anywhere in the corpus, consistent with that.

### PASSTHROUGH (`PASSTHROUGH.htm`, Type: Transformer)
Real params: `FIELDS`, `GO_BACK_TO_FIRST_TICK`, `MAX_BACK_TICKS_TO_PREPEND`,
`BACK_TICK_IF_NONE_AT_START_TIME`, `WHERE_CLAUSE_FOR_BACK_TICKS`, `USE_REGEX`,
`DROP_FIELDS`, `CASE_INSENSITIVE`, `THROW_FOR_MISSING_FIELDS`. Single unnamed output.
Usage: mostly bare (`ROOT = PASSTHROUGH`) as a plain tick-type reader (`AaplPeekQte.otq`,
`otqtool_selftest.otq`, `VERIFY_MYDB.otq`); `PASSTHROUGH(FIELDS="PRICE,SIZE")` used as a
field-narrowing reader (`constantvolumebucketend.otq`, `wherclouse.otq`) — correct, matches
the doc's own example (`PASSTHROUGH("PRICE, SIZE", 5)`). No file uses the back-tick-prepend
family (`GO_BACK_TO_FIRST_TICK` etc.) or regex field selection — both are available and
could simplify some SECURITY/field-carrying patterns if ever needed.

### WHERE_CLAUSE (`WHERE_CLAUSE.htm`, Type: Filter)
Real params: `DISCARD_ON_MATCH`, `WHERE` (boolean expression), `STOP_ON_FIRST_MISMATCH`.
Usage across 6 files (`AaplCrossedQuotes.otq`, `AaplStrangeQuotes(.../Last10).otq`,
`AaplWideQuotes/Last10.otq`, `PASSTHROUGH_SIZE_FILTER.otq`, `wherclouse.otq`,
`otqtool_pin_selftest.otq`) all just set `WHERE="..."` and rely on the implicit IF/ELSE
branch split (Section 2.3) rather than `DISCARD_ON_MATCH` — a correct and idiomatic choice.
No file uses `STOP_ON_FIRST_MISMATCH`, which could be a useful early-exit optimization for
some of the "find the Nth strange tick" style queries.

### MERGE (`MERGE.htm`, Type: Union)
Real params: `ADD_SYMBOL_INDEX`, `SEPARATE_DB_NAME`, `ADDED_FIELD_NAME_SUFFIX`,
`IDENTIFY_INPUT_TS` (default `TRUE`), `ALWAYS_ADD_TICK_TYPE_FLAG`, `STABILIZE_SCHEMA`
(default `FALSE`). Usage: mostly bare `ROOT = MERGE` for the bound/unbound and simple
two-security merges (`DEMO_L1_MERGE_BIND_A_AA.otq`, `constantvolumebucketend.otq`,
`2stagequeryboundsymbols.otq`, `wherclouse.otq`, `otqtool_pin_selftest.otq`). One file,
`VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq`, correctly sets `STABILIZE_SCHEMA=true` because
its two input branches (`PER_MINUTE` vs `VOLUME_4000`) have field-set differences that need
reconciling before merge — a correct, deliberate use of that parameter (`MERGE.htm`:
"any fields that were present on any tick in the input time series will be present in the
ticks of the output"). No file ever uses `ADD_SYMBOL_INDEX`/`SEPARATE_DB_NAME`, which would
be relevant if a downstream consumer needed to distinguish which input symbol a merged tick
came from.

### LAST_TICK (`LAST_TICK.htm`, Type: Aggregation)
Real params include the full generic-aggregation set (`AggregationParams.htm`) plus
`NUM_TICKS`, `DEFAULT_TICK`, `TIME_SERIES_TYPE`, `KEEP_INITIAL_SCHEMA`, `ORDER_BY_TICK_TIME`.
Usage: `LAST20ticks.otq` (`NUM_TICKS=20`), `AaplStrangeQuotesLast10.otq` /
`AaplWideLast10.otq` (`NUM_TICKS=10`) — all correct, minimal, idiomatic "last N ticks"
usage with no bucketing (implicit single bucket spanning the whole query, since
`BUCKET_INTERVAL` is left at its default of `0`/unset).

### AVERAGE (`AVERAGE.htm`, Type: Aggregation)
Real params: the generic-aggregation set plus `INPUT_FIELD_NAME`/`OUTPUT_FIELD_NAME`.
Usage: `MAG7_SIZE_MA_15_200_CROSSOVER.otq`,
`AVERAGE(BUCKET_INTERVAL=1,BUCKET_INTERVAL_UNITS=DAYS,INPUT_FIELD_NAME=SIZE,OUTPUT_FIELD_NAME=DAILY_AVG_SIZE)`
— all four params are real and correctly named per `AggregationParams.htm` (`DAYS` is a
valid `BUCKET_INTERVAL_UNITS` value). Correct as a "one row per trading day" reducer. See
Section 4 for why the *next* step (the hand-rolled EMA) should instead have chained a second
`AVERAGE` (or `LAST_TICK`) node with `BUCKET_INTERVAL_UNITS=TICKS, IS_RUNNING_AGGR=true`.
**Follow-up, `MAG7_SIZE_MA_15_200_CROSSOVER_SMA.otq` (Tier C, the actual implementation of
that suggestion):** chains two more `AVERAGE` nodes,
`AVERAGE(BUCKET_INTERVAL=15,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=true,ALL_FIELDS_FOR_SLIDING=true,INPUT_FIELD_NAME=DAILY_AVG_SIZE,OUTPUT_FIELD_NAME=MA_15)`
and the same with `BUCKET_INTERVAL=200`/`OUTPUT_FIELD_NAME=MA_200`, introducing two params
not previously catalogued here: `ALL_FIELDS_FOR_SLIDING` (both real per `AggregationParams.htm`)
keeps all upstream fields — not just the aggregation result — on each sliding-window output
tick, which is what lets `NODE_4` chain off `NODE_3`'s output and still see `DAILY_AVG_SIZE`;
and `PARTIAL_BUCKET_HANDLING` (default `AS_SEPARATE_BUCKET`, mentioned but not set here)
controls whether the first N-1 windows emit a partial-sample average or are suppressed
(`DISCARD`) until a full window exists. Both are correctly used.

### SUM (`SUM.htm`, Type: Aggregation)
Real params: generic-aggregation set plus `INPUT_FIELD_NAME` (default `SIZE`; unique among
aggregations — every other one defaults to `PRICE`), `OUTPUT_FIELD_NAME`,
`EXPECT_DECIMALS`. Usage: `constantvolumebucketend.otq`:
`SUM(BUCKET_INTERVAL_UNITS=FLEXIBLE,BUCKET_END_CRITERIA="BEND=1",BOUNDARY_TICK_BUCKET=PREVIOUS,OUTPUT_FIELD_NAME=SIZEVOL,INPUT_FIELD_NAME=SIZE)`
— a fully correct "flexible/volume bucket" pattern: `BUCKET_END_CRITERIA` and
`BOUNDARY_TICK_BUCKET=PREVIOUS` are both real, documented `AggregationParams.htm` fields,
and their combination here (`PREVIOUS` = "the tick that matches the criteria... belongs to
the bucket being closed") is exactly right for a crossing-detector pattern where the
crossing tick itself must be included in the bucket it closes.

### COMPUTE (`COMPUTE.htm`, Type: Aggregation)
Real params: generic-aggregation set plus `COMPUTE` (list of aggregations,
`AGG(param=val,...) label` format), `SHOW_ALL_FIELDS`, `SHOW_INTERVALS_WITHOUT_TICKS`,
`APPEND_OUTPUT_FIELD_NAME`. Usage: `VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq`,
`COMPUTE(COMPUTE="VWAP,TW_AVERAGE",BUCKET_INTERVAL=60,BUCKET_INTERVAL_UNITS=SECONDS)` and a
flexible-bucket variant with `BUCKET_END_CRITERIA="BEND=1",BOUNDARY_TICK_BUCKET=PREVIOUS` —
both correct per the doc's own comma-separated-aggregation-list format. The file's
downstream `RENAME_FIELDS(RENAME_FIELDS="VWAP.VALUE=VWAP,TW_AVERAGE.VALUE=TW_AVERAGE")`
assumes each un-labeled sub-aggregation's output attribute defaults to `VALUE` — this
specific default field name is not spelled out verbatim on `COMPUTE.htm`, `VWAP.htm`, or
`TW_AVERAGE.htm` (they only confirm the `<label>.<output attribute name>` naming pattern in
general), so treat "the output attribute is literally named `VALUE`" as **plausible but
not directly doc-confirmed** — flagged as an open item in Section 5.

### JOIN_WITH_AGGREGATED_WINDOW (`JOIN_WITH_AGGREGATED_WINDOW.htm`, Type: Aggregation)
Real params: `AGGREGATION`, `BUCKET_INTERVAL`, `BUCKET_INTERVAL_UNITS`,
`BOUNDARY_AGGR_TICK_BEHAVIOR` (`NEXT_WINDOW`/`PREV_WINDOW`), `APPEND_OUTPUT_FIELD_NAME`,
`AGGREGATION_SOURCE`, `PASS_SOURCE`, `PASS_SOURCE_DELAY_MSEC`. Usage:
`JOINWITHAGREGATION.otq` — see Section 2.4 worked example; correct end-to-end, including
naming `AGGREGATION_SOURCE=OB` / `PASS_SOURCE=P` per doc requirement. Does not use
`BOUNDARY_AGGR_TICK_BEHAVIOR` or `PASS_SOURCE_DELAY_MSEC`, which would matter if the file
needed precise control over which side "wins" a same-timestamp tie between the aggregation
window and the pass-through stream.

### OB_SNAPSHOT (`OB_SNAPSHOT.htm`, Type: Aggregation)
Real params: a long list including `BUCKET_INTERVAL(_UNITS)`, `SIDE`, `MAX_LEVELS`,
`SHOW_FULL_DETAIL`, `SHOW_ONLY_CHANGES`, `BOOK_DELIMITERS`, `LEVEL_ASSIGNMENT_METHOD`,
`SHOW_NUM_ORDERS_AT_LEVEL`, etc. Usage: `CME_TOB_*.otq` (4 files) use
`OB_SNAPSHOT(BUCKET_INTERVAL=60|3600,MAX_LEVELS=1|3,SHOW_FULL_DETAIL=true,SHOW_ONLY_CHANGES=true)`
against `PRL_FULL` tick type — all real, correctly named params.
`OIL_CONSOLIDATED_BOOK_L2.otq` and `ACC_BLV_CONSOLIDATED_BOOK_1H.otq` bind **two** securities
to one `OB_SNAPSHOT` root via two `ROOT_BIND_SECURITY` lines — this is confirmed correct
behavior per `Bound_Unbound_Symbols.htm`: "If you bind a list of symbols to a node, then all
of the nodes above the bound node are cloned once per symbol"; since `OB_SNAPSHOT` is itself
the bound node with no upstream nodes, it is the equivalent of an implicit `PASSTHROUGH`
cloned per bound symbol and fed into one shared `OB_SNAPSHOT` — i.e., the two securities'
book levels genuinely are merged into a single consolidated book, exactly as
`ACC_BLV_CONSOLIDATED_BOOK_1H.otq`'s own comment assumed. No file exercises `SIDE`,
`BOOK_DELIMITERS`, or `SHOW_NUM_ORDERS_AT_LEVEL`, all of which are real and could be useful
for one-sided-book or per-order-count use cases.

### OB_SNAPSHOT_FLAT (`OB_SNAPSHOT_FLAT.htm`, Type: Aggregation)
Real params: similar to `OB_SNAPSHOT` but output shape is one flat tick per bucket with
`BID_PRICE1..N`/`ASK_PRICE1..N` etc. fields, plus `MAX_INITIALIZATION_DAYS`,
`STATE_KEY_MAX_INACTIVITY_SEC`, `SIZE_MAX_FRACTIONAL_DIGITS`. Usage: `JOINWITHAGREGATION.otq`
uses `OB_SNAPSHOT_FLAT(BUCKET_INTERVAL=5,MAX_LEVELS=2)` and then references its flattened
`ASK_SIZE1`/`ASK_PRICE1`/`BID_PRICE1` fields from the downstream aggregation list — correct
and idiomatic, since `JOIN_WITH_AGGREGATED_WINDOW`'s inner `AGGREGATION` list needs simple
scalar fields to aggregate, which the flat form provides directly (vs. `OB_SNAPSHOT`'s
one-tick-per-level output).

### ADD_FIELD (`ADD_FIELD.htm`, Type: Transformer)
Real params: `FIELD` (name [+ type]), `VALUE` (expression). Usage:
`VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq`:
`ADD_FIELD(FIELD=BUCKET_TYPE,VALUE="\"PER_MINUTE\"")` / `..."VOLUME_4000\"")` — correct
string-literal tagging pattern (the escaped inner quotes make `VALUE` a quoted-string
expression per the doc's own string-literal example `ADD_FIELD (STRING1, "MyString")`).

### RENAME_FIELDS (`RENAME_FIELDS.htm`, Type: Transformer)
Real params: `RENAME_FIELDS` (comma-separated old=new pairs), `USE_REGEX`, `FIELDS_TO_SKIP`.
Usage: `VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq`:
`RENAME_FIELDS(RENAME_FIELDS="VWAP.VALUE=VWAP,TW_AVERAGE.VALUE=TW_AVERAGE")` — correct,
simple non-regex form. `USE_REGEX`/`FIELDS_TO_SKIP` unused but would be handy for the
generic "strip source-name prefixes after a JOIN" pattern the docs themselves give as an
example (`left\.(.*)=\1,right\.(.*)=\1`).

### WRITE_TO_ONETICK_DB (`WRITE_TO_ONETICK_DB.htm`, Type: OutputAdapter)
Real params: `PROPAGATE_TICKS`, `CONTEXT`, `DATABASE`, `DATE`, `OUT_OF_RANGE_TICK_ACTION`,
`SYMBOL_NAME_FIELD`, `TICK_TYPE_FIELD`, `TIMESTAMP_FIELD`, `CORRECTION_TYPE_FIELD`,
`KEEP_SYMBOL_NAME_AND_TICK_TYPE`, `KEEP_TIMESTAMP_FIELD`, `APPEND_MODE`,
`REPLACE_EXISTING_TIME_SERIES`, `ALLOW_CONCURRENT_WRITE`, `USE_CONTEXT_OF_QUERY`,
`PRESERVE_FIELD_ORDER`. Usage: `PASSTHROUGH_SIZE_FILTER.otq`:
`WRITE_TO_ONETICK_DB(DATABASE=MYDB,DATE=20031201)` — minimal but correct/sufficient; relies
on defaults for everything else (`OUT_OF_RANGE_TICK_ACTION=IGNORE`, `PROPAGATE_TICKS=true`,
`APPEND_MODE=false` i.e. creates a fresh single-day archive). Note the docs' significant
caveat that actually writing requires the target DB to be defined in
`locator.server`/`one_tick_config.txt` and access-controlled — none of that is expressible
inside the `.otq` file itself, so a `WRITE_TO_ONETICK_DB` node succeeding is also contingent
on server-side configuration outside this file's scope.

### PER_TICK_SCRIPT (`PER_TICK_SCRIPT.htm`, Type: Transformer) — see Section 4 for the full MAG7 correction
Real params: only `SCRIPT` (string). Usage: `constantvolumebucketend.otq` /
`VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq`'s crossing-detector scripts, and
`MAG7_SIZE_MA_15_200_CROSSOVER.otq`'s EMA/crossover script. All three correctly use
`static long/double LOCAL::NAME = <init>;` for persistent per-tick-instance state — this
syntax is confirmed byte-for-byte against `PER_TICK_SCRIPT.htm` Example 5a
(`static double LOCAL::VOLUME = 0.0;`). All three also correctly put every declaration
before any executable statement, matching the doc's explicit requirement: "All variables
must be declared before accessing them, and variable declarations must be at the beginning
of the script."

### DECLARE_STATE_VARIABLES / STATE:: (`DECLARE_STATE_VARIABLES.htm`, `StateVariables.htm`)
Not used by any file in this folder (all state in the corpus is `PER_TICK_SCRIPT`
`LOCAL::` script-local state, not graph-visible `STATE::` variables). Documented here only
because it's directly relevant to the Section 4 correction about array/rolling-window state
— `TICK_LIST`/`TICK_SET`/`TICK_DEQUE` state variables (declarable either via
`DECLARE_STATE_VARIABLES` at `STATE::` scope, or as `static` non-primitive locals directly
inside `PER_TICK_SCRIPT`, confirmed by `PER_TICK_SCRIPT.htm` Example 5b) are the real
mechanism for a true sliding-window collection, and none of the sample files use them.

### JOIN (`JOIN.htm`, Type: Join)
Real params: `JOIN_CRITERIA`, `JOIN_TYPE` (`INNER`/`LEFT_OUTER`/etc.), `LEFT_SOURCE`,
`ADD_SOURCE_PREFIX` (default `TRUE`), plus the `SAMETIME_AS_EXISTING`/exact-`TIMESTAMP`
"time restriction" forms usable inside `JOIN_CRITERIA` (Section 4.1). **Now actually used**
as a real EP node by `TRD_QTE_EXACT_TIME_JOIN.otq` (Tier C, generated per the Section 4.1
correction):
```ini
NODE_1 = PASSTHROUGH
NODE_1_NAME = TRD
NODE_1_TICK_TYPE = TRD
NODE_2 = PASSTHROUGH
NODE_2_NAME = QTE
NODE_2_TICK_TYPE = QTE
ROOT = JOIN(JOIN_CRITERIA="TRD.TIMESTAMP = QTE.TIMESTAMP",JOIN_TYPE=INNER,LEFT_SOURCE=TRD)
ROOT_SOURCE =  NODE_1 NODE_2
```
Correct and idiomatic: node names `TRD`/`QTE` are required per `JOIN.htm` ("assigning a node
name to each input EP"), exact-`TIMESTAMP` equality is documented as a recognized indexed
"time restriction" alongside `SAMETIME_AS_EXISTING`, `JOIN_TYPE=INNER` drops trades with no
same-nanosecond quote, and `LEFT_SOURCE=TRD` only affects output field ordering / which side
an outer join would preserve (no effect under `INNER`). `ADD_SOURCE_PREFIX` is left at its
default `TRUE`, which is why output fields come out `TRD.*`/`QTE.*`.

### JOIN_BY_TIME / TRD_QUOTE_JOIN / PREVAILING_PRICE / VWAP / TW_AVERAGE / EXP_TW_AVERAGE / OB_VWAP
Still not actually used as standalone EP nodes by any file in this folder — `VWAP`/`TW_AVERAGE`
appear only as *sub-aggregation names inside a `COMPUTE(...)` list* (see above). Documented
here because the task brief asked to check `JOINWITHAGREGATION.otq` / `JOIN_A_TRD_AA_QTE.otq` /
`VWAP_TWAVG_MINUTE_AND_VOLUME_BUCKETS.otq` against them — see Section 4 for the
`JOIN_A_TRD_AA_QTE.otq`/`sametime_as_existing_diag.otq` "should have used `JOIN` or
`TRD_QUOTE_JOIN`" finding, which `TRD_QTE_EXACT_TIME_JOIN.otq` above is the resolution of.

---

## 4. Corrections to prior guesses

Each item: the earlier session's own hedge/uncertainty comment, then what the real docs say.

### 4.1 `sametime_as_existing_diag.otq` — "I don't have a confirmed spec citation for the raw graph XML schema"
**File's own words:** *"if your OneTick build instead requires a compiled EP-graph .otq
(DATA_SOURCE / JOIN_EF / WHERE nodes), this SQL is the reference logic to reproduce... I
don't have a confirmed spec citation for the raw graph XML schema."*

**Resolved.** There is no "graph XML schema" — Format v1 is plain INI text (Section 1), not
XML; that uncertainty was itself based on a wrong premise. More importantly, the graph-EP
equivalent of `SAMETIME_AS_EXISTING(t.TIMESTAMP, q.TIMESTAMP, 0)` is directly documented:
`JOIN.htm`'s "Performance notes" section explicitly lists `SAMETIME_AS_EXISTING` as one of
the two supported "time restriction" functions usable straight inside a `JOIN` EP's
`JOIN_CRITERIA` parameter, giving almost this exact example: *"Join trades with the latest
quote that arrived at least 15 milliseconds ago from the same exchange:
`SAMETIME_AS_EXISTING(TRD.TIMESTAMP, QTE.TIMESTAMP, 15) AND TRD.EXCHANGE=QTE.EXCHANGE`."*
The correct graph-based reproduction of `sametime_as_existing_diag.otq` is:
```ini
NODE_1 = PASSTHROUGH
NODE_1_NAME = TRD
NODE_1_TICK_TYPE = TRD
NODE_2 = PASSTHROUGH
NODE_2_NAME = QTE
NODE_2_TICK_TYPE = QTE
ROOT = JOIN(JOIN_CRITERIA="SAMETIME_AS_EXISTING(TRD.TIMESTAMP,QTE.TIMESTAMP,0)",JOIN_TYPE=INNER)
ROOT_SOURCE =  NODE_1 NODE_2
```
(node names `TRD`/`QTE` are required by `JOIN.htm`: "assigning a node name to each input EP
of the JOIN event processor"). If the actual intent is simply "attach the prevailing quote
to every trade" (rather than diagnosing edge cases), `TRD_QUOTE_JOIN.htm`'s purpose-built EP
is the more idiomatic choice: `TRD_QUOTE_JOIN(QUOTE_DELAY=0,GO_BACK_TO_FIRST_QUOTE=<N>)`,
with node name `QTE` required on the quote branch. Either way, this closes the gap the
earlier session flagged as unresolved.

### 4.2 MAG7 files — PER_TICK_SCRIPT array/state uncertainty
**File's own words (`MAG7_SIZE_MA_15_200_CROSSOVER.otq`, `ROOT_COMMENT`):** *"the two
confirmed PER_TICK_SCRIPT examples I had to work from only showed scalar static state (no
arrays), so I could not verify array/ring-buffer syntax for a literal sliding-window SMA...
Fixed per your ScriptParser error: all declarations... now sit before any executable
statement -- this language enforces C89-style decls-before-code."*

**(a) `LOCAL::` syntax — CONFIRMED exactly as written.** `static double LOCAL::EMA15 = 0.0;`
matches `PER_TICK_SCRIPT.htm` Example 5a verbatim. `LOCAL::` variables are script-only
(don't become tick fields), and `static` gives them persistence across ticks — both
confirmed by the doc text directly above that example.

**(b) Array/rolling-window state — CONFIRMED SUPPORTED, but not via a raw array type.**
There is no primitive fixed-size array type for `LOCAL::` variables (confirmed: primitive
`LOCAL::` types are limited to `long, ulong, double, decimal, string, msectime, nsectime`).
However, `PER_TICK_SCRIPT.htm` Example 5b explicitly shows **non-primitive static local
variables** are supported: `static TICK_LIST LOCAL::list;`, `static TICK_SET LOCAL::S(...)`,
`static TICK_SET_UNORDERED LOCAL::SU(...)`. `TICK_DEQUE` (documented in `StateVariables.htm`)
additionally supports `POP_FRONT()`/`POP_BACK()`, which makes it the natural container for a
true fixed-size sliding window: push each new value with `PUSH_BACK`, pop the oldest with
`POP_FRONT` once `GET_SIZE()` exceeds N, and maintain a running sum incrementally (or
iterate to recompute). So the file's stated uncertainty is resolved: a literal
trailing-N-tick SMA **is** achievable in `PER_TICK_SCRIPT`, just via `TICK_DEQUE`/`TICK_LIST`
rather than a raw array.

**(c) C89-style decls-before-code — CONFIRMED, not a guess.** `PER_TICK_SCRIPT.htm`: "All
variables must be declared before accessing them, and variable declarations must be at the
beginning of the script." The file's fix was correct and is now doc-backed rather than
inferred from a compiler error message alone.

**(d) Simpler built-in alternative — YES, one exists, and it's a better fit than either the
EMA script or a hand-rolled `TICK_DEQUE` SMA.** The daily `AVERAGE(...)` node
(`NODE_2`) already produces one tick per trading day. Since the file's stated intent
("15-day / 200-day moving average") is a literal trailing-N-day arithmetic mean, not
specifically an EMA, the idiomatic built-in solution is to feed `NODE_2`'s daily output into
**two more `AVERAGE` nodes with `BUCKET_INTERVAL_UNITS=TICKS` and `IS_RUNNING_AGGR=true`**:
```ini
NODE_3 = AVERAGE(BUCKET_INTERVAL=15,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=true,INPUT_FIELD_NAME=DAILY_AVG_SIZE,OUTPUT_FIELD_NAME=MA_15)
NODE_4 = AVERAGE(BUCKET_INTERVAL=200,BUCKET_INTERVAL_UNITS=TICKS,IS_RUNNING_AGGR=true,INPUT_FIELD_NAME=DAILY_AVG_SIZE,OUTPUT_FIELD_NAME=MA_200)
```
`AggregationParams.htm`'s `IS_RUNNING_AGGR`/`BUCKET_INTERVAL_UNITS=TICKS` combination is
documented to produce exactly a sliding window of the last N *ticks* (here, N daily bars) —
a genuine trailing-N-day SMA with zero hand-written script. The crossover flag itself
(`CROSS_SIGNAL`) would still need a small `PER_TICK_SCRIPT` or `ADD_FIELD`/state-variable
comparing `MA_15[-1]`/`MA_200[-1]` history-indexed fields (confirmed available via the
general "history index" pseudo-field mechanism in `Pseudo-fields.htm` — `TIMESTAMP[-3]`
style indexing applies to ordinary fields too per multiple EP docs), but the moving-average
computation itself does not need `PER_TICK_SCRIPT` at all. This is a genuine simplification
opportunity, not just a correctness fix — flag it as such if regenerating this file.

Separately, the comment *"LOCAL:: state resets per symbol since OneTick runs one graph
instance per bound SECURITY"* is confirmed accurate for this file's specific setup: since
`MAG7_SIZE_MA_15_200_CROSSOVER.otq` lists its 7 tickers as plain (unbound) `SECURITY` lines,
`Bound_Unbound_Symbols.htm` confirms "the whole query is cloned per symbol and each copy of
the query runs independently" — so yes, each symbol gets its own independent
`PER_TICK_SCRIPT` instance and thus independent `LOCAL::` state, exactly as assumed.

### 4.3 MERGE `..IF` syntax
No file admitted uncertainty about this in-text, but the task brief asked for exact
confirmation. Resolved in full in Section 2.3 — `..IF`/`..ELSE` is a general
named-output-branch selector for any `Type: Filter` EP with two branches (confirmed on
`CORRECT_TICK_FILTER.htm`; extended to `WHERE_CLAUSE` by corpus usage since `WHERE_CLAUSE`
shares `Type: Filter` but its own doc page doesn't spell out the branch names — a doc gap,
not a file error).

### 4.4 `VERIFY_DEMO_L1_AA.otq` — `ROOT = SQL(QUERY="...")` and `SECURITY = LOCAL`
Neither of these was flagged with a hedge comment in the file itself, but both are
unconfirmed/likely wrong:
- **`SQL` as an EP name:** No `SQL.htm` exists anywhere in `ep_guide/EP/`. Every other
  SQL-bearing file in the corpus uses the real, confirmed mechanism instead — a
  `TYPE = SQL` section with an `SQL = SELECT ...` key at the section level (Section 1.4),
  not an EP node called `SQL`. Treat `ROOT = SQL(QUERY=...)` as unverified and likely
  invalid; use `TYPE = SQL` / `SQL = ...` instead.
- **`SECURITY = LOCAL`:** Every other `SECURITY` line in the corpus (92/95 lines, see
  Section 1.2) has the `<DB>::<SYMBOL> <date>` shape. `SECURITY = LOCAL` with no `::` and no
  trailing date breaks that pattern and is most likely a truncated/malformed line from the
  original (Tier C-equivalent, no app_version) authoring session rather than an intentional
  alternate form.

### 4.5 Time encoding in `PASSTHROUGH_SIZE_FILTER.otq` / `VERIFY_MYDB.otq` / `VERIFY_DEMO_L1_AA.otq`
Not flagged by the files themselves, but worth surfacing: `start`/`end` values like
`UT1070222400.0.0` deviate from the `YYYYMMDDHHMMSSmmm` form used in every single Tier-A
(GUI-confirmed) file. No doc page in `ep_guide/EP/` addresses `_meta` time encoding at all
(it's outside the EP guide's scope), so this can't be confirmed or refuted from the
available docs — flagged as an open question in Section 5, but treat the standard
`YYYYMMDDHHMMSSmmm` form as the safe default.

---

## 5. Gaps / open questions

These remain unresolved by the available documentation (`ep_guide/EP/*.htm`); listed
honestly rather than guessed at:

1. **`PARAMETER = NAME value` / `$NAME` substitution** — used correctly and consistently by
   Tier-A/D files (`OIL_CONSOLIDATED_BOOK_L2.otq`, `ACC_BLV_CONSOLIDATED_BOOK_1H.otq`), but
   no page in this doc set documents the declaration or substitution syntax itself. Confirmed
   by file usage only.
2. **Format v2** (`SHOW_DB_LIST.otq`'s `version=2` / `[section.event_processors.N]` layout) —
   no app_version tag, no corroborating file, and no doc page describing it. Unknown whether
   it's a genuinely independent, loadable serialization or an artifact specific to whichever
   tool wrote that one file.
3. **`ROOT_BIND_SECURITY = eval(...) 0 No`** — the literal trailing token `No` is inferred
   (Section 2.2) from file structure and naming, not confirmed by any doc page's literal
   syntax description.
4. ~~**`UT<seconds>.0.0` time encoding**~~ — **RESOLVED (2026-08-31, via Tier E):**
   confirmed valid, see Section 1.3. `docs\otqs\excel_regular.otq` carries a genuine Tier-A
   `app_version` tag and uses this exact form.
5. ~~**Default output attribute name (`VALUE`)**~~ — **RESOLVED (2026-08-31, via Tier E):**
   confirmed. `docs\otqs\AGGREGATION_BASIC_EXAMPLES.otq`'s `[STAT1]` (`TYPE = CHAIN`) does
   `ADD_FIELD(FIELD=RANGE,VALUE="HIGH.VALUE-LOW.VALUE")` and
   `RENAME_FIELDS(RENAME_FIELDS="AVERAGE.VALUE=AVERAGE,MEDIAN.VALUE=MEDIAN")` directly off a
   `COMPUTE(COMPUTE="AVERAGE,MEDIAN,HIGH,LOW",...)` node — the `.VALUE` default output
   attribute name is real, not just plausible.
6. **`ROOT = SQL(QUERY="...")`** — no supporting doc page found; likely invalid, but this
   doc set can't positively disprove it (the EP catalog page list may simply be incomplete
   for this build, e.g. blocked/renamed pages such as the one `SQL.htm` fetch attempt that
   returned an unrelated verification-wall page rather than a clean 404).
7. **History-indexing on ordinary fields** (e.g. hypothetical `MA_15[-1]` for the MAG7
   crossover rewrite in 4.2d) — confirmed for `TIMESTAMP`/`TIMESTAMP_PSEC` specifically via
   `Pseudo-fields.htm`, and JOIN/aggregation docs mention `PRICE[-1]`-style indexing in
   passing, but no single page in this set gives a complete, EP-by-EP list of which fields
   support negative/positive history indexing outside `PER_TICK_SCRIPT`'s own examples
   (`SIZE[-1]`, `SIZE[1]`). Treat as very likely supported (multiple independent doc pages
   assume it) but not exhaustively confirmed for every EP context.
8. **`QUERY_ENTRY_FLAG`** (Section 1.5, `TYPE = CHAIN` sections) — no doc page in
   `ep_guide/` describes it. Every Tier-E sample's flag count matches its `QUERY = ` stage
   count and every value seen is `1`; a per-stage enabled/breakpoint toggle is the plausible
   reading but unconfirmed.
9. **`version=2` format, `ROOT_BIND_SECURITY = ... No`, `ROOT = SQL(...)`** — checked against
   the ~90-file Tier-E corpus (2026-08-31) specifically looking for corroborating usage;
   found none. Still open; Tier E did not settle these three (items 2, 3, 6 above stand as
   originally written).

**On Tier E coverage:** the `docs\otqs\*.otq` cross-check (2026-08-31) was targeted at this
file's existing open questions and at the two `.otq` files added to this folder after the
prior pass (`TRD_QTE_EXACT_TIME_JOIN.otq`, `MAG7_SIZE_MA_15_200_CROSSOVER_SMA.otq`) — it was
not an exhaustive EP-by-EP re-audit of the whole corpus. Treat any EP-catalog entry in
Section 3 not explicitly marked as Tier-E-checked as still resting only on Tiers A–D.
