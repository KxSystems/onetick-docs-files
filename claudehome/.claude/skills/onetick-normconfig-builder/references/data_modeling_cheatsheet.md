# OneTick Data Modeling — Cheat Sheet

Distilled from `datamodeling.html`. Covers the conventions that govern
*what* a normconfig should produce (field names, tick types, corrections
vs. modifications, compression), complementing
`dsl_cheatsheet.md` which covers *how* to write the DSL itself. Verify
anything unfamiliar or high-stakes against the full doc.

## Symbols & tick types

- OneTick symbol = vendor symbol, by default. **Don't translate/remap
  symbols on the fly** just because the vendor symbology looks unwieldy —
  translation errors permanently corrupt the data, and OneTick's
  symbology-mapping feature exists precisely so translation happens at
  query time, not load time. Only override the symbol (`symbol` statement)
  when the vendor's own symbol genuinely violates symbol-forming rules or
  the same vendor uses inconsistent symbols for what's clearly the same
  instrument across data types.
- Symbol charset: upper/lowercase letters plus
  `. , : / \ _ ? ! # = - (space) @ $ % ^ & * ( )` — no consecutive colons,
  no leading/trailing spaces. Tick types follow the same rules minus the
  dash. `len(symbol) + len(tick_type) <= 255`.
- Tick type naming is conventional, not arbitrary — see "Conventional
  tick types" below. Using the standard names (TRD/QTE/BBO/DAY/IDX/IND/
  MKT/ERR) matters because many built-in event processors assume them
  (e.g. something that cross-references QTE and TRD for a symbol expects
  literally those tick-type names).

## Field naming & types

- Field names: uppercase A-Z, digits, `_`, `.` — lowercase is tolerated in
  analytics but not recommended, and normconfig/API don't enforce the
  case rule (fields are silently upper-cased for you, so don't worry
  about it in normconfig — just don't rely on lowercase surviving).
  Max 127 chars, max 32,767 fields per tick descriptor.
- Types available in normconfig specifically (subset of the full type
  system): `byte int long double decimal128 string msectime nsectime
  timeoffset` (+ `short uint ulong varstring matrix` per
  `normalizationformat.html`'s own field-statement list — cross-check if
  in doubt).
- `msectime`/`nsectime`: 0 is treated as "no value" (shows as empty in
  QueryDesigner/OneTickDisplay) — don't be alarmed by a null-looking 0,
  but also don't accidentally emit a real epoch-0 timestamp expecting it
  to display as a normal date.
- `double`/`decimal128`: NaN is "no value", not 0 — `( nan )` in
  normconfig.
- `timeoffset`: milliseconds since GMT midnight — use when the vendor
  sends only a time-of-day with no date (e.g. "10:30").

## Tick descriptor & field properties

Set via `descriptor_property` / `field_property` statements in normconfig
(see `dsl_cheatsheet.md`). The ones that matter most for normconfig work:

- **`PRIMARY_KEY`** — fields (must include TIMESTAMP) that identify a
  tick for transparent modification-on-resubmit. Lets an idempotent
  reload of the same dataset update-in-place rather than duplicate.
  Without it, resubmitting is just more inserts.
- **`MATCH_METHOD`** / **`CORRECT_METHOD`** — the tick-descriptor-level
  form of what normconfig's `matchmethod`/`correctmethod` statements
  configure. If you're troubleshooting why a correction isn't matching
  and the normconfig looks right, check whether something else set a
  conflicting property at the API/descriptor level.
- **`COMPRESSION_GROUPS`** — descriptor-level equivalent of the
  compression-id argument on `field` statements.

## Compression groups

- Default: each field compresses on its own. Group fields with the
  `compression_id` argument on `field` statements (or via
  `COMPRESSION_GROUPS`) when a *set* of fields has few unique joint
  values together — e.g. a trade-condition code that's usually paired
  with a specific exchange field.
- **Disable compression (id 0)** for near-unique fields: sequence
  numbers, trade/order IDs, fine-grained timestamps. Compressing these
  wastes cycles for no benefit.
- **Do compress** price and size fields (individually, not usually
  grouped with each other).
- A compression group's uncompressed size must stay under 32K; a string
  field alone larger than that can't be compressed even solo.
- Adding a redundant constant-valued field to a tick for user convenience
  is cheap — it compresses to ~nothing once grouped, so don't avoid
  useful descriptive fields (e.g. `enum_src_id`, `bond_type`) out of
  storage-cost worry.

## Corrections vs. modifications — this distinction matters

- **Modifications**: a later operation changes what's true about a
  *prior submission* (fixing a loading mistake, adding out-of-order
  historical data). Not part of the normal data stream.
- **Corrections**: the *vendor's own data stream* tells you a previously
  reported event was wrong (bad price/size) or should be voided
  entirely (cancellation). This is normconfig's `insert`/`cancel` +
  `matchmethod`/`correctmethod` territory.
- **Critical conceptual trap**: a message saying "this order was
  cancelled" is USUALLY NOT a correction, even though the word "cancel"
  appears. An order cancellation means the order existed and was validly
  removed *later* — treating it as a correction would make the order
  vanish retroactively from historical queries that span the time it was
  live, corrupting historical book reconstructions. Reserve
  cancel/correction semantics for cases where the vendor is saying the
  original report was **erroneous**, not cases where a real entity's
  state legitimately changed over time. (For trade cancels like the
  FINRA TRACE case — "this trade report was voided" — correction
  semantics ARE correct, because the trade report itself is being
  retracted, not describing a subsequent legitimate state change.)
- Any series using corrections/cancellations MUST carry `DELETED_TIME`
  (msectime, or nsectime if the DB's `TICK_TIMESTAMP_TYPE=NANOS`) and
  `TICK_STATUS` (int), both initialized to 0 — this is a hard loading
  requirement, not a style preference. (Already called out in
  `dsl_cheatsheet.md`; repeated here because it's easy to forget when
  you're deep in field-mapping and it'll fail to load without it.)
- By default, a correction tick replaces the matched tick outright
  (`correctmethod copy`). Only reach for `copy_fields` /
  `copy_existing_fields` / `copy_non_default_fields` when the vendor's
  correction messages are genuinely partial (don't carry a full
  restatement of the trade).

## TICK_STATUS values (for series using corrections/modifications)

| Value | Meaning |
|---:|---|
| 0 | default |
| 1 | deleted tick |
| 2 | updated tick |
| 3 | INSERT_CORRECTED |
| 4 | tick that has been cancelled |
| 5 | tick that has been corrected |
| 6 | new correction tick |
| 7 | new cancellation tick |
| 8 | INSERT |
| 9 | INSERT_AT_CORRECTION_TIME |
| 10 | CANCEL_REQUEST |
| 11 | CORRECT_REQUEST |
| 12 | failed cancellation |
| 13 | failed correction |
| 14 | failed insert corrected (NYSE TAQ loader only) |
| 16 | interim book snapshot (internal; safe to ignore) |
| 28 | end of hidden intermediate-tick group (internal; safe to ignore) |
| 31 / 32 / 33 | Z / B / E ticks (order-book state markers — see PRL section of full doc if you're modeling depth data) |

You generally don't *set* most of these yourself in a normconfig — just
initialize `TICK_STATUS` to 0 and let the loader manage transitions
through `insert`/`cancel` processing. Useful mainly for interpreting
what you see later in loaded data or debugging why a correction didn't
apply as expected.

## Data quality events

OK / STALE / MISSING / PATCHED / QUALITY_*_STITCHING_WITH_RT — these
describe the health of a symbol's feed (gaps, failover, etc.), separate
from the tick data itself. **Not submittable via normalization
configuration** — they come from collector-level `report_security_status`
/ `report_service_status` calls, so if a user asks you to make a
normconfig "report a data quality status," that's the wrong layer; say
so rather than trying to fake it with an ordinary field.

## Conventional tick types — field-naming targets to aim for

Match these so standard event processors work without extra config
(`RENAME_FIELDS` etc.). If a vendor spec uses different field names for
the same concept, alias to these in the field mapping rather than
inventing your own:

- **TRD** (trades): needs `PRICE` (double), `SIZE` (numeric). Filter out
  zero-price and zero-size messages that don't represent real trades
  (recaps, open/close indications) — route those to `MKT` instead if
  they carry meaningful info, or drop them. Exception: spread markets,
  where zero/negative prices are legitimate.
- **QTE** or **BBO** (quotes): needs `ASK_PRICE`, `BID_PRICE`, `ASK_SIZE`,
  `BID_SIZE` (all double/numeric). Quotes don't normally use corrections.
  For multi-participant feeds (CQS-style, one quote per venue/market
  maker), store the per-participant field (SOURCE/EXCHANGE/PARTICIPANT/
  MMID) and let `VIRTUAL_OB`/`OB_SNAPSHOT` analytics consolidate — don't
  try to compute an overall best-quote yourself in the normconfig unless
  the vendor doesn't separately provide one. If the vendor *does*
  provide a computed overall best quote, prefer storing that (as BBO)
  over deriving your own — it's authoritative and faster to use.
  Partial/incremental quote updates need `temp`-based forward-filling,
  same idiom as trades (see `dsl_cheatsheet.md`'s temp/after section).
- **DAY** (low-frequency summary fields: daily open/close/volume, etc.):
  union-of-fields schema, emit a new tick whenever any relevant field
  updates, consider forward-filling the rest. In real-time loaders, DAY
  data often arrives via snapshot — remember the `[s]` type modifier or
  it'll be silently skipped. Consider a separate low-frequency DB
  (accelerator-backed) rather than the main high-frequency archive if
  volume is low and query patterns are simple.
- **IDX** (index levels): `PRICE` only, no `SIZE` — if a feed also gives
  index bid/ask, add `ASK_PRICE`/`BID_PRICE`. Keep separate from TRD
  because a sizeless/empty-SIZE "trade" tick breaks trade sanity checks.
- **IND** (indicative quotes): single price/size, optionally
  `BUY_SELL_FLAG` for side.
- **MKT** (market conditions/events — halts, session state changes,
  limit-violation alerts): no fixed schema, but include a string `TYPE`
  field describing the condition. Market-wide (non-symbol-specific)
  conditions can go under a shared synthetic symbol (e.g.
  `MARKET_ALERT`) rather than one series per instrument, since many tiny
  series hurt storage-system performance — this is the same pattern used
  for the FINRA market-breadth/sentiment synthetic symbols
  (`N:FINRA.ALL` etc.) in the FINRA TRACE build.
- **ERR** (maintenance/error data): arbitrary schema for capturing
  problem messages the loader couldn't otherwise process — always also
  emit a warning/error log, don't rely on ERR ticks alone for visibility.

## Market depth / order book (PRL) — pointer, not distilled here

If a future feed is a full order book (not flat trade/quote updates),
that's a materially different modeling problem: price-level-keyed ticks
(`[k]` field modifier), Z/C/z tick conventions, tick grouping, and
several dedicated tick-descriptor properties (`PRICE_NOT_KEY`,
`BUY_SELL_FLAG_NOT_KEY`, `DELTA_VALUE_SUPPORT`, `OLD_ORDER_ID`,
`BOOK_DEPTH`), plus two common vendor representations (positional books
vs. size-change/OB) with very different normconfig approaches. This
cheat sheet doesn't distill that part — go read `datamodeling.html`
sections "Market depth data modeling" through "Size change
representation (OB)" directly if you hit an order-book feed; it's
substantial enough that summarizing it here would lose the detail you'd
actually need.

## Non-order-book stateful series with state keys

Some non-book time series still carry "state" that needs to persist
across days (not just books). If you're building one of these, the full
doc's "Non-order book time series with state keys" and "Carrying state
of time series across days" sections cover the required empty-state /
state-tick / state-end-tick indicator conventions (TICK_STATUS 16/28/31,
or the field-property equivalents `EMPTY_STATE_INDICATOR`/
`STATE_TICK_INDICATOR`/`STATE_END_TICK_INDICATOR`) and the loader
parameters that control day-to-day carryover
(`LOADER.STATE_COPYOVER_EXPIRATION`, `FETCH_INITIAL_STATE_IN_LOADER`).
Not distilled in depth here — go to the full doc if this applies.
