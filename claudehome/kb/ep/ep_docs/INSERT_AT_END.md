---
name: INSERT_AT_END
kind: event_processor
category: Other
source: ep_guide/EP/INSERT_AT_END.htm
---

# INSERT_AT_END

**Type:** Other

**Description:** INSERT_AT_END is a single-input single-output EP. It has two modes: passthrough mode and no-pass mode.

In passthrough mode, it operates as a passthrough, except that it adds a field AT_END, which is set to zero for all inbound ticks and set to 1 for an additional tick that is generated when the data ends.

In no-pass mode, it creates only one tick at the end. If FIELDS_OF_ADDED_TICK is specified, the created tick will have the corresponding scheme, except if the scheme has a field whose name matches DELIMITER_NAME (default AT_END) the value of this field will be set to 1. If FIELDS_OF_ADDED_TICK is not specified, it creates only one tick at the end, which has the AT_END field with value set to 1.

Additionally, if FIELDS_OF_ADDED_TICK is specified in passthrough mode, then INSERT_IF_INPUT_IS_EMPTY must be set to true, in which case, if there is no tick at all, the behavior will be the same as in no-pass mode.

Python class name: InsertAtEnd

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **PROPAGATE_TICKS** (Boolean)

Indicates if the EP should work on passthrough mode or not.
 Default: true (i.e., passthrough mode is turned on)

- **DELIMITER_NAME** (string)

Identifies end field delimiter name.
 Default: AT_END

- **FIELDS_OF_ADDED_TICK** (string)

A parameter in the following form: FIELD_1 [TYPE_1]=CONST_EXPR_1, FIELD_2 [TYPE_2]=CONST_EXPR_1, … ,FIELD_N [TYPE_N]=CONST_EXPR_1.
 The name of the new field is "identifier." Supported types are listed [here](_reference/FieldTypeDeclarations.md). If the type specification is omitted, the type will be detected automatically (long, double, decimal or string).
 CONST_EXPR_ used above are[logiical expressions.](_reference/LogicalExpressions.md)
 Default: <empty>

- **INSERT_IF_INPUT_IS_EMPTY** (Boolean)

Regulates the behavior in case of passthrough mode if FIELDS_OF_ADDED_TICK is specified.
 if false, an exception will be thrown.
 if true, if there is no tick at all, the behavior will be the same as in the no-pass mode.
 Default: false

See the INSERT_AT_END example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick, end, enhance, insert
