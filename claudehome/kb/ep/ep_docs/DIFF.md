---
name: DIFF
kind: event_processor
category: Other
source: ep_guide/EP/DIFF.htm
---

# DIFF

**Type:** Other

**Description:** Compares two time series based on tick non-decreasing value fields specified in NON_DECREASING_VALUE_FIELDS, outputting the differences between them. A tick from the first time series is considered to match a tick from the second time series if both ticks have identical non-decreasing value fields values and matching values of all fields that are present in both ticks and are not listed as the fields to be ignored. A field is considered to match another field if both fields have identical names, comparable types, and identical values. The first source is considered to be the base for starting the matching process. If a match is found, all ticks in the second source that occur before the first matched tick are considered different from those in the first source. The subsequent searches for the matches in the second source will begin after this latest matched tick. The ticks from the second source that are between the found matches are considered different from the ticks in the first source

Both input time series must have associated names. In graph queries, this is accomplished by assigning a source name to each input of the DIFF event processor (EP). In chain queries, use of tick type in the form:

<db_name1>::<tick_type1>+<db_name2>::<tick_type2>

(For example, TAQ::TRD+NYSE_OB::OB) will result in an input time series of DIFF named <tick_type1> and <tick_type2>.

When SHOW_MATCHING_TICKS=false (default case), the output of this EP consists of unmatched ticks from both input time series, joined pairwise by equal  values of NON_DECREASING_VALUE_FIELDS. If, for a given set of values of NON_DECREASING_VALUE_FIELDS, the number of unmatched ticks in the first time series is not equal to the number of unmatched ticks in the second time series, then the remaining after the pairwise join ticks from one of the time series are output unpaired.

When SHOW_MATCHING_TICKS=true, the output of this EP consists of matched ticks from both input time series, joined pairwise by equal  values of NON_DECREASING_VALUE_FIELDS  and of all other fields that are not explicitly listed as the fields to ignore. 

Field names in an output tick are represented as <source_name>.<field_name>. The output tick will also carry the position(s) of input tick(s) in input time series in field <source_name>.INDEX for each source. The lowest position number is 1. 

Python class name: Diff

**Input:** Two time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **FIELDS** (string [, string])

A comma-separated list of fields to be used or ignored while comparing input time series. If this value is not set, all fields are used in comparison.
 Default: empty

- **NON_DECREASING_VALUE_FIELDS** (string [, string])

A comma-separated list of non-decreasing value fields to be considered for matching. If value of this parameter is TIMESTAMP, it compares two time series based on tick timestamp.
 If a value other than TIMESTAMP is specified, a field named <source_name>.<TIMESTAMP> will be added to the tick whose value equals the tick's primary timestamp.
 Default: TIMESTAMP

- **SHOW_MATCHING_TICKS ** (bool)

 If specified, the output of this EP consists of matched ticks from both input time series instead of unmatched ticks.
 The output tick timestamp is equal to the earliest timestamp of its corresponding input ticks.
 Default: false

- **SHOW_ALL_TICKS ** (bool)

 If specified, the output of this EP consists of both matched and unmatched ticks from both input time series.
 MATCH_STATUS field will be added to the output tick with the possible values of

 - 0-different ticks
 - 1-matching ticks
 - 2-tick from one source only

 Default: false

- **IGNORE** (Boolean)

If true, fields specified in the FIELDS parameter are ignored while comparing the input time series. Otherwise, only the fields that are specified in the FIELDS parameter are used to calculate the difference between them. If the FIELDS parameter is empty, the value of this parameter is ignored.
 Default: true

- **OUTPUT_IGNORED_FIELDS** (Boolean)

If false, the fields which are not used in comparison are excluded from the output. Otherwise, all fields are propagated.
 Default: true

- **THRESHOLD** (integer)

Specifies the *n* number of first diff ticks to propagate.
 Default: <unlimited>

- **SHOW_ONLY_FIELDS_THAT_DIFFER** (Boolean)

If true, the EP outputs only the tick fields the values of which were different.
 Default: false

See the DIFF example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: math, compare, timestamps, difference, spread, diff, range, variance
