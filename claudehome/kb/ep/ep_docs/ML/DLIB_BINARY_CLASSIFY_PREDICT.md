---
name: DLIB_BINARY_CLASSIFY_PREDICT
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_BINARY_CLASSIFY_PREDICT.htm
---

# DLIB_BINARY_CLASSIFY_PREDICT

**Type:** Other

**Description:** This [predict binary classification EP](../_reference/MLAlgorithmsInOneTick.md) can be used to classify input ticks using the trained classifier of any DLIB library based binary classification EP.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibBinaryClassifyPredict

**Input:** A time series of ticks

**Output:** A time series of ticks with additional fields which will carry the predicted value, the measure of confidence and probability of being classified into positive class if [ENABLE_PROBABILITY_ESTIMATES](../_reference/MLAlgorithmsInOneTick.md) is set.

**Parameters:** This EP supports the following set of parameters (the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md)):

- [**OUTPUT_LABEL**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**INSTANCE_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**PROBABILITY_THRESHOLD**](../_reference/MLAlgorithmsInOneTick.md) (double)

**Examples:** See the predict example in ml_dlib_classify.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
