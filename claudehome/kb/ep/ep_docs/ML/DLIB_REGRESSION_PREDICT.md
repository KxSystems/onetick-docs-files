---
name: DLIB_REGRESSION_PREDICT
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_REGRESSION_PREDICT.htm
---

# DLIB_REGRESSION_PREDICT

**Type:** Other

**Description:** This [predict regression EP](../_reference/MLAlgorithmsInOneTick.md) can be used to predict the dependent variable from input features using the trained function of any DLIB library based regression EP.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibRegressionPredict

**Input:** A time series of ticks

**Output:** A time series of ticks with additional field which will carry the predicted value.

**Parameters:** This EP supports the following set of parameters (the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md)):

- [**OUTPUT_LABEL**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**INSTANCE_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)

**Examples:** See the predict example in ml_dlib_classify.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
