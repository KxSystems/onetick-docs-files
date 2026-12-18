---
name: ML_PREDICT_PYTHON
kind: event_processor
category: Other
source: ep_guide/EP/ML_PREDICT_PYTHON.htm
---

# ML_PREDICT_PYTHON

﻿

**Type:** Other

**Description:** This EP loads a prediction model from a file using one of the following serialization methods:

- Joblib
- Pickle
- Tensorflow SavedModel format
- Tensorflow HDF5 format

The DATA_FILE_PATH parameter in the OneTick configuration file specifies the set of directories where ML_PREDICT_PYTHON looks for the model file.

Under certain circumstances, namely, when running on a tick server with the TICK_SERVER_DATA_CACHE_DIR OneTick configuration variable is set to a local directory, ML_PREDICT_PYTHON EP attempts to fetch the file from the client host, in case if the file is not found locally.

Fetched files are cached in the directory, pointed by TICK_SERVER_DATA_CACHE_DIR variable.

Note that the client might itself be a tick server, too (proxy server), which, after a failed attempt to find the file locally on its own host, tries to delegate the request to its client, and so on until the file is found. If the file is not found, an exception is thrown.

Each client in such a chain uses its own DATA_FILE_PATH configuration variable to look for files specified by relative paths. Note that, if the model is serialized using the Tensorflow SavedModel format, the lookup is performed locally.

The loaded model is then used to predict outcomes on the specified fields of the tick. If the fields that need to be used in prediction have nan values, then the VALID_DATA flag is set to 0 and the prediction is not calculated.

To run this EP, the following criteria must be met:

- See compatibility_matrix.html for information about supported versions of Python. Please refer to the Setup section of Python API page in OneTick documentation to learn about how to setup a specific Python version.
- The main configuration file must include the following line: LOAD_PREDICT_EPS=TRUE

**Input:** A time series of ticks

**Output:** A time series of ticks, with VALID_DATA flag and PREDICTION_1, PREDICTION_2, PREDICTION_3, ..., PREDICTION_<N> added, where N depends on the dimensions of the output of the prediction model. For example, if the output of the model is a 2x3 matrix, N will be 6.

**Parameters:**

- **MODEL_PATH** - Path to Saved Model.
- **FIELD_LIST** - The list of tick fields to input into the model.

**Example**:

In this example, ML_PREDICT_PYTHON loads the prediction model from saved_model.joblib file, and passes the values of specified fields to the prediction model:

ML_PREDICT_PYTHON(MODEL_PATH="saved_model.joblib",FIELD_LIST="SIZE,PRICE")

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: language, external, tools
