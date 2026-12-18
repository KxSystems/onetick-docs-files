---
name: REGEX_MATCHES
kind: event_processor
category: Filter
source: ep_guide/EP/REGEX_MATCHES.htm
---

# REGEX_MATCHES

**Type:** Filter

**Description:** Propagates ticks based on whether the value in the field specified by FIELD matches the regular expression specified by PATTERN.

Python class name: RegexMatches

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- [**FIELD**](_reference/FilterParams.md) (string)
- **PATTERN** (string)

Pattern to match, expected to be a Perl 5 regular expression.

**Examples:**

REGEX_MATCHES(DISCARD_ON_MATCH=true,FIELD=SIZE,PATTERN="0.*0")

See the REGEX_MATCHES example in FILTER_EXAMPLES.otq.

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, match, filter, pattern, screen
