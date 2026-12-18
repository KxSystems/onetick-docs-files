---
name: onetick-normconfig-builder
description: Build, extend, fix or review OneTick normalization configs (normconfig, exch_config, field_dictionary, ascii_loader format files) from a vendor feed spec. Use for any normconfig / normalization DSL / ascii_loader loading work.
---


# OneTick Normalization Config Builder

Builds normalization configs (`normconfig`, `exch_config`, `field_dictionary`)
from a vendor wire-protocol/data-dictionary spec, grounded strictly in
OneTick's normalization-format DSL documentation rather than guessed/
remembered syntax.

## Non-negotiable ground rule

**Never write normconfig syntax from memory.** OneTick's normalization DSL
(field expression language, `type`/`field`/`temp`/`matchmethod`/etc.
statements) is easy to misremember in ways that look plausible but aren't
valid — this has happened before (invented format specifiers, double-
counted timestamp digits, wrong function arities). The same applies to
*data-modeling* conventions (field naming, tick types, corrections vs.
modifications, compression, TICK_STATUS) — getting the DSL syntax right
but the modeling wrong produces a normconfig that loads fine and is still
subtly incompatible with standard event processors or, worse, silently
corrupts historical queries (e.g. treating an order cancellation as a
correction). Before writing or editing any normconfig content in a
session:

1. Locate the OneTick `normalizationformat.html` (DSL syntax) and
   `datamodeling.html` (modeling conventions) reference docs the user has
   provided, either in this conversation or a prior one (see `references/normalization.md`), or in the
   official docs: https://docs.cloud.onetick.com/omd_docs/resources/docs_latest/docs/index.html.
   If neither is available, ask for it — don't proceed from memory.
2. For every DSL construct you're about to use, verify it against
   `normalizationformat.html` (or `references/dsl_cheatsheet.md`, a
   *distilled excerpt* — if something isn't in the cheat sheet, go back
   to the full HTML rather than guessing). For every modeling decision
   (which tick type, which field names, whether something is a
   correction vs. a state change, compression grouping), check
   `datamodeling.html` (or `references/data_modeling_cheatsheet.md`)
   the same way.
3. If the vendor spec's own text is ambiguous or internally inconsistent
   (this FINRA TRACE spec had exactly this problem — see "Flagging
   assumptions" below), do not silently pick an interpretation. Flag it.

## Workflow

### 1. Read both source documents fully before writing anything

- The **OneTick normalization-format spec** (DSL syntax, functions,
  statement formats, dispatch mechanism). Read the relevant sections with
  `view` — don't rely on skimmed table-of-contents guesses. Use
  `references/dsl_cheatsheet.md` as a fast-start index of the functions
  you'll need most (`get`, `get_or_default`, `frac`, `value_eq`, `switch`,
  `mod`/`floor`, `time`/`nsectime`/`time_format`, `matchmethod`,
  `correctmethod`, `temp`/`after`, `symbol`, `exch_map`/`exch_def`,
  `field_dictionary`) — but confirm anything unfamiliar or high-stakes
  against the full doc.
- The **vendor spec** (PDF/HTML data dictionary): source ID table, full
  token/field table with per-source applicability, enumerated value
  tables, and — critically — the **message processing** section (reset
  behavior, cancel/correction semantics, any packed/composite fields like
  extended trade conditions). This section is usually where the real
  design decisions live, not the token table.

### 2. Identify the dispatch keys

- **Source dispatch** (which `exch_config`/`exch_def` alias a symbol maps
  to): usually a single small-integer field present on every message
  (e.g. `ENUM.SRC.ID`). Confirm it's present across *all* sources/message
  types in the token table before relying on it alone.
- **Tick-type dispatch** (which `type` block a message falls into): look
  for an explicit message-type enum field first (e.g. `MSG.TYPE`) — it's
  usually cleaner and more exhaustive than inferring type from which
  fields exist. Only fall back to `exists`-based conditions if no such
  field exists.

### 3. Decide on shared vs. per-source files

If multiple sources/exchanges share the same field *meanings* and differ
mainly in which fields are present (check the token table's per-source
checkmarks), don't duplicate logic four times. Build:

- One `field_dictionary.txt` (token id → alias) covering the union of all
  tokens across all sources.
- One common `*_common.normconfig` with the full field/type logic, using
  `get_or_default(alias, nul)` for any field that isn't universal — it
  just comes back null for sources that don't send it.
- Thin per-source wrapper files that `include` the common file, named to
  match the aliases in `exch_config`'s `exch_map` statements.

Only fork logic into a per-source file when the *semantics* genuinely
differ (not just presence/absence of a field).

### 4. Build field_dictionary.txt

One line per token: `"alias" <token_id>`. No inline trailing comments —
the spec only documents leading-content-before-quotes as ignorable, not
trailing content; don't risk it. Put descriptions in a separate
`token_reference.md` instead (see Deliverables below).

### 5. Build exch_config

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

### 6. Build the type/field logic

For each tick type:
- Prefer the conventional OneTick tick-type names and field names where
  applicable (`TRD` with `PRICE`/`SIZE`, `QTE`/`BBO` with `ASK_PRICE`/
  `BID_PRICE`/`ASK_SIZE`/`BID_SIZE`, `DAY`, `IDX`, `IND`, `MKT`, `ERR` —
  see `references/data_modeling_cheatsheet.md`) so standard event
  processors work without extra `RENAME_FIELDS` config. Deviate only when
  the vendor's own tick-type semantics genuinely don't map (as with the
  FINRA TRACE build, which uses `MSG.TYPE`-driven types rather than the
  TRD/QTE convention because bond trade reporting doesn't have a quote
  concept here).
- Use the message-type enum for the `type` condition where available
  (`type NAME = ( value_eq "msg_type_alias" N )`).
- Pass vendor-computed derived fields (VWAP, OHLC, yield, etc.) straight
  through — don't recompute them yourself unless the spec says the
  normconfig is responsible for deriving them. Vendors usually compute
  these upstream; re-deriving invites subtle bugs and contradicts the
  spec's own field descriptions.
- For cancels/corrections: identify the matching pointer field(s)
  carefully. Cross-check the *narrative* message-processing section
  against the *token applicability table* — if they disagree about which
  field is the pointer (as happened with this FINRA spec's token 2524 vs.
  1229/1262), build a reconciled field using `getone` to try each
  candidate in priority order, and flag the reconciliation explicitly
  rather than picking one silently.
- Before treating any "this record is void" message as a correction/
  cancellation, sanity-check it against the corrections-vs-modifications
  distinction in `references/data_modeling_cheatsheet.md` — a message
  describing a real entity's later, legitimate state change (e.g. an
  order being cancelled after having genuinely existed) is NOT a
  correction, even if the vendor's field is literally named "cancel".
  Getting this wrong makes valid historical data vanish from queries
  that span the earlier time window.
- For packed/composite integer fields (e.g. multi-position condition
  codes read digit-by-digit): decode with
  `( mod ( floor ( / value 10^n ) ) 10 )` for position `n` from the
  right, and double check right-to-left vs. left-to-right reading
  direction against the spec's own worked example before trusting it.
- For timestamps built by concatenating a date field and a packed
  time-of-day field: watch for double-counting sub-second digits if you
  use both `%q` and `%J` in the same format string — `%J` alone covers
  the full sub-second window (up to 9 digits); pad the *string* with
  zeros if you don't have full nanosecond precision, don't add another
  format specifier.
- Always define `deleted_time`/`tick_status` (initialized to 0) on any
  tick type that participates in cancel/correction matching — the DSL
  requires this to load at all.
- Give unique/near-unique fields (sequence numbers, trade IDs,
  fine-grained timestamps) compression id 0 (disabled); group condition-
  code-style low-cardinality fields together for better compression —
  see `references/data_modeling_cheatsheet.md`'s Compression section.

### 7. Flag assumptions — don't silently resolve ambiguity

Any time the vendor spec is internally inconsistent, underspecified, or
you have to make a judgment call to proceed (matching pointers, timestamp
formats, whether a token applies where the table doesn't say, message
types with no documented token set), write it as a clearly marked comment
block at the point of use AND surface it in your response to the user and
in the README. Don't bury it in a docstring nobody reads, and don't quietly
pick the interpretation that looks cleanest.

### 8. Sanity-check before delivering

Run automated checks, not just visual review:
- **First, OneTick's own syntax validator** (spec: `<OT_INSTALL_DIR>/docs/normalization_validator.html`):
  `<OT_INSTALL_DIR>/bin/normalization_validator.exe -configdir <dir_with_normconfigs> [-include_directories <dir> ...] [-log_file <file>]`.
  It prints INFO/WARNING/ERROR per file with `file:line`, e.g. `ERROR: .../normconfig:7: unknown function 'set'`.
  Fix every ERROR before delivering. Common errors: `references/NORMALIZATION_KNOWLEDGE_BASE.md` § "Common validator errors".
- Parenthesis balance across the whole file (excluding comment lines).
- Every quoted alias referenced via `get`/`get_or_default`/`getone`/etc.
  actually exists in `field_dictionary.txt`.
- Every `type` statement is accounted for and none accidentally shadow
  each other (non-inclusive types stop evaluation — make sure that's
  intended).

A short Python script over the generated file (regex for aliases,
running paren-balance counter) catches most of what a visual pass misses.

### 9. Deliverables

- `field_dictionary.txt`
- `exch_config`
- `*_common.normconfig` + per-source wrapper `.normconfig` files
- `token_reference.md` — full token → alias → type → per-source-
  applicability table, generated from the vendor spec's token table
- `README.md` — design decisions, the shared-vs-per-source rationale,
  and (most importantly) the flagged-assumptions list from step 7

## Reference files

- `references/dsl_cheatsheet.md` — distilled OneTick normalization DSL
  syntax (statement formats + most-used field-expression functions).
  Fast-start reference; fall back to the full `normalizationformat.html`
  for anything not covered here or for anything high-stakes.
- `references/data_modeling_cheatsheet.md` — distilled OneTick data-
  modeling conventions (field/tick-type naming, corrections vs.
  modifications, compression, TICK_STATUS values, conventional TRD/QTE/
  DAY/IDX/IND/MKT/ERR schemas). Fall back to the full `datamodeling.html`
  for order-book/depth modeling (PRL) or stateful-series day-carryover
  details, which aren't distilled here.

## Workspace files and lessons

- Start with `references/normalization.md`: doc reading order, FINRA/depth-of-book work files, open questions, normalization lessons.
- Building guide: `references/onetick-normconfig-guide_1.md`. Full KB: `references/NORMALIZATION_KNOWLEDGE_BASE.md` (grep `^## `, read one section).

### ascii_loader gotchas
- 2026-11-13 ascii_loader `-multiday_input_files` picks each row's **archive day from the format-file `time_index`**, not from the normconfig `timestamp` statement. With BID/ASK rows that fill different time columns (`time_index=ASK_TIME,BID_TIME`), rows whose first listed column is empty begin with a space, fail `time_format_spec`, and with `use_missing_time_lines=1` silently stay in the *current* day, so a day that starts with the other side has its first row(s) in the previous archive (`WARN_06759504SWNWN` out of day boundaries). A space in a time spec matches one *or more* spaces, and `%*` skips one alphanumeric token, so fix it by putting an always-filled column first: `time_index=TICK_TYPE,BID_TIME,ASK_TIME` + `time_format_spec=%* %Y-%m-%dT%H:%M:%S.%qZ`. Also: a CSV without a final newline drops its last row (`WARN_07030524TSWPL`).
- 2026-12-04 ascii_loader_daily with a time-only `time_format_spec` (`%H%M%S%J`) takes the date from `-datadate`, and the day check runs on that format-level time **before** the normconfig. So on a DB with `DAY_BOUNDARY_OFFSET_HHMMSS=-030000`, rows at 21:00+ count as the next day: if the file starts with them, the loader stops after 1 message (`Total ticks 0`); otherwise they're skipped (`ERR_06820365TDEWO`) and never reach the normconfig `timestamp` statement that would move them to the previous date. Fix in the format file: `stop_on_date_of_next_archive=0` + `allow_outside_day_boundary_loading=1`. A date-bearing `time_format_spec` on a time-only column fails hard (`ERR_05100864IPUAA`) instead of falling back to `use_missing_time_lines`.
- ascii_loader_daily multi-day files (2026-12-10, DAY_BOUNDARY_TZ=America/New_York): `-format` must come before `-files`; flags take values (`-multiday_input_files true -append true`). With `-datadate`, ticks outside that day are dropped (WARN_05062838TWWWN). `-multiday_input_files true` without `-append` REWRITES the earlier day's archive with only the file's ticks (lost the day's existing data); with `-append true` it adds them (WARN_09232824DEWPR = new day, fresh load). Re-running the same append is safe: ticks not later than existing ones are skipped (WARN_02150794APTSM). For 23/5 TAQ (session from 20:00 ET) the cleaner fix is `DAY_BOUNDARY_OFFSET_HHMMSS="-040000"` (CME example in locator_variables uses -080000 for 16:00 Chicago): each daily file then loads whole into its trade date with plain `-datadate`.
- Day boundary offset vs DST and old data (2026-12-10): `DAY_BOUNDARY_TZ="America/New_York" DAY_BOUNDARY_OFFSET_HHMMSS="-040000"` cuts at 20:00 ET in both EDT (July) and EST (Dec), no locator change at DST. To switch only new days, put `day_boundary_tz`/`day_boundary_offset_hhmmss` on a new `<location>` (locator_files.html); location start/end are GMT, so the switch must be the new boundary instant (e.g. `20261201010000` = Nov 30 20:00 EST). At GMT midnight (`20261201000000`) a 19:30 ET tick of the last old day was silently lost; aligned, all ticks came back once, and the old archive's 20:00-24:00 ticks were ignored (no duplicates).

### SBE loader gotchas
- 2026-12-16 (tested with sbe_loader_daily): dispatch on `( value_eq input_message_name X )`, not `exists`. `timestamp_field` in the format file stops the loader (`ERR_04013110FEEPO`) if any message lacks that field: omit it and use `timestamp =` (accepts nanoseconds too). Composites arrive as `name.low`/`name.high`, enums as their names. decimal128 low/high pairs decode with `decimal_mult`/`decimal_plus` + `( strcat 1E exp )`; avoid `unsigned_long_str` in arithmetic (WARN_04309431RFVOS per conversion). Temps changed by `assign_temp(s)` must be declared without an expression. Fractional PRL SIZE needs locator `BOOKS.SIZE_MAX_FRACTIONAL_DIGITS` (0-16) for loading and `SIZE_MAX_FRACTIONAL_DIGITS` on OB_* EPs. IR file: `java -Dsbe.output.dir=. -Dsbe.generate.ir=true -Dsbe.generate.stubs=false -jar <bin>/sbe-all-1.17.0.jar schema.xml`.
