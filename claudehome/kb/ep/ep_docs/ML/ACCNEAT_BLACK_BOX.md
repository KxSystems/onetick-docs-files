---
name: ACCNEAT_BLACK_BOX
kind: event_processor
category: Other
source: ep_guide/EP/ML/ACCNEAT_BLACK_BOX.htm
---

# ACCNEAT_BLACK_BOX

**Type:** Other

**Description:** This EP must be preliminarily trained during back-testing optimization using accneat_black_box_optimizer to act as a "controller" for any strategy. Can wrap any logic which can be trained by appropriate back-testing optimizer and be both used for classification and regression.

In order to enable the event processor, please add accneat_black_box to UDF_DLLS in ONE_TICK_CONFIG file.

**Input:** A time series of ticks

**Output:** A time series of ticks calculated based on input ticks.

**Parameters:**

- **SOURCE_FILE** (string)

Used in predict mode. Points to a file where a trained neural network (the result of backtesting optimization using accneat_black_box_optimizer) is stored.

- **NUM_OUTPUTS** (integer)

Used in train mode. Number of outputs.
 Default: 1

- **STATEFUL** (Boolean)

Used in train mode. Indicates if current output must depend on previous inputs.
 Default: 1

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, classification, regression, back-testing
