---
name: DLIB_REGRESSION_STREAM_KRLS_WITH_RADIAL_BASIS_KERNEL
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_REGRESSION_STREAM_KRLS_WITH_RADIAL_BASIS_KERNEL.htm
---

# DLIB_REGRESSION_STREAM_KRLS_WITH_RADIAL_BASIS_KERNEL

**Type:** Other

**Description:** This [streaming regression EP](../_reference/MLAlgorithmsInOneTick.md) uses DLIB library implementation of KRLS kernel recursive least squares algorithm for solving the on-line regression problem. The KRLS trainer is configured to use radial basis kernel.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibRegressionStreamKrlsWithRadialBasisKernel

**Input:** A time series of ticks containing configured feature and output label fields.

**Output:** A time series of ticks with additional field which will carry the predicted value.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**LABEL_FIELD_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**OUTPUT_LABEL**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**PREDICTION_HORIZON_MSEC**](../_reference/MLAlgorithmsInOneTick.md) (long)
- **RBF_GAMMA_VALUE** (double) - The Gamma value for Radial Basis kernel. Intuitively, the gamma parameter defines how far the influence of a single training example reaches, with low values meaning 'far' and high values meaning 'close'. Default: 0.01
- **TOLERANCE** (double) - The tolerance to use for the approximately linearly dependent test in the KRLS algorithm. This is a number which governs how accurately this object will approximate the decision function it is learning. Smaller values generally result in a more accurate estimate while also resulting in a bigger set of dictionary vectors in the learned decision function. Default: 0.001.
- **MAX_DICTIONARY_SIZE** (long) - The maximum number of dictionary vectors this object will use at a time. Default: 1000000

**Examples:** See the krls example in ml_dlib_regression.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
