---
name: FX_CONVERTER
kind: event_processor
category: Transformer
source: ep_guide/EP/FX_CONVERTER.htm
---

# FX_CONVERTER

**Type:** Transformer

**Description:** Converts values into another currency using per-symbol currency information loaded into OneTick from the reference data file. To use it, the REF_DATA_DB_DIR configuration parameter must be set to point to the location of the reference database (parameter must be set in one_tick_config.txt - see the **Main configuration file** section in **OneTick Installation and Administration Guide**). Use of reference data can be avoided if the value of SOURCE_CURRENCY parameter is set. 

Python class name: FxConverter

**Input:** A time series of ticks.

**Output:** A time series of ticks with values of one or more fields adjusted for FX rate.

**Parameters:**

- **TARGET_CURRENCY**

The currency into which values need to be converted.

- **FX_DATABASE**

The OneTick database name that holds FX time series for conversion from the symbol's currency into the target currency.

- **FX_GRAPH**

The name of the .otq file that contains a graph that processes ticks from the FX time series before they enter this currency conversion node. If not specified, the PASSTHROUGH event processor with parameter GO_BACK_SECONDS=86400 gets applied to FX time series ticks before they enter this currency conversion node.

- **FX_GRAPH_PARAMS**

An optional parameter that specifies parameters of the query specified in FX_GRAPH.

- **FX_SERIES_TICK_TYPE**

The tick type of FX ticks.
 Default: TRD

- **FIELDS_TO_CONVERT**

A comma-separated list of fields to be converted into the target currency.
 Default: If the ticks that need to be converted contain only one field, this field will be converted.
 Otherwise, it is PRICE, if present.
 Otherwise, ASK_PRICE and BID_PRICE, if present.
 Otherwise, ASK_VALUE and BID_VALUE, if present.

- **FX_FIELD**

The field in the FX tick that carries the FX rate.
 Default: If an FX tick contains only one field, the name of this field

- **FX_RATE_TYPE**

Identifies the type of FX rate to use for conversion. For example, intraday rate or daily rate can be used. The SYMBOLOGY_MAPPING section of the OneTick reference data file which maps ISO_CURRENCY symbology (<ISO code for currency1>/<ISO code for currency2>) to the symbology of the FX_DATABASE, should have FX_RATE_TYPE values in the exchange column for ISO_CURRENCY symbology.

- **SOURCE_CURRENCY**

The currency of the input time series. If not specified, the currency of the security that is represented by the input time series is determined and used in the conversion process.

- **SAME_TIMESTAMP_POLICY**

Policy used to select FX tick to apply to a given input tick. Supported values are SAME_TIMESTAMP_POLICY_ARRIVAL_ORDER and SAME_TIMESTAMP_POLICY_EACH_WITH_LATEST_FX. When the policy is set to SAME_TIMESTAMP_POLICY_ARRIVAL_ORDER, the latest FX tick which arrived at FX_CONVERTER EP before the input tick is used for FX conversion. When the policy is set to SAME_TIMESTAMP_POLICY_EACH_WITH_LATEST_FX, the latest FX tick that have the same or smaller timestamp than the input tick is used for FX conversion.
 Default: SAME_TIMESTAMP_POLICY_ARRIVAL_ORDER

**Examples:** Outputs a stream of trade ticks with PRICE field converted to British pounds.

FX_CONVERTER (TARGET_CURRENCY='GBP', FX_DATABASE='EBS',FX_FIELD='PRICE');

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
