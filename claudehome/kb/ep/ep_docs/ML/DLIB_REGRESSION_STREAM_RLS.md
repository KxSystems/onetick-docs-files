---
name: DLIB_REGRESSION_STREAM_RLS
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_REGRESSION_STREAM_RLS.htm
---

# DLIB_REGRESSION_STREAM_RLS

**Type:** Other

**Description:** This [streaming regression EP](../_reference/MLAlgorithmsInOneTick.md) uses DLIB library implementation of RLS recursive least squares algorithm for solving the on-line regression problem.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibRegressionStreamRls

**Input:** A time series of ticks containing configured feature and output label fields.

**Output:** A time series of ticks with additional field which will carry the predicted value.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**LABEL_FIELD_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**OUTPUT_LABEL**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**PREDICTION_HORIZON_MSEC**](../_reference/MLAlgorithmsInOneTick.md) (long)
- **FORGET_FACTOR** (double) - The exponential forgetting factor. A value of 1 disables forgetting and results in normal least squares regression. On the other hand, a smaller value causes the regression to forget about old training examples and prefer instead to fit more recent examples. The closer the forget factor is to zero the faster old examples are forgotten. Default: 1.0
- **C_CLASS** (double) - The regularization parameter. It is the parameter that determines the trade-off between trying to fit the training data or allowing more errors but hopefully improving the generalization of the resulting regression. Larger values encourage exact fitting while smaller values of C may encourage better generalization. Default: 1000.0.

**Examples:** See the rls example in ml_dlib_regression.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
