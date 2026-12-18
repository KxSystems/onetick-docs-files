---
name: MLAlgorithmsInOneTick
kind: reference
category: Guide
source: ep_guide/EP/MLAlgorithmsInOneTick.htm
---

# MLAlgorithmsInOneTick

**OVERVIEW**

OneTick provides a family of event processors using different machine learning algorithms to perform binary classification and regression. Event processors are divided into Train, Predict and Stream (on-line) subsets. Train event processors are designed to calculate the decision function parameters, to be used to predict future events. For each classification and regression algorithm, a standalone Train EP is implemented.

In the meantime, Predict event processors wrap over the trained function and produce a prediction for each input event. On the contrary of multiple Train EPs, a single Predict EP can utilize the prediction functionality for a set of classification algorithms and another one - for the set of regression algorithms. This is because the information about prediction algorithm can be serialized alongside with trained function, and there is no need to specify the algorithm type and parameters manually.

Unlike Train and Predict event processors which should be used sequentially, to train the decision function and then use it for prediction, the Stream event processors are wrapped over online learning algorithms and perform continuous training and prediction over the input data. Nevertheless, to boost the performance of Stream event processors, it is possible to configure them to cache the learned function and initialize from at the start of the next run.

The parameters between these different EPs/queries are transferred through OneTick derived databases.

**Derived database naming and configuration**

The name of the derived database stands as a key for accessing or recording the trained information. It is generated from the following components:

- **root database name** - to use ML algorithms, it is required to define ML_ROOT database and add the following permission info into the database section of the access control file:

```
<DB ID="ML_ROOT">
 <ALLOW USER=_owner_ WRITE_ACCESS="true"/>
</DB>
```

 ML_ROOT should be defined as an **accelerator** database (see accelerator.html) in the locator and [start_time, end_time) interval should include the current time.
- **username** - this is used in derived database naming to perform the access control - i.e. to allow modifying trained information only authors.
- **training instance name** - this option allows users to isolate different training outputs for the same security. Each classification EP has an option to specify the name of the training instance. In Train EPs, this option is used as a key to store the parameters of the trained classifier. Similarly, Predict EPs use this key to retrieve the information about the trainer (for example, which algorithm and what features were used for training) as well as the parameters of the trained function. Similarly, Stream EPs use this both to store and retrieve the trained information.
 The format of this option is <db_component>[<model_id>], where mandatory db_component part is used in the naming of the derived database, while model_id optional id is used as a part of a key to store and find the trained model from the database. If model_id is not specified in the training mode, then OneTick library will use the top level query ID (a unique ID) to store the model. In the meantime, in predict mode, if model_id is not specified or in case there are several trained models with the same model_id, then the last trained model will be picked from the database.

## Binary Classification Event Processors

Binary classification is a subset of classification problem where the input data is labeled as positive and negative with +1 and -1 values respectively. The prediction EPs output probabilities in the [0, 1] range. However, if a threshold is chosen, they will output -1 values for negative samples and +1 values for positive samples.

**Binary Classification Performance Metrics**

OneTick comes with a list of built-in binary classification metrics. These metrics are used to compute the performance of the trained algorithm and if also selected to auto-tune (for Train EPs) the training parameters to optimize the prediction function. Different metrics are sensitive to different factors (for example one can be sensitive only to positive predictions and ignore true/false negative predictions). The following concepts are generally considered when assessing the performance of a predictor. The set of samples which the predictor correctly says they are positive - these are called true positive TP, samples, which are positive, but our predictor incorrectly claims they are not - false negatives FN, samples which are negative, and the test says they are not positive - true negative TN, and finally, there might be negative samples which the test claims to be positive - false positive FP. The following is the list of supported built-in binary classification metrics:

- AUC - Area Under ROC Curve. Each point on the ROC Curve is the dependency between True positive rate and False positive rate. Those points are computed according to different prediction thresholds from [0, 1] interval. The values less than or equal to the threshold are considered as negative, while the values greater than the threshold are considered as positive predictions. The threshold is then changed in the [0, 1] range to generate the Curve and then the area is computed, which is always less than 1. Note that the area equals to 0.5 indicates that the prediction is as good as a random guess. Applicable only with enabled probability estimates.
- ACC - accuracy, this metric is computed as (TP + TN)/(TP + TN + FP + FN).
- F_SCORE(*beta*) - this metric doesn't take into account true negative prediction rate, therefore other metrics might be preferable. It is defined as (1 + *beta*^2) x TP / ((1 + *beta*^2) x TP + (*beta*^2) x FN + FP), where *beta* is a positive real number. This generic formula is applied when F_SCORE is used as an optimization objective, however, when used as a performance metric F1_SCORE (F_SCORE with *beta*=1) is computed.

**Common options**

The following set of options are common for all Train binary classification event processors:

- **FEATURES_FIELD_NAMES** - the comma-separated list of fields standing for training features. It is required that all fields be double convertible (integers or doubles).
- **LABEL_FIELD_NAME** - the field name which should be used as a classification label. In binary classification EPs, this field may have only +1 and -1 values.
- **INSTANCE_NAME** - the name of the training instance as described above, the value is used as a key to cache the calculated options of the training algorithm.
- **ENABLE_PROBABILITY_ESTIMATES** - if set enables probability estimates with cost of longer training.
- **PROBABILITY_THRESHOLD_GRANULARITY** - this option is used alongside with AUC optimization objective. The ROC Curve is plotted according to different threshold values from the [0, 1] interval, and this option defines the iteration step. The value should be in the (0, 0.5] range.
- **OPTIMIZATION_OBJECTIVE** - all training algorithms come with some set of configurable features, and the user can either specify all options or enable auto-tuning to deduce the optimal values for some of the features according to the chosen optimization objective. The supported optimization objectives for binary classification algorithms are AUC, ACC, and F_SCORE as defined [above](MLAlgorithmsInOneTick.md).
- **TRAINING_SAMPLE_RATE** - specifies proportion of input samples used for training and cross-validation. If set to N, every (N+1)th input tick is be used for cross-validation. If set to 0 all samples are used for training.

The following set of options are common for all Predict binary classification event processors:

- **OUTPUT_LABEL** - the field name where the predicted output should be written.
- **INSTANCE_NAME** - the name of the training instance as described above, the value is used as a key to retrieve the classifier information.
- **PROBABILITY_THRESHOLD** - the double value from the (0, 1) interval which will be used to classify predicted probabilities into positive and negative classes. If not set the best threshold computed during training is used. Applicable only with ENABLE_PROBABILITY_ESTIMATES set.

The following set of options are common for all Stream binary classification event processors:

- **FEATURES_FIELD_NAMES** (string)
- **LABEL_FIELD_NAME** (string)
- **OUTPUT_LABEL** (string)
- **INSTANCE_NAME** - the name of the training instance as described above, the value is used as a key to cache and retrieve the classifier information.
- **THRESHOLD** - the double value which will be used to classify predicted values into positive and negative classes. The values smaller than the THRESHOLD are considered as negative, while the others as positive samples. If not specified then the predicted values will be outputted.
- **PREDICTION_HORIZON_MSEC** - The horizon of event prediction in milliseconds. Stream EPs would cache the input ticks to join them with the labels from ticks arrived in PREDICTION_HORIZON_MSEC interval to compose a training sample. Consequently, the predicted value represents the guessed value in PREDICTION_HORIZON_MSEC interval.

## Regression Event Processors

Regression machine learning algorithms tend to find the relationship between input features and a dependent output variable.

**Regression Performance Metrics**

OneTick comes with a list of built-in regression metrics. These metrics are used to compute the performance of the trained algorithm. The following is the list of supported built-in binary classification metrics:

- MEAN_SQUARED_ERROR - Mean Squared Error - measures the average of the squares of the errors or deviations—that is, the difference between the estimator and what is estimated.
- R_SQUARED_CORRELATION - R Squared Correlation - give some information about the goodness of fit of a model.

**Common options**

The following set of options are common for all Train regression event processors:

- **FEATURES_FIELD_NAMES** - the comma-separated list of fields standing for training features. All the fields are required to be double convertible (integers or doubles).
- **LABEL_FIELD_NAME** - the field name of a dependent variable which should be predicted.
- **INSTANCE_NAME** - the name of the training instance as described above, the value is used as a key to cache the calculated options of the training algorithm.
- **TRAINING_SAMPLE_RATE** - specifies proportion of input samples used for training and cross-validation. If set to N, every (N+1)th input tick is be used for cross-validation. If set to 0 all samples are used for training.

The following set of options are common for all Predict regression event processors:

- **OUTPUT_LABEL** - the field name where the predicted output should be written.
- **INSTANCE_NAME** - the name of the training instance as described above, the value is used as a key to retrieve the decision function information.

The following set of options are common for all Stream regression event processors:

- **FEATURES_FIELD_NAMES** (string)
- **LABEL_FIELD_NAME** (string)
- **OUTPUT_LABEL** (string)
- **INSTANCE_NAME** - the name of the training instance as described above, the value is used as a key to store and retrieve the decision function information.

- **PREDICTION_HORIZON_MSEC** - The horizon of event prediction in milliseconds. Stream EPs would cache the input ticks to join them with the labels from ticks arrived in PREDICTION_HORIZON_MSEC interval to compose a training sample. Consequently, the predicted value represents the guessed value in PREDICTION_HORIZON_MSEC interval.

Machine Learning event processors

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)
