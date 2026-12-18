---
name: DLIB_REGRESSION_TRAIN_KRR_WITH_RADIAL_BASIS_KERNEL
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_REGRESSION_TRAIN_KRR_WITH_RADIAL_BASIS_KERNEL.htm
---

# DLIB_REGRESSION_TRAIN_KRR_WITH_RADIAL_BASIS_KERNEL

**Type:** Other

**Description:** This [train regression EP](../_reference/MLAlgorithmsInOneTick.md) uses DLIB library implementation of KRR (Kernel Ridge Regression) algorithm for solving the regression problem. The KRR trainer is configured to use radial basis kernel.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibRegressionTrainKrrWithRadialBasisKernel

**Input:** A time series of ticks containing configured feature and output label fields.

**Output:**The set of [regression metrics](../_reference/MLAlgorithmsInOneTick.md) computed over the cross validation set selected from the input data.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**LABEL_FIELD_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**INSTANCE_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**TRAINING_SAMPLE_RATE**](../_reference/MLAlgorithmsInOneTick.md) (int)
- **RBF_GAMMA_VALUE** (double) - The Gamma value for Radial Basis kernel. Intuitively, the gamma parameter defines how far the influence of a single training example reaches, with low values meaning 'far' and high values meaning 'close'. Default: 0.05
- **SEARCH_LAMBDA_VALUES** (string) - the semicolon ';' separated list of double values indicating the range of lambda which will be searched to find the better classifier.
- **MAX_BASIS_SIZE** (long) - The maximum number of basis vectors to use..

**Examples:** See the krr example in ml_dlib_regression.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
