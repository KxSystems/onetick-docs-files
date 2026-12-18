---
name: FIX_BOOK_EXCH_TIME
kind: event_processor
category: Transformer
source: ep_guide/EP/HELPER/FIX_BOOK_EXCH_TIME.htm
---

# FIX_BOOK_EXCH_TIME

**Type:** Transformer

**Description:** Sets exchange time field for ticks with RECORD_TYPE equal to 'B' or 'E' and intermediate state ticks. For ticks where RECORD_TYPE is 'B', it sets exchange time of the next tick in the time series. For ticks where RECORD_TYPE is 'E', it sets the exchange time of the previous tick. For intermediate state ticks, it sets the exchange time of the previous tick, if there is any; otherwise it sets it to zero.

The exchange time field name is specified as an input parameter.

Python class name: HelperFixBookExchTime

**Input:** A time series of ticks.

**Output:** A modified time series of ticks, one output tick for each input tick.

**Parameters:**

- **EXCHANGE_TIME_FIELD** (string)

Specifies the name of the exchange time field.
 Default: EXCH_TIME

- **PREPARE_FOR_UPDATE_TIMESTAMP** (Boolean)

If set to true exchange time will be stored in DELETED_TIME for intermediate state ticks.
 Default: false

[Transformers](../_reference/Transformers.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)
