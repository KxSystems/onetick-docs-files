---
name: RENAME_FIELDS
kind: event_processor
category: Transformer
source: ep_guide/EP/RENAME_FIELDS.htm
---

# RENAME_FIELDS

**Type:** Transformer

**Description:** Renames one or more fields for each tick in the input stream. If a field whose name is to be changed does not exist, it is ignored.

Python class name: RenameFieldsEp

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **RENAME_FIELDS** (string)

Specifies a comma-separated list of old-name=new-name pairs.

- **USE_REGEX** (Boolean)

If true, then old-name=new-name pairs in the **RENAME_FIELDS** parameter are treated as regular expressions. This allows bulk renaming for field names. Notice that regular expressions for old names are treated as if both their prefix and their suffix are .*, i.e. the prefix and suffix match any substring. As a result, old-name XX will match all of aXX, aXXB, and XXb, when USE_REGEX=true. You can have old-name begin from ^ to indicate that .* prefix does not apply, and you can have old name end at $ to indicate that .* suffix does not apply.
 Default: false

- **FIELDS_TO_SKIP** (string)

A comma-separated list of regular expressions for specifying fields that should be skipped (i.e., not be renamed). If a field is matched by one of the specified regular expressions, it won't be considered for renaming.
 Default: empty

- **EXISTING_FIELDS_HANDLING** (THROW/OVERRIDE/KEEP_EXISTING)

Determines what happens when a new name of a renamed field is the name of another field of the input tick that is not renamed itself. If set to THROW, an exception is thrown. If set to OVERRIDE, that other field is removed from the output tick and the renamed field takes its name, keeping its own type and value. If set to KEEP_EXISTING, that other field is kept as is and the renaming is not performed, i.e. the renamed field keeps its original name.
 Notice that an exception is thrown regardless of the value of this parameter, if two fields are renamed to the same name.
 Default: THROW

**Examples:**

RENAME_FIELD (RENAME_FIELDS="COND=CONDITION")

The following **RENAME_FIELDS** EP removes "left." and "right." prefixes for all fields, beside the ones with the ".TIMESTAMP" suffix.

RENAME_FIELDS(RENAME_FIELDS="left\.(.*)=\1,right\.(.*)=\1",USE_REGEX=true,FIELDS_TO_SKIP=".*TIMESTAMP")

The following **RENAME_FIELDS** EP removes changes all field names to upper case.

RENAME_FIELDS(RENAME_FIELDS="(.*)=\u1",USE_REGEX=true)

See the RENAME_FIELDS example in TRANSFORMER_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
