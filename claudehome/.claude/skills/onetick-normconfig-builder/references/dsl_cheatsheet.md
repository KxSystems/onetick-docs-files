# OneTick Normalization DSL — Cheat Sheet

Distilled from `normalizationformat.html` (v.1). This is a fast-start
index, not a replacement — verify anything unfamiliar or high-stakes
against the full doc before using it. Section names below match the full
doc's headings so you can jump straight to the right place.

## File-level statements

- `date start end` — effective date range (YYYYMMDD, or 0/99999999 for
  all-time). Required at least once per normconfig file. Ranges must not
  overlap.
- `include path` — splices another file's contents in place. Used to
  share logic across per-source normconfig files.
- `field_dictionary path` — (in `exch_config` only) loads token-id →
  alias mappings; inherited by every normconfig the dispatch routes to.
  File format: one `"alias" <numeric_id>` pair per line, nothing else
  reliably supported on the same line — put descriptions elsewhere.

## exch_config (dispatch file — must be named exactly `exch_config`)

```
version 1

field_dictionary <path>

exch_map <alias> <exchange_id>      # repeat per source
...

exch_def ( expression )             # repeat; first non-null result wins
exch_def ( expression )
```

- `exch_def` expressions run in order against the first image/recap
  message for a symbol; first non-null result is the "exchange". The
  loader then looks for a normconfig file named after the matching
  `exch_map` alias (or the raw exchange id if no alias/no match).
- `exch_map alias exchange_id` gives a human name to a raw exchange id
  returned by `exch_def`. Put all `exch_map`s before/after `exch_def`s —
  order between the two doesn't matter, but by convention `exch_map`
  goes first.
- If `exch_config` is missing entirely, the loader defaults to using raw
  field id 4 from the image as the exchange.

## type statement

`type [modifiers] NAME = ( condition )`

- Evaluated in file order; first TRUE condition wins (unless `[i]`
  inclusive modifier is set, in which case evaluation continues to
  later `type` statements too).
- Modifiers: `i` = inclusive (keep evaluating later types), `s` = apply
  to snapshot/image messages too (normally types skip images), `q` =
  skip quality messages.
- A `type` with no `field` statements and no modifiers is an "ignore"
  type — matching it produces no tick and (unless `[i]`) stops further
  type evaluation. Useful as a catch-all/safety-net at the end of a file.
- `type_expr = ( expr )` inside a type block lets the tick type itself be
  computed per-tick rather than fixed by the `type` name.

## field statement

`field [modifiers] name fieldtype [compression_id] = ( expression )`

- Types: `int`, `short`, `byte`, `long`, `uint`, `ulong`, `double`,
  `string[N]` (default N=64), `varstring`, `msectime`, `nsectime`,
  `decimal128`, `timeoffset`, `matrix`.
- `[k]` modifier = price-level key field (for PRL/book series).
- Field names are uppercased in the DB automatically.

## temp / after statements (per-symbol state cache)

- `temp name type = ( expr )` — evaluated on every message, BEFORE type
  statements; if expr is non-null, overwrites the cache; if null, cache
  value is UNCHANGED (this is how partial/incremental updates work).
  Must appear before the first `type` statement.
- `after name type = ( expr )` — same idea but evaluated AFTER type
  statements (so it can't affect the current tick, only future ones).
- Read either with `( temp name )`.
- `temp_evaluation` / `after_evaluation` with `assign_temp`/
  `assign_temps`/`reset_temps` — faster alternative when you need
  conditional branching across many temp fields at once (avoids
  evaluating every temp's own expression every tick).

## Cancel / correction machinery

- `insert = ( condition )` — tick is submitted as a **correction**.
  Requires `matchmethod`; optional `correctmethod` (default `copy`).
- `cancel = ( condition )` — tick is submitted as a **cancellation**.
  Requires `matchmethod`. If both `insert` and `cancel` are present,
  `insert`'s condition is checked first regardless of statement order.
- `matchmethod findseqnum name_in_original name_in_this_tick [max_days_look_back]`
  — both fields must be type `int`. Matches the latest tick where
  `name_in_original` equals this tick's `name_in_this_tick` value.
- `matchmethod multi_field_compare f1_orig f1_this [f2_orig f2_this ...] [max_days_look_back]`
  — generalization; a pair matches if values are equal OR the
  correction-side field carries its type's default (0 / empty string).
  If ALL correction-side fields are default, it matches ANY tick — use
  carefully.
- `correctmethod copy` (default, replaces whole tick) | `copy_fields f1 f2 ...`
  | `copy_existing_fields` (only non-null correction fields) |
  `copy_non_default_fields` (only non-default correction fields).
- **You must explicitly define and zero-initialize `deleted_time`
  (msectime) and `tick_status` (int)** on any tick type that
  participates in cancel/correction matching — required internally.
- `insert_at_specific_time = ( condition )` + `insertion_time = ( expr )`
  — for inserting a tick at a time other than the message's own
  timestamp; checked only if `insert`/`cancel` didn't already match.

## timestamp statement

`timestamp = ( expr )` inside a `type` block — overrides the tick's
submission timestamp (expr must yield a long epoch-millisecond value).
Only safe within the same day as the original timestamp; don't use this
as a substitute for cancel/correction. `( msg_timestamp )` still returns
the *original* timestamp regardless.

## symbol statement

`symbol = ( expr )` inside a `type` block — overrides the output symbol
per-tick. `( symbol )` always returns the *original* incoming symbol
(pre-override); use sparingly since it runs every tick — precompute into
a `temp` on image messages if the value is stable per-symbol.

Distinct from `symbol_override` (used in `exch_config`, right after an
`exch_def`) which permanently remaps a symbol once per series, not per
tick, and affects which temp-area a series shares.

## Field expression language — most-used functions

**Access**: `get fid` (null if absent), `get_or_default fid expr` (expr if
absent — faster than `if (exists...)`), `getone fid1 fid2 ...` (first
non-null), `exists fid1 ...` (1/0), `frac fid` (parses "10 1/2" or "10.5"
style fractional prices to double), `temp name`.

**Conditions**: `value_eq fid val1 ...` (string compare against field
value), `eq/neq expr1 expr2` (string compare, nulls equal each other),
`cmp fid rel value` (numeric compare, rel ∈ eq/ne/le/lt/gt/ge), `and`,
`or`, `not`, `if cond a b`, `switch key default [k1 v1] [k2 v2] ...`.

**Strings**: `strcat e1 e2 ...`, `substr expr index [length]`,
`strsub expr old new`, `token expr index sep` (negative index counts
from the end, -1 = last), `trim expr`, `upper expr`, `strlen expr`,
`regex_matches pattern expr ["i"]`, `regex_extract pattern expr fmt ["i"]`,
`regex_replace pattern expr replacement ["i"] ["g"]`.

**Math**: `+ - * /` (double arithmetic, null if either side null),
`mod expr1 expr2` (int64 remainder), `floor expr`, `ceil expr`, `abs expr`.
Common digit-decoding idiom for packed integer condition codes:
`( mod ( floor ( / value 10^n ) ) 10 )` extracts the digit at position
`n` counting from the right, 0-indexed.

**Time**: values are already in native epoch-ms/epoch-ns for most
DateTime-typed vendor fields — check the spec's field description before
converting; if it already says "UNIXTimestamp.milliseconds", just store
it directly, don't run it through `time()`/`dtime()` again.
- `time expr format timezone` → long epoch-ms (store in `msectime` field).
- `nsectime expr format timezone` → long epoch-ns (store in `nsectime`
  field). Format specifiers: `%Y %y %m %d %H %M %S` as usual, `%q` =
  milliseconds (3 digits), `%J` = nanoseconds (**up to 9 digits, covers
  the full sub-second range on its own** — don't stack `%q` and `%J` in
  the same format string, that double-counts digits).
- `time_format expr format [timezone]` → string, same specifier set.
- `dtime expr` — expects a *double* Unix-seconds value, returns
  epoch-ms long (remember ×1000 if your source is integer seconds).
- Combining a YYYYMMDD date field with a separate HHMMSSmmm time field:
  build the string with `strcat`, pad with literal zeros if you need to
  fill out `%J`'s 9-digit window past your available precision, then
  parse once with a single `%Y%m%d%H%M%S%J`-style format (no `%q`).

## Debugging

`printif cond expr1 ...` — prints expr1... if cond is true, always
returns 1. Handy temporarily wrapped around a `type` condition:
`type TRD = ( and ( exists 6 ) ( printif ( const 1 ) "Found a trd!" ) )`.

`get_temps` — dumps all temp/after field names+values as a string (slow,
debug only).

## Sanity checks worth automating (not just eyeballing)

- Parenthesis balance over the whole file, ignoring `#` comment lines.
- Every `"alias"` string used in `get`/`get_or_default`/`getone` exists
  in the loaded `field_dictionary.txt`.
- Every `type` statement's name is unique and intentional about
  inclusive (`[i]`) vs. exclusive behavior.
