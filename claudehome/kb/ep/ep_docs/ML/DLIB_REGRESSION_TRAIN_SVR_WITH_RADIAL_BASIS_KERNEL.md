---
name: DLIB_REGRESSION_TRAIN_SVR_WITH_RADIAL_BASIS_KERNEL
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_REGRESSION_TRAIN_SVR_WITH_RADIAL_BASIS_KERNEL.htm
---

# DLIB_REGRESSION_TRAIN_SVR_WITH_RADIAL_BASIS_KERNEL

**Type:** Other

**Description:** This [train regression EP](../_reference/MLAlgorithmsInOneTick.md) uses DLIB library implementation of SVR epsilon-insensitive support vector regression algorithm. The SVR trainer is configured to use radial basis kernel.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibRegressionTrainSvrWithRadialBasisKernel

**Input:** A time series of ticks containing configured feature and output label fields.

**Output:**The set of [regression metrics](../_reference/MLAlgorithmsInOneTick.md) computed over the cross validation set selected from the input data.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**LABEL_FIELD_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**INSTANCE_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**TRAINING_SAMPLE_RATE**](../_reference/MLAlgorithmsInOneTick.md) (int)
- **RBF_GAMMA_VALUE** (double) - The Gamma value for Radial Basis kernel. Intuitively, the gamma parameter defines how far the influence of a single training example reaches, with low values meaning 'far' and high values meaning 'close'. Default: 0.05
- **EPSILION** (double) - The error epsilon that determines when training should stop. Generally a good value for this is 0.001. Smaller values may result in a more accurate solution but take longer to execute. Default: 0.001
- **EPSILION_INSENSITIVITY** (double) - Epsilon-insensitive regression means we do regression but stop trying to fit a data point once it is 'close enough'. And this value defines the concept of 'close enough'. Default: 0.001
- **C_CLASS** (double) - The SVR regularization parameter. It is the parameter that determines the trade-off between trying to reduce the training error or allowing more errors but hopefully improving the generalization of the resulting decision_function. Larger values encourage exact fitting while smaller values of C may encourage better generalization.

**Examples:** See the svr example in ml_dlib_regression.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
