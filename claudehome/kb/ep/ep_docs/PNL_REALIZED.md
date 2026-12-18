---
name: PNL_REALIZED
kind: event_processor
category: Other
source: ep_guide/EP/PNL_REALIZED.htm
---

# PNL_REALIZED

**Type:** Other

**Description:** Computes the realized Profit and Loss (PNL) on each tick and is applicable to both scenarios, whether selling after buying or buying after selling. 

Python class name: PnlRealized

**Input:** A time series of ticks that includes SIZE, PRICE , and BUY_SELL_FLAG fields. Possible values of BUY_SELL_FLAG field are 'B' or 'b' for buy and 'S' or 's' for sell.

**Output:** A time series of ticks which consists of all input tick fields, unchanged, and an additional field for realized Profit and Loss (PNL), with the name determined by the parameter OUTPUT_FIELD_NAME.

**Parameters:**

- **COMPUTATION_METHOD** (String)

This parameter determines the approach used to calculate the realized Profit and Loss (PnL). Possible options are:

 - **FIFO**

Stands for 'First-In-First-Out,' is used to calculate Profit and Loss (PnL) based on the principle that the first trading positions bought are the first ones to be sold, or conversely, the first trading positions sold are the first ones to be bought. A more detailed description of FIFO method can be found at https://quant.stackexchange.com/questions/53415/pnl-with-fifo-and-lifo

Default: FIFO

Output example:

```
Index	Symbol		 Time				SIZE		PRICE		 BUY_SELL_FLAG	PNL_REALIZED1	PnL_REALIZED::A	 2023/01/01 00:00:01.000	3.0000000	100.0000000	 B		0.00000002	PnL_REALIZED::A	 2023/01/01 00:00:02.000	10.0000000	105.0000000	 B		0.00000003	PnL_REALIZED::A	 2023/01/01 00:00:02.000	4.0000000	107.0000000	 S		23.0000000
```

- **OUTPUT_FIELD_NAME** (String)

This parameter defines the name of the output field.

Default: PNL_REALIZED

**Examples:**

See the examples in PNL_REALIZED_examples.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
