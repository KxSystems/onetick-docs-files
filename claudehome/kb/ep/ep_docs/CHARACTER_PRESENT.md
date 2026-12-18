---
name: CHARACTER_PRESENT
kind: event_processor
category: Filter
source: ep_guide/EP/CHARACTER_PRESENT.htm
---

# CHARACTER_PRESENT

**Type:** Filter

**Description:** Propagates ticks based on whether the value of the field specified by **FIELD** contains a character in the set of characters specified by **CHARACTERS.**

Python class name: CharacterPresent

**Input:** A time series of ticks

**Output:** A filtered time series of ticks

**Parameters:** See [parameters common to many filters](_reference/FilterParams.md).

- [**FIELD**](_reference/FilterParams.md) (mandatory, string)

The name of the field to evaluate

- **CHARACTERS** (list of characters)

A set of characters that are searched for in the value of the FIELD

- **CHARACTERS_FIELD** (field name from where need to take characters)

 If specified, will take a current value of that field and append it to CHARACTERS, if any

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean, optional, the default is false)

Reverses the filtering results by excluding the ticks that have any of the CHARACTERs in their FIELD.

**Examples:**

CHARACTER_PRESENT(FIELD=EXCHANGE,CHARACTERS=BT, CHARACTERS_FIELD=OLD_EXCHANGE)

Only keeps ticks that have the B,T or current character set in OLD_EXCHANGE field in their **EXCHANGE** field.

See CHARACTER_PRESENT in FILTER_EXAMPLES.otq.

Appropriate for this EP, there is also a built-in function [IS_CHARACTER_PRESENT](_reference/BuiltIn.md).

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, screen, filter, values, character, compare, match
