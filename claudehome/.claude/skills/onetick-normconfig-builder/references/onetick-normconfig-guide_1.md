# OneTick Normalization Config (normconfig) Building Guide

This document describes how to build OneTick normalization configuration
files (`normconfig`, `exch_config`, `field_dictionary`) from a vendor
market-data wire-protocol specification — for example ICE Consolidated
Feed CTF Wire Protocol docs, FINRA TRACE dissemination specs, or similar
exchange/vendor feed documentation.

It combines: the build workflow, a distilled reference for OneTick's
normalization DSL syntax, and a distilled reference for OneTick's data
modeling conventions. It is meant to answer questions like "how do I
build a normconfig for feed X," "what does `matchmethod` do," "how should
I name fields for a trade series," or "why is my correction not
matching."

---

## 1. Ground rule: don't guess DSL syntax or modeling conventions

OneTick's normalization DSL (the `type`/`field`/`temp`/`matchmethod`/etc.
statement language) and its data-modeling conventions (field naming,
tick types, corrections vs. modifications, compression) are easy to
misremember in ways that look plausible but are wrong — invented format
specifiers, double-counted timestamp digits, wrong function arities, or
treating a state-change message as a correction are all mistakes that
have actually occurred in past normconfig builds. Two source documents
are authoritative and should be checked whenever something in this guide
doesn't fully cover the situation:

- **`normalizationformat.html`** — the DSL syntax reference (field
  expression language, statement formats, the dispatch mechanism).
- **`datamodeling.html`** — the data-modeling conventions reference
  (field/tick-type naming, corrections vs. modifications, compression,
  TICK_STATUS values, conventional schemas).

If a vendor spec's own text is ambiguous or internally inconsistent
(this has happened — see the FINRA TRACE example under "Flagged
assumptions" below), the right move is to flag the ambiguity explicitly
rather than silently picking one interpretation.

---

## 2. Build workflow

### Step 1 — Read both source documents fully before writing anything

- The OneTick normalization-format spec, for DSL syntax.
- The vendor spec (PDF/HTML data dictionary): source ID table, full
  token/field table with per-source applicability, enumerated value
  tables, and — critically — the **message processing** section (reset
  behavior, cancel/correction semantics, any packed/composite fields
  like extended trade conditions). This section is usually where the
  real design decisions live, not the token table.

### Step 2 — Identify the dispatch keys

- **Source dispatch** (which `exch_config`/`exch_def` alias a symbol
  maps to): usually a single small-integer field present on every
  message (e.g. a source-ID field). Confirm it's present across *all*
  sources/message types in the token table before relying on it alone.
- **Tick-type dispatch** (which `type` block a message falls into): look
  for an explicit message-type enum field first (e.g. a `MSG.TYPE`-style
  field) — it's usually cleaner and more exhaustive than inferring type
  from which fields exist. Only fall back to existence-based conditions
  if no such field exists.

### Step 3 — Decide on shared vs. per-source files

If multiple sources/exchanges share the same field *meanings* and differ
mainly in which fields are present (check the token table's per-source
checkmarks), don't duplicate logic per source. Build:

- One `field_dictionary.txt` (token id → alias) covering the union of
  all tokens across all sources.
- One common `*_common.normconfig` with the full field/type logic, using
  a default-fallback function for any field that isn't universal — it
  just comes back null for sources that don't send it.
- Thin per-source wrapper files that `include` the common file, named to
  match the aliases in `exch_config`'s `exch_map` statements.

Only fork logic into a per-source file when the *semantics* genuinely
differ (not just presence/absence of a field).

### Step 4 — Build field_dictionary.txt

One line per token: `"alias" <token_id>`. Don't add inline trailing
comments on the same line — the spec only documents leading content
before the quotes as ignorable, not trailing content. Put descriptions
in a separate reference table instead.

### Step 5 — Build exch_config

Must be named exactly `exch_config`. Structure:

```
version 1

field_dictionary field_dictionary.txt

exch_map <alias1>   <source_id_1>
exch_map <alias2>   <source_id_2>
...

exch_def ( get "<source_dispatch_alias>" )
```

The alias names become the normconfig filenames the loader looks for.

### Step 6 — Build the type/field logic

- Prefer conventional OneTick tick-type names and field names where
  applicable (`TRD` with `PRICE`/`SIZE`, `QTE`/`BBO` with `ASK_PRICE`/
  `BID_PRICE`/`ASK_SIZE`/`BID_SIZE`, `DAY`, `IDX`, `IND`, `MKT`, `ERR` —
  see section 4 below) so standard event processors work without extra
  `RENAME_FIELDS` config. Deviate only when the vendor's own semantics
  genuinely don't map (e.g. bond trade reporting with no quote concept,
  which is better modeled with a message-type-driven schema than the
  TRD/QTE convention).
- Use the message-type enum for the `type` condition where available.
- Pass vendor-computed derived fields (VWAP, OHLC, yield, etc.) straight
  through — don't recompute them yourself unless the spec says the
  normconfig is responsible for deriving them.
- For cancels/corrections: identify the matching pointer field(s)
  carefully. Cross-check the *narrative* message-processing section
  against the *token applicability table* — if they disagree about which
  field is the pointer, build a reconciled field that tries each
  candidate in priority order, and document the reconciliation rather
  than picking one silently.
- Before treating any "this record is void" message as a
  correction/cancellation, check it against the corrections-vs-
  modifications distinction in section 4 — a message describing a real
  entity's later, legitimate state change (e.g. an order being cancelled
  after having genuinely existed) is NOT a correction, even if the
  vendor's field is literally named "cancel." Getting this wrong makes
  valid historical data vanish from queries that span the earlier time
  window.
- For packed/composite integer fields (e.g. multi-position condition
  codes read digit-by-digit): decode with
  `( mod ( floor ( / value 10^n ) ) 10 )` for position `n` from the
  right, and double-check right-to-left vs. left-to-right reading
  direction against the spec's own worked example before trusting it.
- For timestamps built by concatenating a date field and a packed
  time-of-day field: watch for double-counting sub-second digits if you
  use both `%q` and `%J` in the same format string — `%J` alone covers
  the full sub-second window (up to 9 digits); pad the *string* with
  zeros if you don't have full nanosecond precision, don't add another
  format specifier.
- Always define `deleted_time`/`tick_status` (initialized to 0) on any
  tick type that participates in cancel/correction matching — this is
  required for the data to load at all, not optional.
- Give unique/near-unique fields (sequence numbers, trade IDs,
  fine-grained timestamps) compression id 0 (disabled); group condition-
  code-style low-cardinality fields together for better compression.

### Step 7 — Flag assumptions; don't silently resolve ambiguity

Any time the vendor spec is internally inconsistent, underspecified, or
a judgment call is required to proceed (matching pointers, timestamp
formats, whether a token applies where the table doesn't say, message
types with no documented token set), write it down clearly at the point
of use and surface it in the accompanying documentation. Don't quietly
pick the interpretation that looks cleanest.

### Step 8 — Sanity-check before delivering

Run automated checks, not just visual review:
- Parenthesis balance across the whole file (excluding comment lines).
- Every alias referenced in a field-access function actually exists in
  `field_dictionary.txt`.
- Every `type` statement is accounted for and none accidentally shadow
  each other (non-inclusive types stop evaluation — make sure that's
  intended).

### Step 9 — Deliverables

- `field_dictionary.txt`
- `exch_config`
- `*_common.normconfig` + per-source wrapper `.normconfig` files
- A token reference table (token → alias → type → per-source
  applicability), generated from the vendor spec's token table
- A design-decisions doc covering the shared-vs-per-source rationale and
  the flagged-assumptions list from Step 7

---

## 3. DSL syntax reference

### File-level statements

- `date start end` — effective date range (YYYYMMDD, or 0/99999999 for
  all-time). Required at least once per normconfig file. Ranges must
  not overlap.
- `include path` — splices another file's contents in place. Used to
  share logic across per-source normconfig files.
- `field_dictionary path` — (in `exch_config` only) loads token-id →
  alias mappings; inherited by every normconfig the dispatch routes to.
  File format: one `"alias" <numeric_id>` pair per line.

### exch_config (dispatch file — must be named exactly `exch_config`)

```
version 1

field_dictionary <path>

exch_map <alias> <exchange_id>      # repeat per source
...

exch_def ( expression )             # repeat; first non-null result wins
exch_def ( expression )
```

`exch_def` expressions run in order against the first image/recap
message for a symbol; the first non-null result is the "exchange." The
loader then looks for a normconfig file named after the matching
`exch_map` alias. If `exch_config` is missing entirely, the loader
defaults to using raw field id 4 from the image as the exchange.

### type statement

`type [modifiers] NAME = ( condition )`

Evaluated in file order; first TRUE condition wins (unless `[i]`
inclusive modifier is set, in which case evaluation continues to later
`type` statements too). Modifiers: `i` = inclusive, `s` = apply to
snapshot/image messages too (normally types skip images), `q` = skip
quality messages. A `type` with no `field` statements and no modifiers
is an "ignore" type — matching it produces no tick and stops further
type evaluation, which is useful as a catch-all/safety-net.

### field statement

`field [modifiers] name fieldtype [compression_id] = ( expression )`

Types: `int`, `short`, `byte`, `long`, `uint`, `ulong`, `double`,
`string[N]` (default N=64), `varstring`, `msectime`, `nsectime`,
`decimal128`, `timeoffset`, `matrix`. `[k]` modifier = price-level key
field (for order-book/PRL series). Field names are uppercased in the DB
automatically.

### temp / after statements (per-symbol state cache)

- `temp name type = ( expr )` — evaluated on every message, BEFORE type
  statements; if expr is non-null, overwrites the cache; if null, the
  cache value is UNCHANGED (this is how partial/incremental updates get
  forward-filled). Must appear before the first `type` statement.
- `after name type = ( expr )` — same idea but evaluated AFTER type
  statements (affects future ticks, not the current one).
- Read either with `( temp name )`.

### Cancel / correction machinery

- `insert = ( condition )` — tick is submitted as a **correction**.
  Requires `matchmethod`; optional `correctmethod` (default `copy`).
- `cancel = ( condition )` — tick is submitted as a **cancellation**.
  Requires `matchmethod`. If both `insert` and `cancel` are present,
  `insert`'s condition is checked first regardless of statement order.
- `matchmethod findseqnum name_in_original name_in_this_tick [max_days_look_back]`
  — both fields must be type `int`. Matches the latest tick where
  `name_in_original` equals this tick's `name_in_this_tick` value.
- `matchmethod multi_field_compare f1_orig f1_this [f2_orig f2_this ...] [max_days_look_back]`
  — a pair matches if values are equal OR the correction-side field
  carries its type's default (0 / empty string). If ALL correction-side
  fields are default, it matches ANY tick — use carefully.
- `correctmethod copy` (default, replaces whole tick) | `copy_fields f1 f2 ...`
  | `copy_existing_fields` (only non-null correction fields) |
  `copy_non_default_fields` (only non-default correction fields).
- You must explicitly define and zero-initialize `deleted_time`
  (msectime) and `tick_status` (int) on any tick type that participates
  in cancel/correction matching — required internally for the data to
  load.

### timestamp and symbol statements

- `timestamp = ( expr )` inside a `type` block overrides the tick's
  submission timestamp (expr must yield a long epoch-millisecond
  value). Only safe within the same day as the original timestamp; not
  a substitute for cancel/correction.
- `symbol = ( expr )` inside a `type` block overrides the output symbol
  per-tick. `( symbol )` always returns the original incoming symbol.

### Field expression language — most-used functions

**Access**: `get fid` (null if absent), `get_or_default fid expr` (expr
if absent), `getone fid1 fid2 ...` (first non-null), `exists fid1 ...`
(1/0), `frac fid` (parses "10 1/2" or "10.5" style fractional prices to
double), `temp name`.

**Conditions**: `value_eq fid val1 ...` (string compare), `eq/neq expr1
expr2` (string compare, nulls equal each other), `cmp fid rel value`
(numeric compare, rel ∈ eq/ne/le/lt/gt/ge), `and`, `or`, `not`,
`if cond a b`, `switch key default [k1 v1] [k2 v2] ...`.

**Strings**: `strcat e1 e2 ...`, `substr expr index [length]`,
`strsub expr old new`, `token expr index sep` (negative index counts
from the end), `trim expr`, `upper expr`, `strlen expr`,
`regex_matches/regex_extract/regex_replace`.

**Math**: `+ - * /` (double arithmetic), `mod expr1 expr2` (int64
remainder), `floor expr`, `ceil expr`, `abs expr`. Digit-decoding idiom
for packed integer condition codes: `( mod ( floor ( / value 10^n ) ) 10 )`
extracts the digit at position `n` counting from the right, 0-indexed.

**Time**: check the spec's field description before converting — if it
already says "UNIXTimestamp.milliseconds," store it directly, don't run
it through `time()`/`dtime()` again.
- `time expr format timezone` → long epoch-ms (`msectime` field).
- `nsectime expr format timezone` → long epoch-ns (`nsectime` field).
  Format specifiers: `%Y %y %m %d %H %M %S` as usual, `%q` = milliseconds
  (3 digits), `%J` = nanoseconds (up to 9 digits, covers the full
  sub-second range on its own — don't stack `%q` and `%J` in the same
  format string).
- `time_format expr format [timezone]` → string, same specifier set.
- `dtime expr` — expects a *double* Unix-seconds value, returns
  epoch-ms long (×1000 if your source is integer seconds).

---

## 4. Data modeling conventions reference

### Symbols & tick types

OneTick symbol = vendor symbol, by default. Don't translate/remap
symbols on the fly just because the vendor symbology looks unwieldy —
translation errors permanently corrupt the data; OneTick's
symbology-mapping feature exists precisely so translation happens at
query time, not load time. Tick type naming is conventional (see below)
because many built-in event processors assume the standard names.

### Field naming & types

Field names: uppercase A-Z, digits, `_`, `.` — fields are silently
upper-cased regardless of what case you write in normconfig. Max 127
chars, max 32,767 fields per tick descriptor. `msectime`/`nsectime`: 0
means "no value." `double`/`decimal128`: NaN means "no value," not 0.
`timeoffset`: milliseconds since GMT midnight, for vendor fields that
carry only a time-of-day with no date.

### Compression groups

- Default: each field compresses on its own.
- **Disable compression (id 0)** for near-unique fields: sequence
  numbers, trade/order IDs, fine-grained timestamps — compressing these
  wastes cycles for no benefit.
- **Do compress** price and size fields.
- Group condition-code-style fields with few unique joint values
  together for better compression.
- A compression group's uncompressed size must stay under 32K.

### Corrections vs. modifications — this distinction matters

- **Modifications**: a later operation changes what's true about a
  *prior submission* (fixing a loading mistake, adding out-of-order
  historical data). Not part of the normal data stream.
- **Corrections**: the *vendor's own data stream* tells you a previously
  reported event was wrong (bad price/size) or should be voided
  entirely (cancellation). This is normconfig's `insert`/`cancel` +
  `matchmethod`/`correctmethod` territory.
- **Critical trap**: a message saying "this order was cancelled" is
  usually NOT a correction, even though the word "cancel" appears. An
  order cancellation means the order existed and was validly removed
  *later*; treating it as a correction would make the order vanish
  retroactively from historical queries that span the time it was live,
  corrupting historical book reconstructions. Reserve
  cancel/correction semantics for cases where the vendor is saying the
  original report was **erroneous**, not cases where a real entity's
  state legitimately changed over time. (A trade report being voided —
  as in FINRA TRACE cancel messages — genuinely is a correction, because
  the report itself is retracted, not describing a later state change.)
- Any series using corrections/cancellations MUST carry `DELETED_TIME`
  (msectime, or nsectime if the DB's timestamp type is nanoseconds) and
  `TICK_STATUS` (int), both initialized to 0 — a hard loading
  requirement.
- By default, a correction tick replaces the matched tick outright
  (`correctmethod copy`). Only use `copy_fields`/`copy_existing_fields`/
  `copy_non_default_fields` when the vendor's correction messages are
  genuinely partial.

### TICK_STATUS values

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
| 16 | interim book snapshot (internal) |
| 28 | end of hidden intermediate-tick group (internal) |
| 31 / 32 / 33 | Z / B / E ticks (order-book state markers) |

### Conventional tick types — field-naming targets

- **TRD** (trades): `PRICE` (double), `SIZE` (numeric). Filter out
  zero-price and zero-size messages that don't represent real trades
  (recaps, open/close indications) — route those to `MKT` if they carry
  meaningful info. Exception: spread markets, where zero/negative prices
  are legitimate.
- **QTE** or **BBO** (quotes): `ASK_PRICE`, `BID_PRICE`, `ASK_SIZE`,
  `BID_SIZE`. Quotes don't normally use corrections. Multi-participant
  feeds (one quote per venue/market maker) should store the
  per-participant field and let consolidation analytics compute the
  overall best quote — don't derive it yourself in the normconfig unless
  the vendor doesn't separately provide one. Partial/incremental quote
  updates need `temp`-based forward-filling.
- **DAY** (low-frequency summary fields — daily open/close/volume, etc.):
  union-of-fields schema, new tick whenever a relevant field updates. In
  real-time loaders, DAY data often arrives via snapshot — remember the
  `[s]` type modifier or it'll be silently skipped.
- **IDX** (index levels): `PRICE` only, no `SIZE` (add `ASK_PRICE`/
  `BID_PRICE` if the feed provides index bid/ask). Keep separate from
  TRD because a sizeless "trade" tick breaks trade sanity checks.
- **IND** (indicative quotes): single price/size, optionally
  `BUY_SELL_FLAG` for side.
- **MKT** (market conditions/events — halts, session changes, alerts):
  no fixed schema, but include a string `TYPE` field describing the
  condition. Market-wide conditions can go under a shared synthetic
  symbol rather than one series per instrument.
- **ERR** (maintenance/error data): arbitrary schema for capturing
  problem messages; always also emit a warning/error log.

### Market depth / order book (PRL) modeling

Applies when a feed carries the passive side of the book (resting
orders/levels), not just flat trade/quote updates. This is a materially
different modeling problem from TRD/QTE.

#### Core concepts

- A **book** is a collection of **book entries** (also called **price
  level entries**). In a detailed feed, an entry is an order; in an
  aggregated feed, an entry is a price with an aggregate volume.
- Fields that identify/distinguish an entry are **price level keys**
  (a.k.a. **state keys**). **PRICE and BUY_SELL_FLAG are always
  implicit price level keys** — two ticks with different prices (or
  different sides) never update each other by default. Other fields are
  **value** fields (the entry's current state); **SIZE** is the most
  common value field.
- Depth data is represented in OneTick as a series of **price level
  modifications (PRL ticks)**. Each PRL tick implicitly modifies the
  book (the price-level-key → value-field mapping). PRL ticks can carry
  any tick type name — what makes a tick a "PRL tick" is having price
  level keys plus the required fields below, not a specific tick-type
  name.

#### Required PRL fields

| Field | Type | Notes |
|---|---|---|
| `PRICE` | double | Implicit price level key (unless `PRICE_NOT_KEY` is set). |
| `BUY_SELL_FLAG` | int | 1 = ask, 0 = bid. Implicit price level key (unless `BUY_SELL_FLAG_NOT_KEY` is set). |
| `SIZE` | int | Value field — the new size of the entry. **Zero size removes the entry.** |
| `RECORD_TYPE` | string[1] | Defines the modification type — see table below. |
| `TICK_STATUS` | int | Internal use; set to 0, except `B`/`E` record types (32/33) and the auto-inserted `Z` tick (31). |
| `DELETED_TIME` | msectime | Internal use; set to 0. |

Often also present: `ORDER_ID` (string, detailed feeds — should be a
price level key), `NUM_PARTICIPANTS`/`NUM_ORDERS` (int, aggregated
feeds — a value field). **Price level keys must be explicitly marked**
with the `[k]` modifier on the `field` statement in normconfig (or via
`TickDescriptor::set_state_key_fields` at the API level). Don't name
user-defined fields `LEVEL` or `UPDATE_TIME` — those names can make
`OB_SNAPSHOT` behave unpredictably.

#### RECORD_TYPE values

| Value | Meaning |
|---|---|
| `R` | Regular modification — updates the value fields for the given key. |
| `Z` | Zero tick — clears the *entire* book. Defines the start of an initial book snapshot; OneTick requires every day to start from one. |
| `A` | Aggregate order info — handled like `R` for price/size, but some fields (e.g. order ID) may be meaningless since it aggregates many orders. If a group of `A` ticks isn't preceded by a `Z`, the loader auto-inserts one. |
| `B` / `E` | Begin / end of an atomic multi-tick group (see Tick grouping below). |
| `C` | An order submitted earlier, now part of initialization — as complete as `R`. Used for month/day-start carryover (see below). |
| `z` (lowercase) | Clears a *subset* of the book (see z ticks below) — not the whole book. |
| `S` | Delta-value tick (see DELTA_VALUE_SUPPORT below). Cannot be the first tick for a price level — initialize with `R`/`A`/`C` first. |
| `U` | Order replace tick (see OLD_ORDER_ID below). |

#### Z ticks — initial book snapshot

Since `R` ticks only ever update a single entry, a stream of pure `R`
ticks can't be used to reconstruct a book from scratch — you'd need
modifications reaching arbitrarily far into the past. A `Z` tick clears
the whole book and marks the start of an initial snapshot: `Z` followed
by a run of ordinary PRL ticks defining the entries currently in the
book. **Every day must start with a `Z` tick.**

#### C ticks — month/day-start carryover

Monthly data files list orders outstanding as of month-start using
`RECORD_TYPE=C`. For each day within the month, submit a `Z` tick then
resubmit the outstanding orders as of day-start with `RECORD_TYPE=C`
(after the `Z`). This keeps daily databases self-contained and
consistent with the daily book data. `RECORD_TYPE=C` is functionally
equivalent to `A`.

#### z ticks (lowercase) — clearing a subset of the book

Used when a vendor message clears part of the book based on *some*
components of the price level key but not all (e.g. "clear all levels
from SOURCE='A'", where the key is PRICE + BUY_SELL_FLAG + SOURCE). Set
the key fields you want to match to their real values, and set every
*other* key field to its **`UNINITIALIZED_VALUE`** (a tick descriptor
field property) to mean "not constrained on this field." If
`UNINITIALIZED_VALUE` isn't set, defaults are: double→0, int/long/short/
byte→-1, uint/ulong→-1 cast unsigned, string→`""`, msectime/
timeoffset→-1. `z` ticks are loader-only (not understood by the
analytics/query layer) — the loader translates a `z` tick into an
atomic sequence of ordinary entry deletions.

#### Tick grouping (B/E)

When several PRL modifications must apply **atomically** (simultaneously)
— e.g. changing an order's price, which requires deleting the old entry
and inserting a new one as two ticks, since PRICE is a key — wrap the
sequence in a `B` (begin) tick and an `E` (end) tick. In `Z`, `B`, `E`
ticks, only `RECORD_TYPE` (and, for `B`/`E`, `TICK_STATUS`) are
meaningful; all other fields must be zero/empty.

#### PRICE_NOT_KEY / BUY_SELL_FLAG_NOT_KEY

Some vendors identify a book entry purely by an order ID and let its
price (or side) change over the life of the order — but OneTick always
treats PRICE and BUY_SELL_FLAG as implicit keys, so two ticks with a
different price/side would normally look like two separate entries, not
one modified entry. Setting the `PRICE_NOT_KEY` (or
`BUY_SELL_FLAG_NOT_KEY`) tick descriptor property tells the loader the
input allows that, and the loader repairs it into proper book semantics:

- If the submitted PRICE (or side) is explicitly the field's
  `UNINITIALIZED_VALUE`, the loader looks up the existing entry by the
  *other* keys (e.g. `ORDER_ID`) alone, and just updates its SIZE.
- If the submitted PRICE (or side) genuinely differs from the existing
  entry's, the loader generates **two** ticks: one that zeroes out the
  old price/side entry, and one that inserts the new one.

Only applies at the loader level — doesn't affect query-time analytics.
Prefer setting this per-descriptor (`descriptor_property`) over the
legacy locator-variable form.

#### DELTA_VALUE_SUPPORT

Marks a field as eligible to carry a delta (change) rather than an
absolute value on `RECORD_TYPE=S` ticks. If no field has
`DELTA_VALUE_SUPPORT` enabled and an `S` tick arrives, `SIZE` is assumed
to be the delta by default. If it's enabled for some fields but not
`SIZE`, `SIZE` is still treated as absolute unless you explicitly enable
it too. Example: `field_property SIZE DELTA_VALUE_SUPPORT 1` — then an
`S` tick with `SIZE=-7` subtracts 7 from the existing entry's size
rather than replacing it.

#### OLD_ORDER_ID — order replace ticks

`RECORD_TYPE=U` represents "this order replaces that earlier order."
Requires the tick to also carry `OLD_PRICE`/`OLD_SIZE` fields, and a
field marked with the `OLD_ORDER_ID` property to hold the ID of the
order being replaced. Without `OLD_ORDER_ID` enabled anywhere, `U` ticks
are just treated as `R`. With it enabled, only one state key besides
PRICE/BUY_SELL_FLAG is expected (defaults to `ORDER_ID` if present). The
old order is discarded once the replacement is processed.

#### Limiting book depth

Two tick descriptor properties auto-trim a book: **`BOOK_SIZE`** (max
number of levels — trailing levels beyond it get deleted automatically)
and **`BOOK_MAX_DEPTH_FOR_PRICE`** (max price distance from the best
level — levels farther than this delta get removed automatically).

#### Common vendor representations → PRL mapping

- **Detailed order feed** (individual orders + modifications): maps
  directly. Keys = `ORDER_ID` + implicit PRICE/BUY_SELL_FLAG. Typical
  gotchas: Modify/Execute messages often omit PRICE/SIDE (implied by
  order ID — use `PRICE_NOT_KEY`); some feeds send size as a delta, not
  absolute (use `DELTA_VALUE_SUPPORT`); the initial snapshot should be
  wrapped in a `Z` tick followed by a `B`/`E`-grouped batch.
- **Fully aggregated feed** (one row per price level, no order IDs):
  maps directly, one PRL tick per price/side. Whether the vendor sends
  absolute size or a size *diff* is feed-specific but the resulting PRL
  stream is the same either way.
- **Fully aggregated feed with level numbers** (rows keyed by rank —
  level 1 = best price on a side, level 2 = next, etc.) is **not**
  directly mappable to PRL, because in this representation the *level
  number* is the key and PRICE floats across updates — but PRICE must
  be the key in PRL. Removing/inserting a level here requires reposting
  every level whose rank shifted. The correct approach is to
  reconstruct the full book internally on each update, diff it against
  the previous book, and emit only the PRL ticks needed to go from old
  to new — this conversion is exactly what the built-in
  **`book_diff`** normalization custom-type module does (see
  `norm_custom_types.html#book_diff`); don't hand-roll this diffing
  logic in a normconfig `type`/`field` block from scratch.

#### Positional books (POSITION / BOOK_OP)

An alternative to price-keyed PRL books: levels are keyed by a
**`POSITION`** field (1-indexed rank in the *current* book) instead of
`PRICE`. Requires two extra mandatory fields beyond the standard PRL set:

- **`POSITION`** (int) — the level number.
- **`BOOK_OP`** (int) — the operation:

| Value | Op | Meaning |
|---:|---|---|
| 1 | INSERT | Insert at the given POSITION. |
| 2 | REPLACE | Replace the level at POSITION (if POSITION = book size + 1, inserts at the end). |
| 3 | REMOVE | Remove the level at POSITION. |
| 4 | REMOVE_ABOVE | Remove all levels above POSITION (exclusive). |
| 5 | REMOVE_BELOW | Remove all levels below POSITION (exclusive). |
| 6 | SIDE_DELETE | Remove one whole side (BUY_SELL_FLAG 0 = bid side, 1 = ask side). |
| 7 | REPLACE_SIZE | Replace only the size at POSITION. |
| 8 | REPLACE_NONDEFAULT_FIELD | Replace only the fields with non-default values at POSITION. |

Ops 4–8 always get translated into a combination of 1/2/3 before being
stored — the database only ever persists BOOK_OP 1/2/3. `POSITION` must
be marked `[k]` and must be the *only* state key (don't also key on
PRICE/ORDER_ID). Positional books default to `BOOK_SIZE`=100 (override
via the `BOOK_SIZE` tick descriptor property, same property used for
depth-limiting ordinary PRL books). Since a `POSITION` value is only
meaningful relative to the book state *at the moment that tick
arrives*, **tick ordering is critical** for positional books in a way
it isn't for price-keyed PRL books.

#### OB tick type (legacy — prefer PRL for new work)

An older depth representation, still supported. Layout looks like PRL,
but `SIZE` is always interpreted as a **differential** to apply to the
price level, never an absolute value — so OB ticks work for both
aggregated and detailed price levels without needing explicit key
specification (e.g. PRICE 10.5 + ORDER_ID X + SIZE -50 just subtracts 50
from wherever that key currently sits). OB ticks carry no value fields
besides SIZE. **PRL is the currently preferred/recommended tick type for
new depth-data work** — reach for OB only if you're matching an existing
OB-based system.

#### Book sanity checking

Order-book data has its own standard sanity-check library,
**`std_OB_db_checks.otq`** (alongside the general `std_db_checks.otq`
used for all data), which contains queries that surface book-specific
data quality problems (crossed books, missing initial-state ticks,
malformed groups, etc.) when run against a loaded day. Build/extend a
book-specific sanity check from this library rather than starting from
scratch — same general principle as trade/quote data quality
monitoring: checks run *after* loading, against loaded data, rather than
being enforced inline during the load itself.

#### Non-order-book time series with state keys

The state-key concept generalizes beyond order books: any series that's
really "a mapping from a subset of fields (state keys) to the rest
(value fields), updated by insert/modify/delete ticks" can use the same
machinery, as long as **no field is named `BUY_SELL_FLAG`** (that name
specifically triggers book/PRL handling instead). Loaders periodically
inject **state ticks** (a saved snapshot of the current mapping) so
queries don't have to scan arbitrarily far back to reconstruct state,
and every day must start with an **empty state tick**. These are
identified either by dedicated field properties, or — if none of those
properties are set — by conventional `TICK_STATUS` values on a
`TICK_STATUS` int field:

| Marker | Field property (preferred) | Fallback `TICK_STATUS` value |
|---|---|---|
| Empty state tick | `EMPTY_STATE_INDICATOR` | 31 |
| State (snapshot) tick | `STATE_TICK_INDICATOR` | 16 |
| State end tick (marks end of a snapshot batch) | `STATE_END_TICK_INDICATOR` | 28 |
| Deletion from the mapping | `DELETE_STATE_KEY_INDICATOR` | *(no fallback — must use the property)* |
| Atomic group begin | `ATOMIC_GROUP_BEGIN_INDICATOR` | 32 |
| Atomic group end | `ATOMIC_GROUP_END_INDICATOR` | 33 |

If `FETCH_INITIAL_STATE_IN_LOADER` is set to `CARRY_NON_EMPTY_STATES`,
you additionally need a way to track last-update-time per state-key
combination — either a field with the `STATE_KEY_UPDATE_TIME` property,
or (fallback) a `msectime`/`nsectime` field named `DELETED_TIME`.

**Day-to-day carryover**: daily/memory loaders automatically carry a
time series' state from the previous day into the current one. A
time series with no state found the previous day but ticks today gets
an auto-injected empty-state tick at day start. If a series had *no*
ticks at all for `LOADER.STATE_COPYOVER_EXPIRATION` days running, the
loader stops carrying its state forward. If the previous day's state
was empty and there are no ticks today, the empty state is *not*
carried forward by default — set `FETCH_INITIAL_STATE_IN_LOADER` to
`CARRY_ALL_STATES` if you need that (e.g. because a later day might get
ticks without its own leading empty-state tick, and will be loaded by
the memory loader).

---

## 5. Frequently asked / flagged-assumption examples

**Q: The vendor spec's narrative text and its token-applicability table
disagree about which field is the cancel/correction matching pointer —
what should I do?**
A: Don't silently pick one. Build a reconciled matching field that tries
each candidate field in priority order (most-specific/most-recently-
documented first, falling back to legacy fields), and document the
reconciliation explicitly as an assumption to verify against real
messages. This exact situation occurred in a FINRA TRACE CTF build,
where the message-processing section's prose implied one field applied
universally across four source IDs, but the token table showed it was
checked for only one of the four sources, with the other three using
different legacy fields instead.

**Q: My correction tick isn't matching the original trade — what's a
common cause?**
A: Check that the matching fields on both sides are actually type `int`
(required by `findseqnum`), that `deleted_time`/`tick_status` are
defined and initialized to 0 on the tick type, and that you're using the
correct pointer field per the vendor spec (see the FAQ above about
narrative-vs-table disagreements).

**Q: How do I combine a YYYYMMDD date field and a packed HHMMSSmmm time
field into a single nanosecond timestamp?**
A: Concatenate the two fields into a string, pad with literal zeros to
fill out the remaining digits of `%J`'s 9-digit window (since you likely
only have millisecond precision), and parse once with a single format
string ending in `%J` — not `%q%J` together, which double-counts the
millisecond digits.

**Q: A vendor field is literally named something like "cancel" — is it
always a correction/cancellation in the OneTick sense?**
A: No. Check whether the message describes an *erroneous prior report*
being voided (→ correction/cancellation) versus a *real entity's later,
legitimate state change* (→ not a correction; model it as an ordinary
new tick reflecting the new state). Order cancellations are the classic
example of the latter — modeling them as OneTick corrections would
erase the order from historical queries spanning the time it was
genuinely live.
