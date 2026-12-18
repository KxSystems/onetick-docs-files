---
name: DLIB_BINARY_CLASSIFY_STREAM_SVM_PEGASOS_WITH_RADIAL_BASIS_KERNEL
kind: event_processor
category: Other
source: ep_guide/EP/ML/DLIB_BINARY_CLASSIFY_STREAM_SVM_PEGASOS_WITH_RADIAL_BASIS_KERNEL.htm
---

# DLIB_BINARY_CLASSIFY_STREAM_SVM_PEGASOS_WITH_RADIAL_BASIS_KERNEL

**Type:** Other

**Description:** This [streaming classification EP](../_reference/MLAlgorithmsInOneTick.md) uses DLIB library implementation of online SVM Pegasos (Support Vector Machine with Pegasos algorithm) algorithm for training a support vector machine for solving binary classification problems. This SVM training algorithm has two interesting properties. First, the pegasos algorithm itself converges to the solution in an amount of time unrelated to the size of the training set (in addition to being quite fast to begin with). This makes it an appropriate algorithm for learning from very large datasets. Second, this object uses the kcentroid object to maintain a sparse approximation of the learned decision function. This means that the number of support vectors in the resulting decision function is also unrelated to the size of the dataset (in normal SVM training algorithms, the number of support vectors grows approximately linearly with the size of the training set).

The SVM Pegasos trainer is configured to use radial basis kernel. Like other [binary classification](../_reference/MLAlgorithmsInOneTick.md) EPs it is required that the input data be labeled as positive and negative with +1 and -1 values respectively.

In order to enable the event processor, please add LOAD_ML_DLIB_UDEPS=true to your ONE_TICK_CONFIG file. Please check compatibility to see if the EP is supported in your distribution.

Python class name: Ml_dlibBinaryClassifyStreamSvmPegasosWithRadialBasisKernel

**Input:** A time series of ticks containing a filed representing the actual (expected) classification label (-1 or +1).

**Output:** A time series of ticks with additional fields which will carry the predicted value and the measure of confidence.

**Parameters:** The EP supports following set of parameters, the description of the common parameters can be found [here](../_reference/MLAlgorithmsInOneTick.md):

- [**FEATURES_FIELD_NAMES**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**LABEL_FIELD_NAME**](../_reference/MLAlgorithmsInOneTick.md) (string)
- [**OUTPUT_LABEL**](../_reference/MLAlgorithmsInOneTick.md) (string)
- **RBF_GAMMA_VALUE** (double) - The Gamma value for Radial Basis kernel. Cannot be used when optimization objective is specified. Intuitively, the gamma parameter defines how far the influence of a single training example reaches, with low values meaning 'far' and high values meaning 'close'.
- **LAMBDA_CLASS_1** (double) - The SVM regularization term for the +1 class. It is the parameter that determines the trade off between trying to fit the + 1 training data exactly or allowing more errors but hopefully improving the generalization ability of the resulting classifier. Smaller values encourage exact fitting while larger values may encourage better generalization.It is also worth noting that the number of iterations it takes for this algorithm to converge is proportional to 1 / lambda. So smaller values of this term cause the running time of this algorithm to increase. Default:0.0001
- **LAMBDA_CLASS_2** (double) - The SVM regularization term for the -1 class. It has the same properties as the LAMBDA_CLASS1 parameter except that it applies to the - 1 class. Default:0.0001
- **MAX_NUM_SV** (long) - The maximum number of support vectors this object is allowed to use.
- **TOLERANCE** (double) - The tolerance used by the internal kcentroid object to represent the learned decision function.Smaller values of this tolerance will result in a more accurate representation of the decision function but will use more support vectors(up to a max of MAX_NUM_SV)

**Examples:** See the svm_pegasos example in ml_dlib_classify.otq.

Machine Learning event processors

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: ml, machine learning, binary classification
