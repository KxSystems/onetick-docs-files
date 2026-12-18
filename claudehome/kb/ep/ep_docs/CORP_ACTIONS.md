---
name: CORP_ACTIONS
kind: event_processor
category: Transformer
source: ep_guide/EP/CORP_ACTIONS.htm
---

# CORP_ACTIONS

**Type:** Transformer

**Description:** Adjusts values using corporate actions information loaded into OneTick from the reference data file. To use it, location of reference database must be specified via OneTick configuration.

Python class name: CorpActions

**Input:** A time series of ticks.

**Output:** A time series of ticks with appropriate adjustments made for corporate actions.

**Parameters:**

- **ADJUSTMENT_DATE** (YYYYMMDD or YYYYMMDDhhmmss)

The date as of which the values are adjusted. If it is not set, the values are adjusted as of the end date in the query. All corporate actions of the types specified in the parameters that lie between the tick timestamp and the adjustment date will be applied to each tick. Notice that the adjustment date is not affected neither by _SYMBOL_PARAM._PARAM_END_TIME nor by the *apply_times_daily* setting. When ADJUSTMENT_DATE parameter is in YYYYMMDD format, the time is assumeed to be 17:00:00 GMT. Such time is chosen in order to try to make sure that corporate actions were already reported for date <YYYYMMDD> for all exchanges in the world, and the trading for the following date did not yet begin on any exchange (and thus nothing yet needs to be adjusted for the corporate actions that will be reported for the following date).

 Default value: the end date given in the query

- **ADJUSTMENT_DATE_TZ** (string)

Timezone for adjustment date. When ADJUSTMENT_DATE parameter is in YYYYMMDD format, ADJUSTMENT_DATE_TZ must be set to GMT.
 Default value: GMT

- **FIELDS** (string [, string])

A comma-separated list of fields to be adjusted. If this parameter is not set, some default adjustments will take place if appropriately named fields exist in the tick:

If the ADJUST_RULE parameter is set to PRICE, and the PRICE field is present, it will get adjusted. If the fields ASK_PRICE or BID_PRICE are present, they will get adjusted. If fields ASK_VALUE or BID_VALUE are present, they will get adjusted

If the ADJUST_RULE parameter is set to SIZE, and the SIZE field is present, it will get adjusted. If the fields ASK_SIZE or BID_SIZE are present, they will get adjusted. If fields ASK_VALUE or BID_VALUE are present, they will get adjusted.

Default value: Empty

- **ADJUST_RULE** (PRICE|SIZE)

When set to PRICE, adjustments are applied under the assumption that fields to be adjusted contain prices (adjustment direction is determined appropriately). When set to SIZE, adjustments are applied under the assumption that fields contain sizes (adjustment direction is opposite to that when the parameter's value is PRICE).
 Default value: PRICE

- **APPLY_SPLIT** (Boolean)

If true, adjustments for splits are applied.
 Default value: true

- **APPLY_SPINOFF** (Boolean)

If true, adjustments for spin-offs are applied. By default, spinoff adjustments are not allowed when ADJUST_RULE=SIZE. Main configuration parameter REF_DATA.ALLOW_SPINOFF_EVENTS_FOR_SIZE_ADJUST_RULE can be used to override this restriction.
 Default value: false

- **APPLY_CASH_DIVIDEND** (Boolean)

If true, adjustments for cash dividends are applied.
 Default value: false

- **APPLY_STOCK_DIVIDEND** (Boolean)

If true, adjustments for stock dividends are applied.
 Default value: false

- **APPLY_SECURITY_SPLICE** (Boolean)

If true, adjustments for security splices are applied.
 Default value: false

- **APPLY_OTHERS** (string)

A comma-separated list of names of custom adjustment types to apply.
 Default value: empty

- **APPLY_ALL** (Boolean)

If true, applies all types of adjustments, both built-in and custom. Main configuration parameters REF_DATA.CORP_ACTIONS_TO_INCLUDE_IN_APPLY_ALL_FOR_PRICE_METHOD and REF_DATA.CORP_ACTIONS_TO_INCLUDE_IN_APPLY_ALL_FOR_SIZE_METHOD can be used to restrict the adjustment types that are applied, separately for ADJUST_RULE=PRICE and ADJUST_RULE=SIZE.
 Default value: false

See the Reference Database Guide for details about how to specify custom adjustment types.

This processor can be customized and is naturally extensible to other corporate actions such as mergers, warrants, rights, and other types of events that need to be specially handled. Such events need to be expressed as additive and multiplicative adjustments and supplied through the reference data file.

**Examples:**

Outputs a stream of ticks adjusted for splits and cash dividends as of 20031201:

```
CORP_ACTION (20031201, , PRICE, true, false, false, true);CORP_ACTION (20031201, , SIZE, true, false, false, false);
```

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
