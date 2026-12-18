# OneTick Normalization Configuration Knowledge Base

## Overview
This knowledge base explains OneTick normalization configuration syntax, execution, state, expressions, book features, corrections, dispatch, transformation, validation, and authoring practices.

## Scope and Source Documents
This knowledge base consolidates the documentation in `norm_file_documentation`.

- `normalizationformat.html` defines the core format, execution model, expression language, time parsing, corrections, and exchange dispatch.
- `normalization_modifiers.html` defines compression, PRL and OB key handling, zero ticks, participant counts, and legacy book extraction.
- `norm_custom_types.html` defines the `book_diff`, `book_amd`, and `ctf_orders` custom features.
- `normalization_config_transformer.html` defines vendor-configuration transformations.
- `normalization_validator.html` defines syntax validation and diagnostics.
- `NORMALIZATION_AUTHORING_REFERENCE.md` is a workspace-specific synthesis and review reference.
- `../example_norm_files` is an illustrative corpus of vendor, loader, dispatch, book, news, and troubleshooting configurations. Its field IDs and loader-specific conventions are evidence, not portable runtime rules.

## Normalization Fundamentals

### Purpose of a normconfig
Normalization converts vendor messages into OneTick ticks.

A message can contain:

- An input symbol.
- A message timestamp.
- Numeric field IDs or vendor field mnemonics.
- Field values.
- Message metadata such as image, quality, reset, or correction status.

A normconfig can:

- Select rules by effective date.
- Classify messages with ordered type conditions.
- Produce a fixed output schema with field expressions.
- Maintain per-symbol state with `temp` and `after` declarations.
- Override the output symbol, output type, or output timestamp.
- Generate ordinary ticks, PRL ticks, OB ticks, corrections, cancellations, or no tick.

### Message processing order
The normalizer processes each message in this order:

1. Evaluate every `temp` declaration in file order.
2. Evaluate type conditions in file order.
3. Evaluate fields for each matching type and emit output ticks.
4. Apply correction, cancellation, and insertion behavior when configured.
5. Continue to later types only when the matched type has `[i]`.
6. Evaluate every `after` declaration in file order.

State visibility follows this order:

- `temp` contains values updated for the current message.
- `after` still contains the previous value while the current tick is built.
- New `after` values become visible after current type and field evaluation.

### Configuration statement scope
Statement placement controls behavior.

- `date` applies to following statements until the next `date`.
- `temp` declarations must precede the first `type` declaration.
- A `type` owns statements until the next `type` declaration.
- `field`, `symbol`, `type_expr`, timestamp, and correction statements normally belong to the current type.
- A custom feature block starts with `feature` and ends with its standalone `end`.
- Ordinary output fields follow the custom feature block.

## Normconfig Top-Level Syntax

### Core statement form
A normconfig commonly contains the following statements:

```text
date <start_yyyymmdd> <end_yyyymmdd>

temp <name> <type> = ( <expression> )
after <name> <type> = ( <expression> )

type[<modifiers>] <TYPE_NAME> = ( <condition> )
field[<modifiers>] <FIELD_NAME> <field_type> [<compression_id>] = ( <expression> )

descriptor_property <property_name> <property_value>
field_property <field_name> <property_name> <property_value>

symbol = ( <expression> )
type_expr = ( <expression> )
timestamp = ( <expression> )

insert = ( <condition> )
cancel = ( <condition> )
insert_at_specific_time = ( <condition> )
matchmethod <method> ...
correctmethod <method> ...
insertion_time = ( <expression> )
correction_start_time = ( <expression> )
correction_end_time = ( <expression> )

include <filename-or-expression>
```

### Date statements
A date statement selects the effective configuration period.

```text
date <start_yyyymmdd> <end_yyyymmdd>
```

- Dates use integer `YYYYMMDD` values.
- The start date is inclusive.
- The end date is exclusive.
- Adjacent ranges are valid.
- Normal normconfig ranges must not overlap.
- `0` and `99999999` are useful open-ended bounds.
- Date ranges allow vendor schema changes without duplicating unrelated rules.
- The loader supplies the effective date, usually the data date.

Example:

```text
date 0 20250101
type TRD = ( exists price )
field PRICE double = ( get price )

date 20250101 99999999
type TRD = ( exists new_price )
field PRICE double = ( get new_price )
```

`exch_config` has different date rules. Its default range is `0 99999999`; ranges may appear in any order, may overlap, and may repeat.

### Type statements
A type condition classifies a message.

```text
type[<modifiers>] <TYPE_NAME> = ( <condition> )
```

- Conditions are evaluated in file order.
- The first matching non-inclusive type normally stops type selection.
- A matching `[i]` type emits its tick and allows later type conditions to run.
- Put specific message classes before broad message classes.
- A type without fields emits no tick when matched.
- A no-field non-inclusive type can consume a message as an ignore or break type.

Example:

```text
type TRD = ( exists trade_price )
field PRICE double = ( frac trade_price )
field SIZE int = ( get trade_size )

type STATUS = ( exists status_code )
field STATUS_CODE int = ( get status_code )
```

### Field statements
A field statement defines one output field.

```text
field[<modifiers>] <name> <field_type> [<compression_id>] = ( <expression> )
```

- Output field names are stored in uppercase.
- The field expression is evaluated for the current output tick.
- A field expression does not preserve a previous value by itself.
- Use a `temp` declaration when a missing input must preserve the previous value.
- Use explicit zero, empty string, or null values according to feed semantics.

### Descriptor and field properties
Properties attach metadata to a tick descriptor or a descriptor field.

```text
descriptor_property <property_name> <property_value>
field_property <field_name> <property_name> <property_value>
```

Use only property names supported by the target OneTick runtime.

Examples documented in the source material include:

```text
descriptor_property PRICE_NOT_KEY 1
field_property PRICE UNINITIALIZED_VALUE 708.71
```

### Supported field types

| Type | Meaning |
|---|---|
| `byte` | 8-bit integer |
| `short` | 16-bit integer |
| `int` | 32-bit signed integer |
| `uint` | 32-bit unsigned integer |
| `long` | 64-bit signed integer |
| `ulong` | 64-bit unsigned integer |
| `double` | Floating-point value |
| `decimal128` | 128-bit decimal value |
| `string[N]` | Fixed-length string or byte array |
| `varstring` | Variable-length string |
| `msectime` | Absolute timestamp in milliseconds |
| `nsectime` | Absolute timestamp in nanoseconds |
| `timeoffset` | Time within a day |
| `matrix` | Matrix value with loader/runtime-dependent syntax |

String and time rules:

- `string[N]` defaults to length `64` when the length is omitted.
- `varstring` can reduce archive-load performance.
- `timeoffset` normally receives the result of the `timeoffset` function.
- `matrix` support depends on the loader and runtime.

## Compression Groups
Compression IDs control which fields are compressed together.

```text
field PRICE double 1 = ( get price )
field SIZE int 1 = ( get size )
field ACC_VOLUME long 0 = ( get accumulated_volume )
```

- Valid IDs are `0` through `999`.
- An omitted ID uses the default field compression behavior.
- Fields with the same non-zero ID are grouped because they tend to change together.
- ID `0` disables compression for that field.
- Disable compression for high-cardinality values such as accumulated volume when appropriate.
- Compression affects storage and performance; it does not change the field value.

## Type and Field Modifiers

### Type modifier summary

| Modifier | Meaning |
|---|---|
| `[i]` | Inclusive type; continue evaluating later types after a match. |
| `[s]` | Apply the type condition to image or snapshot messages. |
| `[q]` | Skip quality messages for the type. |
| `[O]` | Convert absolute order sizes into OB size differences. |
| `[z]` | Check `submit_zero` and submit a zero tick before the current tick. |
| `[Z]` | Legacy full-book-to-PRL extraction; deprecated for new work. |
| `[2]` | Legacy full-book-to-OB extraction. |
| `[p]` | Legacy participant-count book-diff support. |

Modifiers can be combined where the runtime supports the combination. For example, `type[is]` means inclusive snapshot-aware behavior.

### Field modifier summary

| Modifier | Meaning |
|---|---|
| `[k]` | Marks a PRL price-level key field. |
| `[o]` | Marks an OB order-identifier field used by `[O]`. |

Use `[k]` for price-level identity and `[o]` for order identity. Do not interchange them.

### Image and snapshot messages
Image handling has separate cache and type rules.

- `temp` and `after` expressions still run for image messages.
- Type conditions do not apply to image messages by default.
- `[s]` makes a type condition apply to image messages.
- Use `( is_image )` only when an expression must distinguish image and data messages.
- Do not add `is_image` checks to ordinary fields without a requirement.

### Quality messages
Quality-message behavior depends on the type modifier.

- `[q]` skips quality messages for the type.
- A dynamic `type_expr` may not be known early enough for a quality message.
- Quality messages can therefore be skipped when the dynamic output type is not yet known.

## Expression Language

### Expression syntax
Expressions use a small LISP-like prefix language.

```text
( function_name argument1 argument2 ... )
```

Examples:

```text
( get price )
( + ( get bid ) ( const 1 ) )
( if ( exists price ) ( frac price ) ( const nul ) )
```

The first token after `(` is the function name. Remaining tokens are arguments. Nested expressions are evaluated recursively.

The language does not provide:

- Infix arithmetic.
- User-defined functions.
- General variable binding or `let`.
- List literals.
- Arbitrary LISP evaluation forms.

Persistent state must use `temp` or `after`. Literal values use `const`.

### Parser rules

- Put spaces around parentheses and between tokens.
- A continuation line in a multi-line expression must start with whitespace.
- An unquoted atom cannot contain whitespace or quotes.
- A double-quoted atom can contain spaces.
- Supported quoted escapes include `\n`, `\t`, `\"`, and `\xHH`.
- `nul` without quotes is the null value.
- `""` is an empty string and is not null.
- The `=` character belongs to configuration statements, not expression arithmetic.

Readable multi-line example:

```text
type TRD =
   ( and
      ( exists price )
      ( exists size )
      ( neq ( get condition ) X )
   )
```

### Values and implicit conversion
Expression values have implicit runtime types:

- `int`
- `long`
- `double`
- `string`
- `null`

Conversion to a destination field type is automatic and best effort.

- Converting `hello` to a number produces zero and may generate a warning.
- Converting `1hello` consumes the numeric prefix and may generate a warning.
- Always choose explicit conversions when malformed input is possible.

### Null, zero, empty string, and NaN
These values have different meanings.

- `nul` means no value.
- `0` is a numeric zero.
- `""` is an empty string.
- `( nan )` produces a quiet NaN double.

Use the correct value for feed semantics:

- Use `( const nul )` to propagate no value or leave a `temp` unchanged.
- Use `( const 0 )` to explicitly clear a numeric value.
- Use `( const "" )` to explicitly clear a string.
- Use `( nan )` when the runtime requires a NaN, notably for an OB price lookup in `[O]` mode.

A condition is true when its result is non-null and converts to a non-zero integer. Null is false in a condition.

### Short-circuit behavior
Logical functions control evaluation order.

- `and` stops at the first false result.
- `or` stops at the first true result.
- `sequential_eval` evaluates every expression in order and returns the final result.
- Use `sequential_eval` only when ordered evaluation or side effects are intentional.

### Choosing comparison functions

| Need | Function | Semantics |
|---|---|---|
| Check whether any input field exists | `exists` | Returns `1` when any listed field is present. |
| Compare a vendor code as text | `value_eq` | Compares field values as strings. |
| Compare numeric values | `cmp` | Performs numeric comparison using a relation. |
| Compare expression values as strings | `eq` or `neq` | String equality or inequality; `eq` treats nulls as equal. |
| Select the first available value | `any` or `getone` | Returns the first non-null result. |
| Preserve cached state on absence | `temp` assigned from `get` | A null `temp` result leaves the old value unchanged. |

## Expression Function Reference

### Field access and message inspection

| Function | Signature | Behavior |
|---|---|---|
| `const` | `value` | Returns a literal value. Use `const nul` for null. |
| `get` | `fieldid` | Returns a message field or null when absent. |
| `getone` | `fieldid1 ...` | Returns the first non-null input field. |
| `any` | `expr1 ...` | Returns the first non-null expression; later expressions may not run. |
| `exists` | `fieldid1 ...` | Returns `1` when any field exists. ASCII empty fields count as absent. |
| `temp` | `temp_name` | Reads a value declared by `temp` or `after`. |
| `frac` | `fieldid` | Parses fractional-price text such as `10 1/2` or `10.5`. |
| `frac_expr` | `expr, temp` | Converts an expression to a fractional-price value; verify the runtime signature. |
| `field_count` | none | Returns a loader-dependent field count. ASCII loaders count non-empty fields. |
| `fields_belong_to_set` | `fieldid1 ...` | Returns `1` when no message field is outside the listed set. |
| `msg_has_structure` | `fieldid1 ...` | Returns `1` when the message contains only the listed fields. |
| `empty_or_spaces` | `fieldid1 ...` | Returns `1` when a field is absent or contains only spaces. |
| `datadate` | none | Returns the loader data date; unsupported by memory loaders. |

### Flow control and logical functions

| Function | Signature | Behavior |
|---|---|---|
| `if` | `condition true_expr false_expr` | Evaluates the condition and selects one result. |
| `switch` | `expr default [key expr]...` | Uses the string result as a key and returns the matching expression. |
| `sequential_eval` | `expr1 ...` | Evaluates all expressions and returns the last result. |
| `and` | `expr1 expr2 ...` | Logical AND with short-circuit evaluation. |
| `or` | `expr1 expr2 ...` | Logical OR with short-circuit evaluation. |
| `not` | `expr` | Logical negation. |
| `eq` | `expr1 expr2` | String equality; nulls compare equal. |
| `neq` | `expr1 expr2` | Inverse string equality. |
| `cmp` | `relation expr1 expr2` | Numeric comparison using `eq`, `ne`, `le`, `lt`, `gt`, or `ge`. |
| `value_eq` | `fieldid value1 ...` | Compares a message field to text values. |
| `symbol_eq` | `value` | Fast comparison with the current or original symbol. |
| `is_null` | `expr` | Returns `1` for null and `0` otherwise. |
| `expr` | expression with `and`, `or`, `not`, `[ ]` | Supports documented infix-like logical notation. `not` binds strongest. |
| `bound_crossed` | `temp_name bound_time` | Detects crossing a GMT intraday time and advances an integer temp by a day. |
| `nonzero` | `fieldid1 ...` | Refinitiv-specific check for a digit from `1` through `9`. |
| `regex_matches` | `pattern expr ["i"]` | POSIX extended regular-expression match; `i` enables case-insensitive matching. |

Example of the documented logical helper:

```text
( expr [ ( value_eq type TRD QTE ) or ( exists status ) ] and not ( exists error ) )
```

### Arithmetic and binary functions

| Function | Signature | Behavior |
|---|---|---|
| `+`, `-`, `*`, `/` | `expr1 expr2` | Double arithmetic; null operands normally produce null. |
| `longint_plus` | `expr1 expr2` | 64-bit integer addition. |
| `longint_minus` | `expr1 expr2` | 64-bit integer subtraction. |
| `longint_mult` | `expr1 expr2` | 64-bit integer multiplication. |
| `longint_div` | `expr1 expr2` | 64-bit integer division. |
| `longint_mod` | `expr1 expr2` | 64-bit integer remainder. |
| `decimal_plus` | `expr1 expr2` | Decimal addition. |
| `decimal_minus` | `expr1 expr2` | Decimal subtraction. |
| `decimal_mult` | `expr1 expr2` | Decimal multiplication. |
| `decimal_div` | `expr1 expr2` | Decimal division. |
| `abs` | `expr` | Absolute value. |
| `neg` | `expr` | Negated value. |
| `ceil` | `expr` | Smallest integer at or above the value. |
| `floor` | `expr` | Largest integer at or below the value. |
| `sqrt` | `expr` | Square root; null normally propagates. |
| `power` | numeric arguments | Raises a value to a power. |
| `exp` | `expr` | Exponential function. |
| `log` | `expr` | Natural logarithm. |
| `log10` | `expr` | Base-10 logarithm. |
| `mod` | `expr1 expr2` | Converts operands to 64-bit integers and returns the remainder. |
| `bit_and` | `expr1 expr2` | 64-bit bitwise AND. |
| `bit_or` | `expr1 expr2` | 64-bit bitwise OR. |
| `bit_xor` | `expr1 expr2` | 64-bit bitwise XOR. |
| `bit_not` | `expr` | 64-bit bitwise complement. |
| `nan` | none | Returns a quiet NaN double. |
| `binint` | `expr is_network_order` | Converts binary text to a 64-bit integer; flag is literal `0` or `1`. |
| `ntoh` | `expr` | Converts network-order binary text; equivalent to `binint expr 1`. |
| `binasciistr` | `expr` | Converts hexadecimal text to ASCII. `0x` is optional. |

### String functions

| Function | Signature | Behavior |
|---|---|---|
| `strcat` | `expr1 ...` | Concatenates strings; null becomes an empty string. |
| `strlen` | `expr` | Returns string length; null becomes `0`. |
| `strless` | `expr1 expr2` | Lexicographic comparison; null becomes an empty string. |
| `strlike` | `pattern expr` | SQL `LIKE`; `%` matches a sequence and `_` matches one character. |
| `strsearch` | `expr1 expr2 [pos]` | Searches for a string; negative positions count from the end. |
| `strsub` | `expr old new` | Replaces all occurrences; can be expensive. |
| `substr` | `expr index [length]` | Returns a bounded substring; null input or index returns null. |
| `token` | `expr index separator` | Returns a delimiter token; positive indexes start at zero and negative indexes start at `-1`. |
| `trim` | `expr` | Removes leading and trailing whitespace. |
| `lower` | `expr` | Converts text to lowercase. |
| `upper` | `expr` | Converts text to uppercase. |
| `unsigned_long_str` | `expr` | Converts a long to text using unsigned interpretation. |
| `regex_extract` | `pattern expr output ["i"]` | Returns text selected by `\0` through `\9` back-references. |
| `regex_replace` | `pattern expr replacement ["i"] ["g"]` | Replaces the first match or all matches with `g`. |
| `map_using_file` | `filename expr refresh_freq` | Looks up a string key in a key/value file. |

Regex escaping rules:

- An unquoted pattern without spaces can use one backslash.
- A quoted pattern must escape backslashes according to string syntax.
- A quoted replacement back-reference uses a form such as `"\\1TWI"`.

`map_using_file` rules:

- Empty lines are ignored.
- Lines beginning with `#` are not comments; comments are not allowed in the mapping file.
- Keys and values may be quoted.
- Quotes and backslashes inside quoted keys or values must be escaped.
- The first file load fails fatally when the file cannot be read.
- A refresh error is logged and the previous mapping is retained when possible.
- Refresh frequency `0` disables refresh.
- Refresh timing uses message time after initial startup, so archive and memory behavior can differ.
- Resolve relative paths against `MAP_USING_FILE_PATH` when that variable is set.

### Time and date functions

| Function | Signature | Behavior |
|---|---|---|
| `date` | `expr [format ...]` | Parses a date to `YYYYMMDD`; default format is `[D]D MMM YYYY`. |
| `time` | `expr format timezone` | Parses text to a millisecond Unix timestamp. |
| `nsectime` | `expr format timezone` | Parses text to a nanosecond Unix timestamp. |
| `time_format` | `expr format [timezone]` | Formats a millisecond timestamp; default timezone is GMT. |
| `nsectime_format` | `expr format [timezone]` | Formats a nanosecond timestamp. |
| `timeoffset` | `expr` | Parses `HH:MM[:SS[.mmm]]` as GMT intraday time. |
| `offset_time_tz` | `temp_name timezone expr` | Converts intraday time to absolute milliseconds using a non-modified long temp. |
| `dtime` | `expr` | Converts floating-point Unix seconds to milliseconds. |
| `wombat_time` | `expr [timezone]` | Handles absolute or relative milliseconds, floating seconds, and intraday text. |
| `wombat_nsectime` | `expr [timezone]` | Provides `wombat_time` behavior with nanosecond output. |
| `msec_to_nsec` | `expr` | Converts milliseconds to nanoseconds. |
| `nsec_to_msec` | `expr` | Converts nanoseconds to milliseconds. |
| `msg_timestamp` | none | Returns the original message timestamp in milliseconds. |
| `msg_timestamp_nanos` | none | Returns the original message timestamp in nanoseconds. |
| `msecusecs` | none | Returns the sub-millisecond microsecond portion of the message timestamp. |
| `get_time_usec` | none | Returns current wall-clock time in microseconds; Windows resolution is limited. |

Time parsing requirements:

- `time` and `nsectime` require both a format and a timezone argument.
- The timezone argument is required even when the format ignores timezone.
- Quote formats containing spaces.
- Use `%J` instead of `%q` for fractional seconds when possible.

Examples:

```text
field EXCH_TIME msectime =
   ( time ( get vendor_time ) "%Y-%m-%d %H:%M:%S%J" EST5EDT )
field EVENT_TIME nsectime =
   ( nsectime ( get time_text ) "%&%H:%M:%S%J" GMT )
field SESSION_TIME timeoffset = ( timeoffset ( get session_time ) )
```

Time heuristics:

- `offset_time_tz` chooses a date that is no more than five minutes ahead of message time.
- `%&` uses the message day and selects the preceding day when the parsed time is more than one minute ahead.
- `wombat_time` uses the previous day when the result is more than twelve hours ahead.

### Loader, symbol, and diagnostic functions

| Function | Signature | Behavior |
|---|---|---|
| `symbol` | none | Returns the symbol visible to the normconfig. |
| `orig_symbol` | none | Returns the symbol before an `exch_config` `symbol_override`. |
| `is_image` | none | Returns `1` for an image or snapshot message. |
| `current_input_file` | none | Returns the current ASCII/XML input filename. |
| `current_input_file_path` | none | Returns the input path or ZIP inner filename; `<stdin>` is used for stdin. |
| `current_input_line` | none | Returns the current 1-based ASCII line number. |
| `msgtext` | none | Returns source-specific field/value text; usually very slow. |
| `get_temps` | none | Returns a diagnostic string containing temp and after values; slow. |
| `printif` | `condition expr1 ...` | Prints following expressions when true and always returns `1`. |
| `dieif` | `condition message` | Prints and exits with status `1` when true; testing only. |
| `stopif` | `condition message` | Gracefully stops an RT loader when true. |
| `sleep` | `milliseconds` | Sleeps the normalization thread and returns `1`. |
| `apply_page_update` | `original update` | Applies a replacement or encoded offset/size update. |
| `check_temp_book` | `0` or `1` | Validates legacy `new_*` book temps and can log problems. |
| `extract_2d_matrix_columns` | `columnid...` | Builds a typed two-dimensional matrix from generic matrix columns. |

`msgtext`, `get_temps`, and `sleep` can materially affect performance. Use them deliberately and remove temporary diagnostics before deployment.

### ACTIV-specific functions

| Function | Signature | Behavior |
|---|---|---|
| `activ_get` | `fieldid [reset_field]` | Reads a field and returns zero when the reset field is set. |
| `activ_get_time` | `time_field date_field timezone` | Combines date and time into an absolute millisecond timestamp. |
| `activ_get_time_nanos` | `time_field date_field timezone` | Nanosecond version of `activ_get_time`. |

### Analytic functions
Analytic functions use the `analytics.` prefix.

```text
field ROUNDED_PRICE double = ( analytics.ROUND_DOUBLE ( get price ) 4 )
field NORMALIZATION_TIME nsectime = ( analytics.NOW )
```

- Analytic datetime values use nanosecond Unix timestamps.
- Convert units with `msec_to_nsec` or `nsec_to_msec`.
- Functions that depend on a tick or query are not supported in normalization.
- Variable-argument analytic functions and matrix analytic functions are not supported according to the supplied documentation.

### Global maps
`global_map` stores string-to-string state shared across all symbols.

```text
( global_map update map_name key1 value1 key2 value2 )
( global_map get map_name key )
( global_map size map_name )
( global_map delete map_name key )
( global_map reset map_name )
```

- `update` returns the number of new keys.
- Null keys are ignored with a warning.
- Null values become empty strings.
- `get` returns null for an absent key.
- `delete` warns for null or absent keys.
- `reset` clears the map.
- State is shared across symbols and can be shared accidentally across normalization files.
- Use unique map names and extensive comments.
- RT memory loading can process mounts in parallel; RT archive loading is sequential.

## Time Format Specifiers

### Parsing specifiers
These specifiers are used by `time` and `nsectime`.

| Specifier | Meaning |
|---|---|
| `%a`, `%A` | Weekday names; accepted or ignored without error. |
| `%b`, `%h`, `%B` | Abbreviated or full English month names; case-insensitive. |
| `%d`, `%e` | Day of month; `%e` allows a leading space. |
| `%m` | Month number. |
| `%H` | 24-hour hour. |
| `%I`, `%p` | 12-hour hour and AM/PM; use together. |
| `%M`, `%S` | Minute and second. |
| `%r`, `%R`, `%T` | Common composite time forms. |
| `%y`, `%Y` | Two-digit or four-digit year. `%y` maps `00`-`40` to the 21st century and `41`-`99` to the 20th. |
| `%%` | Literal percent. |
| `%*` | Skip an alphanumeric sequence. |
| `%@` | Skip an alphabetic sequence. |
| `%.` | Skip exactly one arbitrary character. |
| `%q` | Up to three fractional millisecond digits; deprecated for new work. |
| `%J` | Optional dot plus up to nine fractional digits; preferred for fractions. |
| `%'` | Optional `.mmm` or end of string; legacy millisecond form. |
| `%Q` | Hundredths of a second, up to two digits. |
| `%+` | Milliseconds since midnight. |
| `%~` | Nanoseconds since midnight. |
| `%-` | Unix milliseconds; timezone is ignored but remains syntactically required. |
| `%U` | Unix microseconds. |
| `%N` | Unix nanoseconds. |
| `%#` | Unix timestamp as an integer. |
| `%&` | Relative-to-message-day marker; must be first and cannot be followed by date components. |

### Formatting specifiers
`time_format` and `nsectime_format` support a smaller documented subset:

- `%Y`
- `%y`
- `%m`
- `%d`
- `%H`
- `%M`
- `%S`
- `%q`
- `%J`
- `%%`

Do not assume every parsing specifier is valid for formatting.

### Fractional-second behavior
Use `%J` for fractional seconds.

- `%q` accepts at most three digits.
- `%q` has fractional-width caveats; `.1` is interpreted as one millisecond, not one hundred milliseconds.
- `%J` accepts a dot and up to nine digits.
- `%J` pads shorter fractions to nanosecond precision.

## Stateful Normalization

### `temp` cache
A `temp` declaration maintains per-symbol state before type matching.

```text
temp <name> <int|long|ulong|double|string> = ( <expression> )
```

Rules:

- The cache is associated with a symbol.
- A non-null expression result replaces the cached value.
- A null result leaves the previous value unchanged.
- Cache types do not include `byte`, `short`, `uint`, `decimal128`, `matrix`, or time field types.
- Declare all `temp` statements before the first type.

Partial-update pattern:

```text
temp BID_PRICE_CACHE double = ( frac bid_price_in )
temp BID_SIZE_CACHE int = ( get bid_size_in )
temp ASK_PRICE_CACHE double = ( frac ask_price_in )
temp ASK_SIZE_CACHE int = ( get ask_size_in )

type QTE = ( exists bid_price_in bid_size_in ask_price_in ask_size_in )
field BID_PRICE double = ( temp BID_PRICE_CACHE )
field BID_SIZE int = ( temp BID_SIZE_CACHE )
field ASK_PRICE double = ( temp ASK_PRICE_CACHE )
field ASK_SIZE int = ( temp ASK_SIZE_CACHE )
```

Use this pattern only when an absent input means unchanged. Do not use it when an absent input means that the level must be removed.

### `after` cache
An `after` declaration maintains per-symbol state after the current tick is processed.

```text
after <name> <int|long|ulong|double|string> = ( <expression> )
```

- The current tick sees the previous `after` value.
- The new result becomes visible after type and field processing.
- Use `after` for previous-state comparisons.
- Handle the first message explicitly when the previous value can be null.

Example:

```text
after previous_size int = ( get size )

type TRD = ( exists size )
field SIZE_CHANGE int = ( - ( get size ) ( temp previous_size ) )
```

### Dynamic symbol and type
A type can override the output symbol and type.

```text
symbol = ( <expression> )
type_expr = ( <expression> )
```

Normconfig `symbol` behavior:

- Evaluated per output tick.
- Can vary between ticks.
- Does not change the per-original-symbol temp association.
- `( symbol )` returns the original incoming symbol in this situation.

`type_expr` behavior:

- Selects the output type dynamically.
- Must be known early enough for quality messages to be submitted.
- May cause early quality messages to be skipped when the type is unknown.
- Should cache expensive inputs in `temp` when possible.

### Timestamp override
A type can override its output timestamp.

```text
timestamp = ( <expression> )
```

- The expression must return a Unix timestamp in milliseconds as a `long`.
- `nul` preserves the original timestamp.
- `msg_timestamp` always returns the original message timestamp.
- Later types still use the original message timestamp.
- The runtime does not document validation of the resulting timestamp.
- Keep daily-database timestamps on the correct day.
- Keep output timestamps non-descending per symbol.
- Do not use timestamp changes as a correction or cancellation mechanism.

## PRL Price-Level Ticks

### PRL identity
A PRL series represents price-level modifications.

- Mark at least one field with `[k]`.
- Multiple `[k]` fields form a joint key in declaration order.
- Price is normally the key.
- Price plus market-maker ID is a valid composite key.
- Do not mark ordinary order fields with `[k]`.

Example:

```text
type PRL = ( const 1 )
field[k] PRICE double = ( get price )
field[k] MARKET_MAKER_ID string[20] = ( get mm_id )
field SIZE int = ( get size )
```

### PRL correction fields
Correction-capable PRL types normally declare these fields explicitly:

```text
field TICK_STATUS int = ( const 0 )
field DELETED_TIME msectime = ( const 0 )
```

The fields are required by the documented correction and deletion behavior. Include them even when normal ticks initialize both values to zero.

### Minimal PRL template

```text
type PRL = ( const 1 )
field[k] PRICE double = ( get price )
field BUY_SELL_FLAG int = ( get side )
field SIZE int = ( get size )
field RECORD_TYPE string[1] 1 = ( const R )
field TICK_STATUS int 1 = ( const 0 )
field DELETED_TIME msectime 1 = ( const 0 )
```

## OB Order Ticks

### OB identity
An OB series represents order-level updates.

- Use one or more `[o]` fields for the order identifier.
- Multiple `[o]` fields form a composite identifier.
- Do not use `[k]` unless the output truly represents price levels.
- The order identifier must be stable across updates.

### Differential order sizes
The `[O]` type modifier converts absolute input sizes into order-size differences.

```text
type[O] OB = ( const 1 )
field[o] ORDER_ID string[32] = ( get order_id )
field SIZE int = ( get absolute_size )
```

The runtime tracks the previous size for each `[o]` identifier and emits current size minus previous size.

When an order update omits price:

- Populate `PRICE` with `( nan )` when the runtime must recover price from the order identifier.
- Ensure the order identifier and size state are valid before relying on recovery.

### OB template with internal fields

```text
type[O] OB = ( const 1 )
field PRICE double = ( get price )
field BUY_SELL_FLAG int = ( get side )
field[o] ORDER_ID string[32] = ( get order_id )
field SIZE int = ( get absolute_size )
field RECORD_TYPE string[1] 1 = ( const R )
field TICK_STATUS int 1 = ( const 0 )
field DELETED_TIME msectime 1 = ( const 0 )
```

## Zero Ticks and Book Resets

### `[z]` zero-tick modifier
A type with `[z]` checks an integer cache named `submit_zero` before emitting its tick.

- A non-zero `submit_zero` causes a zero tick to be submitted first.
- The zero tick resets the normalized book representation.
- The mechanism is useful when the feed has an implicit recap or reset.

Example:

```text
temp submit_zero int =
   ( and
      ( value_eq is_recap 1 )
      ( neq ( temp previous_recap_seq ) ( get recap_seq ) )
   )
after previous_recap_seq string = ( get recap_seq )

type[z] PRL = ( const 1 )
field[k] PRICE double = ( get price )
field SIZE int = ( get size )
field RECORD_TYPE string[1] 1 =
   ( if ( value_eq is_recap 1 ) ( const A ) ( const R ) )
field TICK_STATUS int 1 = ( const 0 )
field DELETED_TIME msectime 1 = ( const 0 )
```

### Initial-book reset recommendation
Use `FETCH_INITIAL_BOOK_IN_LOADER` when the loader supports it.

- It is preferred to manually relying on `[z]` for initial-book retrieval.
- Database auto-insertion of a zero tick does not reset `[O]` order-size state inside the normalizer.
- Use `[z]` or the loader initial-book mechanism when the order ID-to-size map must be reset.

## Legacy Full-Book Extraction

### Legacy `[Z]` and `[2]`
Legacy modifiers convert fixed-depth full-book messages into incremental ticks.

- `[Z]` converts a full book to PRL ticks.
- `[2]` converts a full book to OB ticks.
- `[p]` adds legacy participant-count diffing.
- `[Z]` is deprecated for new work.
- Prefer `feature book_diff` for new full-book normalization.

Legacy extraction uses specially named state variables such as:

```text
temp new_bid1 double = ( ... )
temp new_bidsize1 int = ( ... )
temp bidtime1 long = ( const nul )
temp new_ask1 double = ( ... )
temp new_asksize1 int = ( ... )
temp asktime1 long = ( const nul )
temp stamp int = ( const nul )

after old_bid1 double = ( temp new_bid1 )
after old_bidsize1 int = ( temp new_bidsize1 )
after old_ask1 double = ( temp new_ask1 )
after old_asksize1 int = ( temp new_asksize1 )

type[Z] PRL = ( value_eq book_message_type B )
```

Legacy null and deletion semantics:

- A null `new_*` temp means unchanged.
- Use explicit zero when an absent input means that a level no longer exists.
- Initial extraction is conceptually a zero tick followed by `A` records.
- Later differences are grouped with begin and end ticks.
- Participant counts use `new_bidnumpartsN`, `new_asknumpartsN`, and matching `old_*` after values.

## Custom Type Features

### Custom type structure
Custom features are supplied by OneTick. Users configure existing features but cannot define new feature implementations.

```text
custom type[<modifiers>] <TYPE_NAME> = ( <condition> )
feature <feature_name>
<feature-specific statements>
end

<ordinary output fields and correction statements>
```

The feature block must appear before ordinary output fields. The standalone `end` terminates the feature block.

## `book_diff` Feature

### `book_diff` purpose
`book_diff` converts fully aggregated, level-numbered book updates into PRL difference ticks.

The module:

- Maintains a current implied book.
- Maintains the previous valid book.
- Applies per-level input updates to the current book.
- Compares current and previous books.
- Emits PRL changes.
- Promotes the current book after generation.

The input sequence should begin with a full book. Subsequent updates overwrite fields at a side and level.

### `book_diff` initialization statements

| Statement | Requirement and meaning |
|---|---|
| `set levels <number>` | Required maximum depth; precedes bid and ask assignments. |
| `set per_level_fields 'name' type ...` | Required per-level schema. Ordinary books require `price` and `size`; positional books also require `position`. |
| `set generate = ( condition )` | Controls when current and previous books are compared. |
| `set bid <field> <level> = ( expression )` | Updates one bid field at one level. |
| `set ask <field> <level> = ( expression )` | Updates one ask field at one level. |
| `set clear_below_last_level 0 or 1` | With `1`, zero size at a level deletes that level and all lower levels. Default is `0`. |
| `set fast_diffing 0 or 1` | Optimizes ordinary books when prices do not change. Invalid for positional books. |
| `set optimize_expression_eval 0 or 1` | Skips irrelevant level expressions using message-field dependencies. |
| `set verify 0 or 1 0 or 1` | Enables validity gating and optional issue logging. |
| `set keys { 'name' type ...}` | Maintains separate books per non-price key tuple. |
| `set fetch_initial_book_in_db 0 or 1` | Fetches a preceding midnight book for cross-day handling. |

The `0 or 1` notation above means write the literal value `0` or `1` in a config.

### `book_diff` ordinary and positional books
Ordinary books require:

- `price` per level.
- `size` per level.

Positional books additionally require:

- `position` per level.

For ordinary books:

- Price defines aggregation and becomes the PRL key.
- Size determines whether a level is present.
- Zero size means an empty level.
- Zero price remains a valid price value.

`fast_diffing` is for ordinary books and must not be used for positional books.

### `book_diff` update semantics
Every message evaluates configured bid and ask expressions.

- A non-null result updates current-book state.
- A null result leaves the current value unchanged.
- Use `( get input_field )` when absence means unchanged.
- Use an explicit zero branch when absence means empty or deleted.

Unchanged example:

```text
set bid price 1 = ( get bid_price_1 )
```

Deleted-level example:

```text
set bid size 1 =
   ( if ( exists bid_size_1 ) ( get bid_size_1 ) ( const 0 ) )
```

### `book_diff` generation and validation
`generate` controls when the current book is diffed.

- Use it when one logical book update spans multiple messages.
- Generated changes are enclosed in begin and end group ticks.
- Before the first generated tick, the module attempts to obtain the preceding book.
- If no preceding book is available, the module emits a zero tick.
- `verify` checks price ordering, empty-level consistency, and zero-size rules.
- When the current book is invalid, changes accumulate in current state.
- The previous valid book remains intact while generation is gated by validity.
- The second `verify` flag logs specific validity issues.

### `book_diff` example

```text
custom type PRL = ( const 1 )

feature book_diff
set levels 3
set per_level_fields 'price' double 'size' int 'num_participants' int
set generate = ( const 1 )
set verify 1 1

set bid price 1 = ( if ( exists bid_price_1 ) ( get bid_price_1 ) ( const 0 ) )
set bid size 1 = ( if ( exists bid_size_1 ) ( get bid_size_1 ) ( const 0 ) )
set ask price 1 = ( if ( exists ask_price_1 ) ( get ask_price_1 ) ( const 0 ) )
set ask size 1 = ( if ( exists ask_size_1 ) ( get ask_size_1 ) ( const 0 ) )
# Repeat assignments for every configured level.
end

field[k] PRICE double = ( const nul )
field SIZE int = ( const nul )
field NUM_PARTICIPANTS int = ( const nul )
field BUY_SELL_FLAG int 1 = ( const nul )
field DELETED_TIME msectime 1 = ( const 0 )
field TICK_STATUS int 1 = ( const 0 )
```

## `book_amd` Feature

### `book_amd` purpose
`book_amd` processes add, modify, delete, and execution instructions for aggregated book levels.

- It supports multiple book layers per instrument.
- Each layer maintains an independent book.
- Layer IDs must be stable and unique for the instrument.
- Reused or changed layer IDs can collapse books or produce incorrect state.

### `book_amd` initialization

```text
custom type[i] PRL = ( value_eq message_kind R Z )
feature book_amd
layer_id = ( get layer_id_in )
level = ( get level_in )
command = ( get table_command )
level_count = ( get level_count_in )
old_level = ( get old_level_in )
level_numbering = 0
book_depth = ( get book_depth_in )
end
```

Parameters:

- `command` is mandatory.
- `layer_id` defaults to layer `0`.
- `level` is required for commands that operate on a level.
- `old_level` is required by `MOD_ORDER`.
- `level_count` is used by interval deletion.
- `level_numbering` defaults to `0`; internal level is `level - level_numbering` when set.
- `book_depth` limits maximum depth.
- `fetch_initial_book_in_db` requests an initial database book.
- `force_order_id_checking` validates `ORDER_ID` during modifications and removals.
- `handle_qh_magic_prices` enables special QH price handling.

When QH magic prices are enabled:

- Normal prices use `PRICE_TYPE = N`.
- Magic prices are converted to negative bid values before database submission.
- Negative values sort at the database book tail.
- The local cache retains the magic-price ordering at the top.

### `book_amd` command values

| Value | Command | Effect |
|---:|---|---|
| `1` | `ADD` | Insert at the level and push following levels down. |
| `2` | `DEL` | Remove the level and pull following levels up. |
| `3` | `DEL_ALL` | Remove all records in the current layer. |
| `4` | `DEL_ALL_WORSE` | Delete the specified level and all worse levels. |
| `5` | `DEL_ALL_LAYERS` | Delete all records from all layers and emit a zero tick. |
| `6` | `DEL_SIDE` | Delete all records on the specified side. |
| `7` | `DEL_WORSE` | Delete the specified side from the level onward. |
| `8` | `DEL_BETTER` | Delete the specified side through the level. |
| `9` | Reserved | Do not use unless the runtime documents it. |
| `10` | `DEL_INTERVAL` | Delete `level_count` records from the level on the side. |
| `11` | `EXEC` | Update the level and erase levels before it. |
| `12` | `MOD` | Modify the record at the level. |
| `13` | `REMOVE_AND_APPEND` | Remove the level and append a new entry. |
| `14` | `REPLACE` | Remove and insert a new item at the same level. |
| `15` | `UPDATE_LEVEL` | Update all data except price and reuse cached price. |
| `16` | `MOD_ORDER` | Remove `old_level` and add new values at `level`. |
| `17` | Reserved | Do not use unless the runtime documents it. |
| `18` | Reserved | Do not use unless the runtime documents it. |
| `19` | Reserved | Do not use unless the runtime documents it. |
| `20` | `BEGIN_GROUP` | Submit a begin-group `B` tick. |
| `21` | `END_GROUP` | Submit an end-group `E` tick. |
| `22` | `BEGIN_AND_DEL_WORSE` | Begin a group, then perform `DEL_WORSE`. |
| `23` | `BEGIN_AND_DEL_INTERVAL` | Begin a group, then perform `DEL_INTERVAL`. |

Evaluation rules:

- The module evaluates `command` first.
- For commands other than `DEL_ALL_LAYERS`, it evaluates `layer_id` and `level`.
- `DEL_INTERVAL` also evaluates `level_count`.
- A null required value prevents the corresponding change.
- Declare all output fields after the feature `end`.

## `ctf_orders` Feature

### `ctf_orders` purpose
`ctf_orders` processes order-keyed updates identified by order ID.

It supports:

- Complete book resets.
- Bid-side and ask-side resets.
- Refresh messages.
- Stale-order deletion.
- Status messages.
- Depth-mode selection.
- Query-tag initialization.

### `ctf_orders` parameters

```text
feature ctf_orders
depth_mode = ( <condition> )
is_reset = ( <condition> )
is_ask_side_reset = ( <condition> )
is_bid_side_reset = ( <condition> )
is_refresh = ( <condition> )
query_tag_value = ( <expression> )
is_status_message = ( <condition> )
next_order = ( <expression> )
prev_order = ( <expression> )
skip_unknown_order_warnings = ( <condition> )
skip_order_removed_by_refresh_warnings = ( <condition> )
end
```

Parameter meanings:

- `depth_mode` identifies symbols collected with depth data.
- `is_reset` clears the complete symbol book.
- `is_ask_side_reset` clears the ask side.
- `is_bid_side_reset` clears the bid side.
- `is_refresh` identifies refresh messages and triggers validation.
- `query_tag_value` supplies the initialization query tag.
- `is_status_message` identifies status messages.
- `next_order` and `prev_order` provide refresh boundaries.
- The two `skip_*_warnings` conditions suppress selected warnings.

### `ctf_orders` refresh logic
Refresh messages use:

- Current order ID, commonly token `308`.
- Next order ID, commonly token `376`.
- Previous order ID, commonly token `377`.

Deletion rules:

- A zero previous ID deletes all IDs lower than the current ID.
- A zero next ID deletes all IDs higher than the current ID.
- Otherwise, stale orders strictly between the current ID and each boundary are removed.

### `ctf_orders` example

```text
custom type PRL = ( exists 60 61 58 59 416 5001 )
feature ctf_orders
is_reset = ( exists 416 )
is_ask_side_reset = ( and ( value_eq 308 0 ) ( exists 61 ) )
is_bid_side_reset = ( and ( value_eq 308 0 ) ( exists 59 ) )
is_refresh = ( value_eq 24 1 )
query_tag_value = ( get 5026 )
is_status_message = ( exists 5001 )
next_order = ( get 376 )
prev_order = ( get 377 )
end

descriptor_property PRICE_NOT_KEY 1
field[k] ORDER_ID long 1 = ( get 308 )
field PRICE double 1 = ( getone 58 60 )
field SIZE long = ( getone 59 61 )
field BUY_SELL_FLAG int 2 =
   ( if ( exists 58 59 ) 0 ( if ( exists 60 61 ) 1 nul ) )
field RECORD_TYPE string[1] 2 = ( const R )
field TICK_STATUS int 9 = ( const 0 )
field DELETED_TIME msectime 9 = ( const 0 )
```

`accumulate_book = ( const 1 )` appears in one supplied example but is not part of the formal parameter list. Treat it as feed- or version-specific and verify support before use.

## Corrections and Cancellations

### Correction type structure
Corrections and cancellations belong inside a matching type.

```text
type TRD = ( exists price )
field PRICE double = ( frac price )
field SIZE int = ( get size )
field SEQ_NUM int = ( get seq_num )
field CONDITION string[1] = ( get condition )
field DELETED_TIME msectime = ( const 0 )
field TICK_STATUS int = ( const 0 )

insert = ( value_eq condition C )
cancel = ( value_eq condition X )
matchmethod findseqnum SEQ_NUM SEQ_NUM
```

Rules:

- `insert` and `cancel` are evaluated only after the containing type matches.
- When both exist, `insert` is evaluated first.
- If `insert` is true, `cancel` is not evaluated.
- A correction or cancellation requires `matchmethod`.
- Explicitly declare `DELETED_TIME` and `TICK_STATUS`.

### Matching methods

```text
matchmethod findseqnum <original_field> <correction_field> [max_days]
matchmethod multi_field_compare <orig1> <corr1> [<orig2> <corr2> ...] [max_days]
```

`findseqnum` rules:

- Both named fields must be `int`.
- Any numeric identifier can be used; it need not be called a sequence number.
- The latest matching tick is selected.

`multi_field_compare` rules:

- Each field pair must have compatible categories.
- Both fields must be strings, both numeric, or both time/integer-like.
- Values must be equal unless the correction-side value is a default.
- Numeric default is `0`.
- String default is empty string.
- If every correction-side field is default, the correction matches any tick.
- Matching selects the latest matching tick.

### Correction methods

```text
correctmethod copy
correctmethod copy_fields PRICE SIZE
correctmethod copy_existing_fields
correctmethod copy_non_default_fields
```

- `copy` replaces the original with the correction and is the default.
- `copy_fields` copies only named fields.
- `copy_existing_fields` copies only non-null correction fields.
- `copy_non_default_fields` copies only correction fields that are not default.

### Historical insertion
Historical insertion adds a tick at a specified timestamp.

```text
insert_at_specific_time = ( <condition> )
insertion_time = ( <expression> )
```

- `insertion_time` must produce a Unix millisecond timestamp.
- `insert_at_specific_time` requires `insertion_time`.
- If `insert` or `cancel` exists and is true, historical insertion is not evaluated.
- Explicit `DELETED_TIME` and `TICK_STATUS` fields are required.

### Correction time bounds

```text
correction_start_time = ( <expression> )
correction_end_time = ( <expression> )
```

- Time bounds limit which original ticks can match.
- Explicit start or end bounds override `max_days`.
- Use time bounds for controlled multi-day correction windows.
- Do not change timestamps as a substitute for correction logic.

## Configuration Includes

### Normal normconfig includes
A normconfig can include a filename or an expression that returns a filename.

```text
include _common.conf
include ( analytics.GET_ENVIRONMENT_VAR "TEST_ENV_VAR_FILE_NAME" )
```

Include resolution:

1. Search the loader `-configdir` path.
2. Search the directory containing the including file.
3. Process the included file as if its contents replaced the directive.

Included files are required to begin with an underscore, such as `_common.conf`.

### Include design rules
Use includes to share stable definitions across exchanges.

- Keep shared files focused on one reusable concept.
- Use environment-derived includes only when deployment controls the variable.
- Validate include paths in every target environment.
- Do not assume a transformed configuration preserves comments or blank lines.

## Exchange Dispatch with `exch_config`

### Dispatch purpose
`exch_config` maps an incoming series to a normalization configuration.

The first statement must be:

```text
version 1
```

Common statements:

```text
exch_map <alias> <exchange_id>
exch_def ( <expression> )
symbol_override ( <expression> )
field_dictionary <filename>
date <start> <end>
include <path>
reeval ( <condition> )
```

### `exch_def` evaluation
Dispatch expressions are evaluated in appearance order against the first image or recap and the symbol.

- The first non-null result selects the exchange.
- A later `exch_def` acts as a fallback when earlier expressions return null.
- If `exch_config` is absent, the documented default uses field ID `4` from the image.

Example:

```text
version 1
exch_def ( if ( symbol_eq ADMIN ) ADMIN nul )
exch_def ( const COMMON )
```

Numeric sub-exchange example:

```text
exch_def ( if ( value_eq 100 0 1 )
               ( strcat ( get 100 ) _ ( get 101 ) )
               nul )
exch_def ( get 100 )
```

### `exch_map`
`exch_map` gives a readable alias to a dispatch result.

```text
exch_map nyse 2
exch_map nasdaq 3
```

- The first alias for an exchange wins.
- Map all known exchanges when possible.
- Complete mappings expose parsing and configuration errors earlier.

### `field_dictionary`
A field dictionary maps mnemonic names to numeric IDs.

```text
"price" 6
"size" 8
"size_other" 8
```

Rules:

- Text before the first quote is ignored.
- Lines beginning with `!` or `#` are comments.
- Multiple mnemonics may map to one numeric ID.
- One mnemonic must not map to multiple IDs.

### `symbol_override` and normconfig `symbol`
These two symbol mechanisms have different state behavior.

`exch_config` `symbol_override`:

- Must immediately follow its associated `exch_def`.
- Runs once when a series is assigned to an exchange.
- Permanently changes the symbol seen by the selected normconfig.
- Makes remapped series share a temp area.
- Allows `( orig_symbol )` to retrieve the pre-override symbol.
- Retains the incoming symbol when the expression returns null.

Normconfig `symbol`:

- Runs for every output tick.
- Can change from tick to tick.
- Does not change the temp association based on the original symbol.

Two exchanges mapped to the same overridden symbol can fail when their temp layouts are incompatible.

### `reeval`
`reeval` identifies data messages that may require exchange reassignment.

```text
reeval ( <condition> )
```

- It is performance-sensitive.
- It indicates that reevaluation may be needed; it does not itself change the exchange.
- Current loaders can remember a new exchange and shift configuration at day end.
- Avoid it unless the feed requires it.

### Dispatch date ranges
`exch_config` date ranges differ from normal normconfig ranges.

- The default is `date 0 99999999`.
- Ranges can overlap.
- Ranges can appear in any order.
- A range can occur more than once.

## Normalization Configuration Transformer

### Transformer purpose
The transformer keeps client customizations separate from vendor standard configurations.

It models configurations as a tree:

```text
exchanges
  date ranges
    temp section
    after section
    type section
```

### Transformer instruction structure

```text
BEGIN
WHERE
  exchange = <pattern>
  date_range = <start> <end>
  section = <temp|after|type>
  type = <type_name> [<type_index>]
REMOVE
  <matching child lines>
APPEND
  <lines>
PREPEND
  <lines>
UPDATE
  <selected child value>
END
```

- Selection fields are optional except `section`.
- Instructions are applied in file order.
- Later instructions see modifications made by earlier instructions.
- Use `type = TRD [2]` to select the second matching type definition.

### Transformer patterns

| Pattern | Meaning |
|---|---|
| `*` | Matches all values. |
| `.` | Matches one character. |
| `0*` | Matches names beginning with `0`. |
| `0.` | Matches exactly two-character names beginning with `0`. |

### Transformer actions

- `REMOVE` deletes matching child elements.
- `APPEND` inserts after selected nodes.
- `PREPEND` inserts before selected nodes.
- `UPDATE` replaces the value of a selected child.
- Actions follow the transformer syntax supported by the installed executable.

Example:

```text
BEGIN
WHERE
  exchange = 10
  date_range = * 99999999
  section = type
  type = TRD [2]
APPEND
  field ACC_VOLUME long = ( get acc_volume )
END
```

### Transformer restrictions

- Do not add or modify custom types through the transformer.
- Do not add `include` through `APPEND` or `PREPEND`.
- Keep vendor standard files unchanged.
- Compare transformed output with the prior output before deployment.
- The transformer inlines includes and currently removes comments and blank lines from generated output.

### Transformer command
PowerShell one-line form:

```powershell
transform_normalization_configs.exe -sourcedirs <source_dir1> <source_dir2> -transformfile <customization_file> -targetdir <output_dir>
```

PowerShell continuation form:

```powershell
transform_normalization_configs.exe `
  -sourcedirs <source_dir1> <source_dir2> `
  -transformfile <customization_file> `
  -targetdir <output_dir>
```

## Validation and Debugging

### Syntax validator
The validator checks normconfig syntax.

```powershell
normalization_validator.exe -configdir <config_directory> -include_directories <dir1> <dir2> -log_file <log_file>
```

Arguments:

- `-configdir` is mandatory.
- `-include_directories` is optional and can list include search directories.
- `-log_file` is optional.

Output contains `INFO`, `WARNING`, or `ERROR` per file. Syntax errors include a filename and line location.

### Common validator errors
Typical causes include:

- Unknown expression function.
- Missing spaces around expression parentheses.
- `temp` declared after the first `type`.
- Feature keyword `set` used as an ordinary expression function.
- Missing feature `end`.
- Missing required fields for a correction or custom feature.
- Invalid field or type modifier.

`set` is valid inside a `book_diff` feature block. It is not valid as an ordinary expression such as `( set 3 )`.

### Runtime diagnostics
Use temporary diagnostics while testing.

```text
type TRD =
   ( and
      ( exists price )
      ( printif ( const 1 ) "TRD condition reached" )
   )
```

- `printif` returns `1`, so it can remain inside a true `and` branch.
- `msgtext` shows source-specific message content but is slow.
- `get_temps` shows current temp and after values but is slow.
- `dieif` is useful for a deliberate test failure.
- Remove or disable diagnostics before production deployment.

## Authoring Workflow

### Feed assessment
Before writing a normconfig, identify:

- Loader type: ASCII, XML, RT, archive, memory, or another loader.
- Input field IDs or mnemonics.
- Empty-field behavior.
- Message classes: trade, quote, status, recap, image, add, modify, delete, refresh, reset, quality, and vendor-specific forms.
- Whether an absent input means unchanged, empty, or removed.
- Timestamp units, timezone, date rollover, and arrival-time behavior.
- Snapshot and reset boundaries.
- Cross-day initial-book behavior.

### Output design
Define before implementing expressions:

- Ordinary, PRL, OB, or custom output representation.
- Output field names and field types.
- PRL key fields or OB order identifiers.
- Side and level identity.
- `TICK_STATUS` and `DELETED_TIME` requirements.
- Compression groups.
- Descriptor and field properties.
- Correction and cancellation keys.
- Dynamic output symbol and type requirements.

### Recommended implementation order

1. Identify the target file, loader, exchange path, and effective date.
2. Build a source-field table with ID, meaning, raw type, format, presence semantics, and output use.
3. Classify every message shape.
4. Add date ranges and cache declarations.
5. Add types from most specific to most general.
6. Add output fields with explicit null and default behavior.
7. Add state, corrections, reset logic, book handling, or dispatch only when required.
8. Add timestamps and timezone conversion.
9. Validate syntax and inspect warnings.
10. Test state transitions and boundary cases.

### Type ordering
Order types from narrowest to broadest.

- Put reset, correction, and vendor-specific types before generic data types.
- Put a catch-all type last.
- Use `[i]` only when one message should produce multiple output ticks.
- Use no-field non-inclusive types deliberately when consuming messages without output.

### Partial versus complete updates
Choose state semantics from feed meaning.

For partial updates:

- Read changed fields into `temp`.
- Let null temp results preserve prior values.
- Trigger the output type when any relevant component is present.

For complete snapshots:

- Do not assume absent means unchanged.
- Use explicit zero or empty values to clear levels.
- Validate the entire book before generating differences.

### State and reset review
Test all state boundaries:

- First message before any cache exists.
- Partial message with one field absent.
- Explicit zero and empty values.
- Recap or image message.
- Full reset and side reset.
- Day boundary.
- Cross-day initial book.
- Multiple symbols.
- Multiple layers or order IDs.
- Symbol override and shared temp area.

## Reusable Configuration Templates

### Basic trade and quote

```text
date 0 99999999

temp BID_PRICE_CACHE double = ( frac bid_price_in )
temp BID_SIZE_CACHE int = ( get bid_size_in )
temp ASK_PRICE_CACHE double = ( frac ask_price_in )
temp ASK_SIZE_CACHE int = ( get ask_size_in )

type QTE = ( exists bid_price_in bid_size_in ask_price_in ask_size_in )
field BID_PRICE double = ( temp BID_PRICE_CACHE )
field BID_SIZE int = ( temp BID_SIZE_CACHE )
field ASK_PRICE double = ( temp ASK_PRICE_CACHE )
field ASK_SIZE int = ( temp ASK_SIZE_CACHE )

type TRD = ( exists trade_price )
field PRICE double = ( frac trade_price )
field SIZE int = ( get trade_size )
field SEQ_NUM int = ( get sequence )
field CONDITION string[1] = ( get condition )
```

Use the cache only when missing quote fields mean unchanged.

### Time conversion

```text
type TRD = ( exists vendor_time )
field EXCH_TIME msectime =
   ( time ( get vendor_time ) "%Y%m%d-%H:%M:%S%J" EST5EDT )
field NORMALIZATION_TIME nsectime = ( analytics.NOW )
```

### Correction and cancellation

```text
type TRD = ( exists trade_price )
field PRICE double = ( frac trade_price )
field SIZE int = ( get trade_size )
field SEQ_NUM int = ( get sequence )
field CONDITION string[1] = ( get condition )
field DELETED_TIME msectime = ( const 0 )
field TICK_STATUS int = ( const 0 )
insert = ( value_eq condition C )
cancel = ( value_eq condition X )
matchmethod findseqnum SEQ_NUM SEQ_NUM
correctmethod copy_existing_fields
```

### Exchange dispatch

```text
version 1

exch_map nyse 2
exch_map nasdaq 3

exch_def ( if ( value_eq exchange_id 2 3 ) ( get exchange_id ) nul )
exch_def ( const COMMON )
```

Add `symbol_override` only when all series selected by the immediately preceding `exch_def` should permanently share the remapped symbol and temp state.

### PRL with `book_diff`

```text
custom type PRL = ( const 1 )
feature book_diff
set levels 3
set per_level_fields 'price' double 'size' int
set generate = ( const 1 )
set verify 1 1
set bid price 1 = ( get bid_price_1 )
set bid size 1 = ( get bid_size_1 )
set ask price 1 = ( get ask_price_1 )
set ask size 1 = ( get ask_size_1 )
end
field[k] PRICE double = ( const nul )
field SIZE int = ( const nul )
field TICK_STATUS int = ( const 0 )
field DELETED_TIME msectime = ( const 0 )
```

Use explicit zero branches instead of direct `get` expressions when absence means level deletion.

### OB with differential size

```text
type[O] OB = ( const 1 )
field PRICE double = ( get price )
field BUY_SELL_FLAG int = ( get side )
field[o] ORDER_ID string[32] = ( get order_id )
field SIZE int = ( get absolute_size )
field TICK_STATUS int = ( const 0 )
field DELETED_TIME msectime = ( const 0 )
```

### Zero-tick handling

```text
temp submit_zero int = ( value_eq message_kind RECAP )
type[z] PRL = ( const 1 )
field[k] PRICE double = ( get price )
field SIZE int = ( get size )
field TICK_STATUS int = ( const 0 )
field DELETED_TIME msectime = ( const 0 )
```

Use the feed's recap sequence or reset condition rather than a generic message test when repeated recap messages are possible.

## Corpus-Derived Patterns from `example_norm_files`

### How to use this section

The example corpus contains working-style configurations from several generations of OneTick loaders. It is most useful as a pattern library when designing or troubleshooting a configuration:

- Copy the **shape of a solution**, not a vendor field ID or a comment's assumption.
- Confirm every field ID, negative ID, nested path, time unit, and custom-feature parameter against the target loader and feed specification.
- Treat a companion format-description file, field dictionary, exchange dispatch file, and native configuration as part of one solution.
- Preserve the distinction between behavior documented by the runtime and behavior merely observed in one feed.

### Corpus inventory and architectural choices

At the time of review, `example_norm_files` contains 168 files. The distribution is useful because it shows that a “normalization file” is often a small configuration tree rather than one standalone file.

| Family or concern | Representative files | Main lesson |
|---|---|---|
| ASCII standard loader | `ascii_std_config/std_formatdescription`, `std_normalization`, `std_sample1.txt` | The delimiter, symbol/time columns, time format, and fixed-depth book layout determine the normalization expressions. |
| Bloomberg DL and generic feeds | `bbg_dl_rt_crpp`, `bbg_dl_rt_norm_file`, `bloomberg/*` | One message can intentionally produce several logical tick types; raw vendor fields can be cached and reused. |
| Bloomberg dispatch and books | `bb_config/exch_config`, `bb_config/_generic`, `bb_config/_mod_qte`, `bb_config/_prl_5`, `bb_config/native_config.dat` | Dispatch can select a normalizer by security type, depth, and special symbol; includes and a companion native schema keep the tree maintainable. |
| FIX | `fix_config/generic` and `fix_config/exch_config` | Synthetic group markers, explicit `Z`/`B`/`E` records, and global-map state are used to reconstruct incremental book updates. |
| Reuters/Refinitiv | `reutconfig/exch_config`, `generic`, `_generic_newbookdiff`, `US_equity`, `_MarketByOrder`, `_MarketByPrice`, `_NewsAnalytics` | A large exchange dispatch table can route many venues into a small set of reusable quote, trade, book, and news templates. |
| JSON and nested message formats | `arm_exposure_format`, `arm_exposure_generic`, `crd_gov_format`, `crd_gov_generic`, `dss_json_format.cfg`, `dss_generic` | The format description controls submessage boundaries, root symbol/time, array expansion, and the names visible to `get`. |
| Full-book custom feature | `FULL_ORDER_BOOK` | `book_diff` can normalize a fixed-depth book with extra per-level fields and a single generated PRL stream. |
| Timestamp investigation | `johan_dev_norm_file` | Numeric epoch units are runtime/build-sensitive and must be proved with a known timestamp. |

The nested `reutconfig` directory contains many venue-specific files, but most reuse the same architectural choices. Start with its dispatch and reusable templates before copying an exchange-specific file.

### Choosing the normalization architecture from the message shape

Use the source message model to choose the output mechanism before writing field expressions:

| Source message shape | Usually appropriate design | Evidence in the corpus |
|---|---|---|
| One complete event, such as a trade or status message | Ordinary `type` with direct fields | `bloomberg/bloomberg_normalization`, `reutconfig/US_equity` |
| Partial quote or trade update | `temp` caches, `getone` fallback chains, and a condition that fires when any relevant source field is present | `bb_config/_mod_qte`, `bb_config/_trd`, `bpipe_mfa_generic` |
| Fixed-depth complete book image | `book_diff` with explicit clear values, or legacy `[Z]` only when maintaining an old configuration | `FULL_ORDER_BOOK`, `reutconfig/_generic_newbookdiff`, `ascii_std_config/std_normalization` |
| Aggregated market-by-price data | PRL keyed by price and side, often with participant count and record metadata | `reutconfig/_MarketByPrice`, `bb_config/_prl_5` |
| Order-level market-by-order data | An order identifier and stable order state; use the feed's documented order representation rather than treating it as price-level data | `reutconfig/_MarketByOrder`, the OB examples in this knowledge base |
| Several logical records inside one source message | Inclusive `[i]` types, sometimes with a state-only type between extraction and emission | `arm_exposure_generic`, `bbg_dl_rt_crpp`, `fix_config/generic` |
| Nested object, array, or repeated payload | Format-description expansion plus dotted paths and array indexes | `arm_exposure_format`, `arm_exposure_generic`, `crd_gov_generic` |

Do not select `PRL`, `OB`, or `book_diff` merely because the feed is called “market data.” Select it from the identity and update semantics that downstream consumers require.

### Use `temp` as a normalization boundary

The examples consistently use `temp` to separate raw vendor access from output schema logic. This makes a field mapping easier to read and lets one conversion be reused by several types.

Examples include:

- `bpipe_mfa_generic` caches fractional prices, dates, identifiers, currencies, and vendor metadata in a shared prefix such as `wAskPrice`, `wTRADE_DATE`, and `wCURRENCY`.
- `bb_config/_generic` and `bb_config/_mod_qte` cache the preferred source from several possible message locations before the `QTE` fields are declared.
- `bloomberg/bloomberg_normalization` builds a multi-stage conversion: extract the last byte with `ntoh` and `substr`, detect a special encoding, look up a fraction with `map_using_file`, parse the numerator and denominator, and finally calculate `new_bid_price`, `new_ask_price`, or `new_trd_price`.

A representative transformation chain is:

```text
temp bid_price_last_val_code int =
   ( if ( value_eq 3 B )
        ( ntoh ( substr ( get 4 ) ( - ( strlen ( get 4 ) ) 1 ) 1 ) )
        nul )
temp is_bid_price_hex int =
   ( if ( value_eq 3 B )
        ( if ( cmp ge ( temp bid_price_last_val_code ) 128 ) 1 0 )
        nul )
temp bid_special_char string =
   ( if ( value_eq 3 B )
        ( trim ( map_using_file BB_SPECIAL_CHARS.TXT
                 ( temp bid_price_last_val_code ) 0 ) )
        nul )
temp bid_price_frac double =
   ( if ( value_eq 3 B )
        ( / ( token ( temp bid_special_char ) 0 "/" )
            ( token ( temp bid_special_char ) 1 "/" ) )
        nul )
```

The final price expression is deliberately kept separate from the decoding steps. This makes it possible to inspect intermediate values with temporary `printif` diagnostics and avoids repeating binary/map logic in every output field.

State warning: a `temp` expression that returns null preserves the previous cached value. That is correct for an omitted field meaning “unchanged,” but it is wrong when the source omission means “delete this level” or “clear this attribute.” The `w*` cache pattern in a quote normalizer must therefore be reviewed together with the feed's omission semantics.

### Prefer explicit fallback and source-priority chains

Many examples have several candidate fields for the same concept. They encode source priority explicitly instead of relying on field order in the input:

- `getone` is used for quote times, prices, sizes, trade identifiers, and summary fallbacks in `bb_config/_mod_qte` and `bb_config/_trd`.
- `reutconfig/_generic_newbookdiff` first checks a timestamp with fractional text, then falls back through several numeric/time fields while excluding image messages and placeholder strings such as `"  :  :  "`.
- `reutconfig/US_equity` uses `getone 6 376 372` for price and `getone 178 377 373` for size because the feed uses different fields for ordinary and correction/indicative data.
- `bpipe_mfa_generic` uses `wombat_time` and `getone` to select among several time representations.

Document the priority next to the expression. A fallback chain is part of the feed contract: changing its order can silently change which source wins when more than one candidate is populated.

### Inclusive type sequences are multi-tick pipelines

`[i]` does not add fields to the current tick. It permits a matching type to emit its own tick and allows later type conditions to be evaluated. The corpus uses this in several distinct ways:

1. `arm_exposure_generic` emits a `LEG` tick with `[i]`, then allows `MAR` to emit another tick for the same trade-leg payload when the cached margin is valid.
2. `bbg_dl_rt_crpp` marks both `GETDATA` and `GETFUNDAMENTAL` as `[i]` with unconditional conditions because the same source message is intended to generate both logical records.
3. `bpipe_mfa_generic` places inclusive `QTE`, `TRD`, and `TRD_FIXING` definitions before a normal `CLS` definition.
4. `fix_config/generic` uses state-only `update_map` types with `[i]` so map updates can occur before a later output type.
5. `rdp_news_config/generic` makes `STORY` inclusive so a message can continue to a later identifier classification when the source contains more than one logical aspect.

Use this ordering discipline:

- Put narrow reset, correction, or extraction conditions before broad conditions.
- Use `[i]` only when a second output or deliberate side effect is required.
- Remember that a non-inclusive match stops later type selection.
- Treat repeated definitions with the same type name as separate ordered cases; `bb_config/_trd` uses several `TRD` cases for different cancellation shapes.
- Add a temporary diagnostic showing which type was reached when a message unexpectedly produces zero, one, or several ticks.

An unconditional `type[i] = ( const 1 )` is not a harmless default: every later inclusive type may also run, and every block with fields can emit another tick.

### Full-book snapshots: `book_diff` versus explicit `Z`/`B`/`E`

The examples show two generations of full-book handling.

#### Modern `book_diff` pattern

`FULL_ORDER_BOOK` configures ten levels and multiple per-level fields:

```text
custom type PRL = ( const 1 )
feature book_diff
set levels 10
set per_level_fields 'PRICE' double 'SIZE' int 'NUMBER_OF_ORDERS' short 'QUOTE_CONDITION' int 'POSITION' int 'MD_ENTRY_ID' string[256]
set generate = ( const 1 )

set bid PRICE 1 = ( if ( exists 2700000 ) ( get 2700000 ) ( const 0 ) )
set bid SIZE 1 = ( if ( exists 2710000 ) ( get 2710000 ) ( const 0 ) )
set ask PRICE 1 = ( if ( exists 2700100 ) ( get 2700100 ) ( const 0 ) )
set ask SIZE 1 = ( if ( exists 2710100 ) ( get 2710100 ) ( const 0 ) )
...
end

field[k] POSITION int = ( const nul )
field PRICE double = ( const nul )
field SIZE int = ( const nul )
```

Important details illustrated by this pattern:

- The feature receives one expression for every side, level, and configured per-level field.
- A complete snapshot uses explicit zero branches for absent numeric values so an old level is cleared rather than retained.
- Fields after the feature's `end` expose generated records; `const nul` lets the feature populate them.
- `POSITION`, `MD_ENTRY_ID`, participant counts, and other fields must be included in `per_level_fields` before they can be set or emitted.
- `fast_diffing` and `optimize_expression_eval` appear in the Reuters ten-level template. They are optimizations, not substitutes for correct level/deletion semantics; validate output with and without them when troubleshooting.

The Reuters templates additionally use `custom type[si] PRL`: `[s]` makes the custom type apply to image/snapshot messages and `[i]` permits later types. This combination is appropriate only when the loader actually marks the relevant full book as an image and the same message must continue through the type list.

#### Legacy extraction and explicit group records

`ascii_std_config/std_normalization` and `reutconfig/_generic_oldbookdiff` use legacy `[Z]` extraction. They maintain parallel `new_*` and `old_*` values for each fixed level, then compare the current and previous arrays. This is verbose but explains why old configurations contain names such as `new_bid1`, `old_bidsize1`, `bidtime1`, and `stamp`.

Use legacy `[Z]` only when maintaining a format that depends on it. For a new fixed-depth normalizer, prefer `book_diff` unless the target runtime or downstream contract requires legacy behavior.

`fix_config/generic` demonstrates a different case: the FIX feed supplies explicit group markers, so the normalizer emits records with `RECORD_TYPE` values `Z`, `B`, `R`, and `E`. In that fixture:

- A full snapshot (`35=W` in the comments) produces a reset `Z` record.
- Group marker `-1=2` produces a begin `B` record.
- Group marker `-1=3` produces an end `E` record.
- Marker `-1=4` produces ordinary data records.
- `TICK_STATUS` values `31`, `32`, and `33` distinguish the reset, begin, and end records.

Those marker meanings belong to that FIX loader/feed combination. The runtime does not infer a universal meaning for `-1`, and `book_diff` already generates its own begin/end grouping. Do not add manual `B`/`E` types to a `book_diff` configuration without checking whether that would duplicate group records.

### Global maps for partial updates

`fix_config/generic` is the clearest example of a global-map reconstruction pattern. A full snapshot supplies price, size, and originator for an entry; a later incremental message may omit one or more of them. The fixture builds a key from the symbol and the feed's entry reference ID, updates maps on full/incremental data, and reads the map when the field is absent:

```text
type PRL = ( and
   ( eq ( temp tmp_message_type ) ( const X ) )
   ( value_eq -1 4 )
   ( or
      ( if ( exists 270 )
           ( global_map update priceMap
              ( strcat ( symbol ) ( get 280 ) ) ( get 270 ) )
           ( const 1 ) )
      ( if ( exists 271 )
           ( global_map update sizeMap
              ( strcat ( symbol ) ( get 280 ) ) ( get 271 ) )
           ( const 1 ) )
      ( const 1 ) ) )
field PRICE double =
   ( if ( exists 270 ) ( get 270 )
      ( global_map get priceMap ( strcat ( symbol ) ( get 280 ) ) ) )
field SIZE long =
   ( if ( exists 271 ) ( get 271 )
      ( global_map get sizeMap ( strcat ( symbol ) ( get 280 ) ) ) )
```

The actual fixture also handles a delete action by emitting size zero and removes the corresponding size-map entry in a state-only inclusive type. When designing a new map:

- Include a stable namespace, symbol, and entry identity in the key. The examples concatenate values directly; adding an unambiguous delimiter or length-safe encoding is safer when identifiers can share prefixes.
- Keep separate maps for values with different lifetimes or cleanup rules.
- Ensure a side-effect expression used as a type condition remains truthy for both a new and an existing key. `global_map update` return-value behavior should be checked against the installed runtime.
- Delete state on feed-defined removal events; otherwise a later incomplete update can resurrect stale price, size, or originator data.
- Remember that global maps are shared across symbols and potentially across normalization files. Names such as `priceMap` and `sizeMap` should be treated as process-wide names, not private variables.
- Test archive loading and parallel RT loading separately because side-effect ordering can differ.

### Descriptor properties and non-price keys

The corpus uses `descriptor_property PRICE_NOT_KEY` on PRL schemas whose output contains a price but whose identity is based on other fields:

- `fix_config/generic` keys records with `REF_ENTRY_ID` and `ORIGINATOR` while `PRICE` is data.
- `FULL_ORDER_BOOK` declares `PRICE_NOT_KEY` while exposing `POSITION` as the key for generated positional records.
- `reutconfig/_MarketByOrder` keys the order ID and price fields according to its market-by-order contract.

The examples use both `true` and `1` as property values. Use the spelling accepted by the target runtime and keep the property consistent across repeated type definitions. `PRICE_NOT_KEY` is descriptor metadata; it does not turn an ordinary field into a PRL key and does not replace the required `[k]` declarations. Verify the exact downstream key/storage behavior before applying it to a new schema.

### Loader-specific field names, nested paths, arrays, and negative IDs

#### Nested JSON/XML-style paths

The JSON/XML examples show that the field namespace is established by the format description, not by the normconfig alone:

- `crd_gov_format` maps a `Price` message's time and symbol to nested source paths. `crd_gov_generic` then reads paths such as `Distribution.DistributionChannel`, `Contributor.ContributorCode`, and `Service.ControlHierarchyRanking`.
- `arm_exposure_format` expands `payload`, `payload.positions`, `payload.trades`, `payload.trades.trade_legs`, and `payload.trades.margins` into separate normalization messages. The normconfig reads paths such as `payload.trades.data.global_id` and `payload.trades.trade_legs.margin`.
- Array expansion in the ARM fixture exposes `payload.positions.value_date[0]` and `[1]`; the normalizer combines those components into a date.
- `dss_json_format.cfg` sets the root symbol and time from `Identifier` and `ONET_SNAPSHOT_TIME`, while `dss_generic` accesses JSON keys containing spaces by quoting them, for example `get "Last Update Time"` and `get "Universal Close Price"`.

When a nested field is always null, inspect the format-description expansion, exact case, array index, and message shape before changing the normconfig expression. Dot notation is observed loader behavior, not a promise that every JSON loader exposes the same path syntax.

#### Negative and synthetic-looking field IDs

The examples use negative IDs extensively, but they do not share one universal namespace:

| Fixture | Observed negative IDs and use |
|---|---|
| `fix_config/generic` | `-1` is used as a group marker in the fixture's comments and conditions; `-2` is emitted as a session qualifier; `-5` is used as an entry type; the meanings are FIX-loader-specific. |
| `bpipe_mfa_generic` | IDs such as `-15717`, `-15807`, `-15812`, and `-16555` are used for update type, trade condition/ID, or time fallbacks; `-99` is emitted as `OMDSEQ`. |
| `reutconfig/_MarketByOrder` and `_NewsAnalytics` | IDs such as `-12000`, `-12001`, `-12004`, and `-12020` expose record type, status, order, and news payload values from the Reuters loader. |

Never infer the meaning of a negative ID from its sign or reuse one from another loader. Find the loader's field dictionary/documentation or inspect a known message with `msgtext` before mapping it.

### Empty, sentinel, null, and NaN handling

The examples distinguish several forms of “no usable value”:

- `rdp_news_config/generic` uses `empty_or_spaces` before parsing optional `versionCreated` and `firstCreated` timestamps. Its `ERR` type recognizes an empty `inlineData` together with a non-empty `href`.
- `arm_exposure_generic` treats absent margin, an empty string, `NaN`, `Infinity`, and `-Infinity` as invalid, stores `nan`, rounds valid margins with `analytics.ROUND_DOUBLE`, and emits the separate `MAR` tick only when the result is non-NaN and non-zero.
- The ARM trade-time mapping turns a source value of `-1` into null instead of trying to parse it as an epoch timestamp.
- Bloomberg uses `nan` for `N.A.` quote prices so an unavailable side is distinguishable from numeric zero.
- Full-book configurations use explicit numeric zero for a level that no longer exists, while partial-update configurations often use null to mean unchanged.

Do not replace these cases with one generic “missing value” branch. For every source field, write down the meaning of absent, empty, sentinel, zero, and NaN before choosing `exists`, `empty_or_spaces`, `is_null`, `const 0`, `const ""`, or `nan`.

### Time and capture-time patterns

The corpus contains several separate timestamps that should not be conflated:

- RDP news outputs `SOURCE_TIMESTAMP`, `DISTRIBUTION_TIMESTAMP`, and `ALT_TIMESTAMP`; the comment in `rdp_news_config/generic` documents `LOADER_ALTERNATIVE_TIMESTAMP_FIELD="alt_timestamp"`, which causes the loader to expose the alternative source timestamp as capture time while retaining the other timestamps as fields.
- ARM deliberately uses capture time as the tick time, while preserving source `trade_time` and `seen_time` as fields. Its format file uses `time_format_spec=%-`.
- `FULL_ORDER_BOOK` overrides the tick timestamp with publisher sent time using `nsectime ( get 52 ) "%U" GMT` and stores several other venue/adapter/publisher timestamps as fields.
- Reuters templates use `timeoffset`, `wombat_time`, and fallback chains because the same logical time can arrive in different representations.

The numeric unit for `%U`, `%N`, and related epoch formats must be verified for the actual executable/build. `johan_dev_norm_file` explicitly records an OMD build where the numeric `%U` input is interpreted as microseconds, so the raw long is passed directly. Other runtimes or existing implementations may require conversion to the parser's native unit. A reliable investigation uses a known epoch value with a non-zero fractional part and checks the resulting date, hour, and fraction; digit count alone is not proof.

#### Numeric epoch fields such as `SENT_TIME`

`SENT_TIME` is a source-field convention, not a different time parser. When a source field such as FID 3 contains an epoch value, extract it once and parse it with `nsectime` and `%U`:

```text
temp wSENT_TIME_RAW long = ( get 3 )

type[i] SENT_TIME_TICK = ( const 1 )
field SENT_TIME nsectime = ( nsectime ( temp wSENT_TIME_RAW ) "%U" GMT )
```

The expression above is the verified pattern in `example_norm_files/johan_dev_norm_file`. That fixture documents an OMD build where numeric `%U` input is interpreted as **microseconds**, so the raw FID 3 value is passed directly. Do not divide or multiply it in that build.

Do not generalize that unit to every OneTick runtime. If the installed parser expects seconds, convert microseconds to seconds using an expression that preserves the fractional part, then pass the result to `%U`. Do not assume that integer division of a `long` preserves microseconds. The seconds-based expression recorded in `SENT_TIME_FORMAT_ERROR_FIX.md` is an incident-specific solution and must be verified against the target build before reuse.

Do not pass a raw numeric epoch value to a calendar-string format such as `"%a %b %e %Y %H:%M:%S.%f"`. That combines the wrong input representation with the parser format and can produce `ERR_00836168TNPSA`. `%U` and the numeric unit are the parts that must be tested together.

For a reproducible check, use a value with a non-zero fraction, for example FID 3 `1783947643067565`, and verify `2026-07-13 13:00:43.067565 GMT` on the target runtime. A result near 1970, far in the future, or with a missing `.067565` fraction indicates a unit, integer-division, timezone, or source-value problem. The focused references `../SENT_TIME_FIX_QUICK_REF.md` and `../SENT_TIME_FORMAT_ERROR_FIX.md` provide the quick and incident-specific views of this pattern.

When troubleshooting a timestamp, check in this order:

1. Is the source field present, non-empty, and the expected numeric/string type?
2. Is the format parser consuming seconds, milliseconds, microseconds, or nanoseconds in this runtime?
3. Does the format include the right fractional specifier (`%J` is preferred for text fractions) and a required timezone?
4. Is the value intended to be the database/capture timestamp or an event-time field?
5. Can the source time move the output outside the daily database or out of non-descending order?

### News, analytics, and variable-length data

News examples use a different schema strategy from quote/order-book files:

- `rdp_news_config/generic` has `STORY`, `RIC`, `PERMID`, `SUBJECT`, and `ERR` classifications. Common metadata is repeated deliberately, while each classification adds fields such as relevance, GUID, sentiment, or `href`.
- Text-bearing fields such as `TITLE`, `HEADLINE`, `AUDIENCE`, `SUBJECTS`, `INLINE_DATA`, `HREF`, `MRN_SRC`, and `STORY` are `varstring` in the RDP and Reuters news examples.
- Bounded identifiers and flags remain fixed-length `string[N]`, such as GUIDs, provider names, language codes, and market identifiers.
- Sentiment values are exposed as separate numeric fields; do not assume that similarly named story-level and article-level sentiment fields are interchangeable.

Use `varstring` for genuinely variable content, but remember its archive/load tradeoff. Use fixed-length strings for bounded values after checking the maximum source length, truncation behavior, and downstream schema compatibility.

### Includes, dispatch, and companion configuration

#### Include layering

The examples use includes as a practical refactoring boundary:

- `bb_config/_generic` includes `_mod_qte` and `_trd`; `generic_with_idx` adds `_index` on top.
- `mmd3_generic` includes reusable bit fragments such as `bits/_omdseq`, `bits/_acc_volume`, and `bits/_num_trades`.
- Reuters generic files include a common quote/trade layer and one of several PRL/book fragments.
- Include fragments can contain temps, types, fields, or feature-adjacent statements. Inspect where the include expands: temp declarations still need to precede the first type, and fields need to belong to the intended current type or feature boundary.

Use small, semantically named fragments. After refactoring, validate both the include search path and the expanded configuration; an include that resolves in one loader environment may fail in another.

#### Dispatch as a decision tree

`bb_config/exch_config` is a useful dispatch model. It first chooses five-, twenty-, or forty-level configurations from `MarketDepth.ByLevel.WindowSize`, selects index variants from `Reference.Security.Type`, handles administrative/special symbols, and finally falls back to generic configurations. `reutconfig/exch_config` uses date-scoped includes, while `exch_config_20170724` uses early special cases followed by a large `switch` on exchange identifiers. `dss_exch_config` and `rdp_news_config/exch_config` show the deliberately simple `exch_def ( const ... )` form.

When troubleshooting dispatch:

- Verify `version 1` and date scope first.
- Test special cases before the final fallback.
- Check that `field_dictionary` is loaded before mnemonic expressions are evaluated.
- Log or inspect the first image/recap used by `exch_def`; later data may not be enough to change an already selected configuration.
- Treat `symbol_override` as a state-sharing decision, not merely a display rename.

#### Native output schema

`bb_config/native_config.dat` separately lists fields for `QTE` and `TRD`. Where a deployment uses such a companion schema, a normconfig field addition is incomplete until the native/descriptor configuration is reviewed too. Missing fields in output may therefore be caused by a downstream schema whitelist rather than by the `field` expression itself.

### Corrections and cancellations in real examples

The generic correction templates in the corpus reinforce several rules:

- Bloomberg uses `*C`, `*X`, and `CT` condition markers and matches with `multi_field_compare PRICE PRICE SIZE SIZE`.
- Reuters/CTS uses an insert price/size when field `376` is present, selects source values with `getone`, uses `insert = ( exists 376 )`, and matches cancellation/correction records with `findseqnum`.
- The FIX example uses a cancellation condition and `multi_field_compare SEQ_NUM SEQ_NUM`.
- Repeated `TRD` definitions are used to separate cancellation messages with and without a trade ID. The broad fallback must come after the more specific case.

When refactoring corrections, preserve the distinction between the **value used to identify the original tick** and the **value emitted by the correction**. A convenient `getone` expression can be correct for output but incorrect as a matching key if it changes which source field is considered authoritative.

### Corpus-derived troubleshooting playbook

| Symptom | Inspect first | Typical corpus lesson |
|---|---|---|
| No tick is emitted | Date range, loader format, field presence, `nonzero` versus `exists`, and an earlier non-inclusive type | Reuters `nonzero` types intentionally reject zero/blank numeric fields; a broad earlier type can consume the message. |
| A message emits too many ticks | Every preceding `[i]` type and unconditional `const 1` condition | Bloomberg DL and ARM intentionally multi-emit; accidental `[i]` creates duplicate logical records. |
| A field contains a value from an earlier message | `temp` null-preservation and `getone` fallback order | Cached values are state; use explicit clearing for deletion/complete snapshots. |
| A book retains levels that disappeared | `book_diff` expressions and absent-field branch | Full snapshots need explicit zero/empty branches; direct `get` means unchanged in a stateful feature. |
| Book levels are out of order or grouped incorrectly | `levels`, side/level mapping, `POSITION`, `generate`, and `verify` | `FULL_ORDER_BOOK` and Reuters templates show one expression per side/level and explicit generation boundaries. |
| A 1970 or far-future timestamp appears | Numeric unit, format specifier, timezone, sentinel values, and source/capture intent | `johan_dev_norm_file` demonstrates why `%U` units must be tested on the installed build. |
| Nested JSON field is always null | Format-description expansion, exact dotted path, quoting, and array index | The format file determines whether `payload...` or a quoted key is visible to `get`. |
| Correction changes the wrong tick | Repeated type order, matching fields, `getone` priority, and default values | Bloomberg, Reuters, and FIX use different identifiers and matching strategies. |
| A map update works for one symbol but not another | Composite key, map name collision, deletion path, and parallel loading | Global maps are process-shared; a map name is not a per-symbol variable. |
| A field exists in the normconfig but not in output | Feature `end`, include expansion, field ownership, and companion native schema | Custom feature fields are declared after `end`; `native_config.dat` may also constrain output. |

For a reproducible investigation, capture one message for each state transition: first message, ordinary update, partial update, explicit clear, full image, group begin/data/end, correction, cancellation, day boundary, and multiple-symbol case. Record the expected type(s), state before/after, output key, timestamp, and null/zero behavior.

### Representative source index

Use these files as starting points when looking for an implementation pattern:

| Need | Start with |
|---|---|
| Multi-stage binary price decoding and external maps | `example_norm_files/bloomberg/bloomberg_normalization` |
| Quote/trade fallback and correction cases | `example_norm_files/bb_config/_mod_qte`, `_trd`, `example_norm_files/reutconfig/US_equity` |
| Snapshot group `Z`/`B`/`E` records | `example_norm_files/fix_config/generic` |
| New `book_diff` full-book configuration | `example_norm_files/FULL_ORDER_BOOK`, `example_norm_files/reutconfig/_generic_newbookdiff` |
| Legacy fixed-depth book extraction | `example_norm_files/ascii_std_config/std_normalization`, `example_norm_files/reutconfig/_generic_oldbookdiff` |
| Global-map partial update reconstruction | `example_norm_files/fix_config/generic` |
| Nested JSON and array paths | `example_norm_files/arm_exposure_format`, `arm_exposure_generic`, `crd_gov_generic` |
| JSON keys containing spaces and snapshot types | `example_norm_files/dss_json_format.cfg`, `dss_generic` |
| News, sentiment, alternate timestamp, and `varstring` | `example_norm_files/rdp_news_config/generic`, `_NewsAnalytics` |
| Exchange/depth/index dispatch | `example_norm_files/bb_config/exch_config`, `example_norm_files/reutconfig/exch_config_20170724` |
| Reusable field fragments | `example_norm_files/mmd3_generic`, `example_norm_files/reutconfig/bits` |
| Numeric timestamp-unit investigation | `example_norm_files/johan_dev_norm_file` |

## Common Mistakes and Review Checks

### Expression and value mistakes

- Do not use `value_eq` for numeric comparison; use `cmp`.
- Do not use `nul` when the feed requires an explicit deletion value.
- Do not confuse null, zero, empty string, and NaN.
- Quote formats and regex patterns containing spaces.
- Escape backslashes inside quoted regex strings.
- Include the timezone argument in `time` and `nsectime`.

### Type and state mistakes

- Do not place `temp` after the first type.
- Do not assume images generate ticks without `[s]`.
- Do not put a catch-all type before specific types.
- Do not expect a field expression to preserve prior state.
- Guard the first message when an `after` or `temp` value can be null.
- Use `[i]` only for intentional multiple matches.

### PRL and OB mistakes

- Do not define PRL output without at least one `[k]` field.
- Do not mark OB order fields with `[k]`.
- Do not enable `[O]` without one or more `[o]` identifiers.
- Do not rely on database auto-zero to reset `[O]` order-size state.
- Prefer `book_diff` instead of legacy `[Z]` for new full-book work.
- Keep `TICK_STATUS` and `DELETED_TIME` explicit for corrections and books.

### Custom-feature mistakes

- Do not use `set` as an ordinary expression function.
- Do not omit `book_diff` `levels` or `per_level_fields`.
- Do not use `fast_diffing` for positional books.
- Do not treat an absent `book_diff` field as unchanged when the feed means deleted.
- Keep `book_amd` layer IDs stable.
- Verify the runtime before using reserved `book_amd` commands.
- Treat `ctf_orders` parameters outside the formal list as version-specific.

### Dispatch and maintenance mistakes

- Do not omit `version 1` as the first `exch_config` statement.
- Do not confuse `exch_config` `symbol_override` with normconfig `symbol`.
- Do not share global map names casually.
- Do not add custom types through the transformer.
- Do not add includes through transformer `APPEND` or `PREPEND`.
- Do not modify vendor standard normconfigs directly when the transformer is available.

## Boundary and Edge Cases

### First-message state
The first message can have no previous cache value.

- Guard arithmetic against null previous state.
- Initialize a cache deliberately when zero is a valid starting state.
- Test the first message separately from later partial updates.

### Missing versus empty book levels
A missing field can mean either unchanged or removed.

- Direct `get` into a `temp` or `book_diff` update preserves state on null.
- An explicit `( const 0 )` clears a numeric level.
- An explicit `( const "" )` clears a string.
- Confirm semantics from the feed before choosing the expression.

### Overlapping dates
Normal normconfig dates must not overlap. `exch_config` dates may overlap.

- Treat these as separate rule systems.
- Do not apply main normconfig date restrictions to dispatch configuration.
- Validate boundary dates at both the start and end of each range.

### Snapshot-only and quality streams

- Image messages update state even when no type condition runs.
- Use `[s]` to emit a type for an image.
- Dynamic output types can skip early quality messages.
- Test image, quality, and data messages in their actual arrival order.

### Timestamp hazards
Timestamp overrides have no documented range or order validation.

- A future or out-of-sequence timestamp can fail in the database, archive, or CEP layer.
- Keep timestamps within the intended daily database date.
- Check non-descending timestamps per output symbol.

### Global state hazards
Global maps are shared state.

- Different symbols can affect each other.
- Different normconfigs can accidentally use the same map.
- Parallel RT processing can change side-effect ordering.
- Namespace maps and test parallel loading.

### Symbol override hazards
`symbol_override` changes both symbol identity and temp ownership.

- Two inputs mapped to one symbol share temp state.
- Different temp layouts for the same overridden symbol can cause errors.
- Use normconfig `symbol` when per-tick renaming is needed without changing temp ownership.

### Cross-day books
Cross-day book state needs an explicit strategy.

- Use loader initial-book fetching when available.
- Configure custom feature cross-day fetching when required.
- Test midnight, first message after midnight, and missing preceding books.

## Source Cross-Reference

- Core format and execution: `normalizationformat.html`.
- Type and field modifiers: `normalization_modifiers.html`.
- Custom book and order features: `norm_custom_types.html`.
- Configuration transformation: `normalization_config_transformer.html`.
- Syntax validation: `normalization_validator.html`.
- Workspace authoring guidance: `NORMALIZATION_AUTHORING_REFERENCE.md`.

