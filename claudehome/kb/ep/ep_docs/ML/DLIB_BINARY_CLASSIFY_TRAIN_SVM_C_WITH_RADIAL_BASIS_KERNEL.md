---
name: DLIB_BINARY_CLASSIFY_TRAIN_SVM_C_WITH_RADIAL_BASIS_KERNEL
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_BINARY_CLASSIFY_TRAIN_SVM_C_WITH_RADIAL_BASIS_KERNEL.htm
---

# DLIB_BINARY_CLASSIFY_TRAIN_SVM_C_WITH_RADIAL_BASIS_KERNEL

**Type:** Other

**Description:** This [train classification EP](../_reference/MLAlgorithmsInOneTick.md) uses DLIB library implementation of C SVM (Support Vector Machine) for solving the binary classification problem. The SVM_C trainer is configured to use radial basis kernel. Like other [binary classification](../_reference/MLAlgorithmsInOneTick.md) EPs it is required that the input data be labeled as positive and negative with +1 and -1 values respectively.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibBinaryClassifyTrainSvmCWithRadialBasisKernel

**Input:** A time series of ticks containing a filed representing the actual (expected) classification label (-1 or +1).

**Output:**The set of [binary performance metrics](../_reference/MLAlgorithmsInOneTick.md) computed over the cross validation set selected from the input data.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**LABEL_FIELD_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**INSTANCE_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**ENABLE_PROBABILITY_ESTIMATES**](../_reference/MLAlgorithmsInOneTick.md) (boolean)
- [**PROBABILITY_THRESHOLD_GRANULARITY**](../_reference/MLAlgorithmsInOneTick.md) (double)
- [**OPTIMIZATION_OBJECTIVE**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**TRAINING_SAMPLE_RATE**](../_reference/MLAlgorithmsInOneTick.md) (int)
- **RBF_GAMMA_VALUE** (double) - The Gamma value for Radial Basis kernel. Cannot be used when optimization objective is specified. Intuitively, the gamma parameter defines how far the influence of a single training example reaches, with low values meaning 'far' and high values meaning 'close'.
- **EPSILION** (double) - one approach to reduce the SVM training time it using a bigger stopping epsilon. However, this might make the outputs less reliable. But sometimes it works out well. Default: 0.001
- **C_1_CLASS** (double) - The SVM regularization parameter for the +1 class. It is the parameter that determines the trade off between trying to fit the + 1 training data exactly or allowing more errors but hopefully improving the generalization ability of the resulting classifier.Larger values encourage exact fitting while smaller values of C1 may encourage better generalization. Default: 1
- **C_2_CLASS** (double) - The SVM regularization parameter for the -1 class. It is the parameter that determines the trade off between trying to fit the - 1 training data exactly or allowing more errors but hopefully improving the generalization ability of the resulting classifier.Larger values encourage exact fitting while smaller values of C2 may encourage better generalization. Default: 1

**Examples:** See the svm_c example in ml_dlib_classify.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
