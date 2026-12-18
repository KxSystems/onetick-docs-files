---
name: NumPy
kind: reference
category: Other
source: ep_guide/EP/NumPy.htm
---

# NumPy

﻿

**Type:** Other

**Description:** The EP provides a built-in interface to process tick data stream through Python scripts. It is optimized to work with multi-dimensional OneTick Matrices (see matrices.html) that are being converted into Numeric Python arrays. Unlike generic Python UDEP interfaces that are designed to work mainly with flat ticks, the NUMPY EP, instead of passing the entire tick object to Python, requires users to select specific fields as INPUT variables to convert and send into Python. Similarly, the evaluated results are sent back from Python by the means of OUTPUT variables as described in this document.

To enhance the performance, input fields are assumed to contain batches of values represented as OneTick Matrices and the entire buffer is efficiently converted into a NumPy array before sending it to Python. The EP always creates Matrix objects for output variables. The OUTPUT variables (which are numeric Python arrays) are also optimized. The general use case is to put the [CREATE_MATRIX_FROM_TICKS](../CREATE_MATRIX_FROM_TICKS.md) EP (which converts the series of input ticks into a single tick with many Matrix fields) on the top of NUMPY event processor.

The process is costly if INPUT and OUTPUT are not matrices, in which case generic Python UDEP interfaces should be used.

To run this EP, the following criteria must be met:

- The NumPy Python package must be installed.
- Python 2.6 or higher must be installed. Please refer to the Setup section of Python API page in OneTick documentation to learn about how to setup a specific Python version.
- The main configuration file must include the following line: LOAD_NUMPY_UDEP=true

**Compatibility:** The following table shows the systems where NUMPY EP is currently supported.

| | Win32 | Win64 | Linux32 | Linux64 | Darwin64 | Solaris-gcc32-pc | Solaris-gcc64-pc | Solaris-forte32-pc | Solaris-forte64-pc | Solaris-gcc32-sparc | Solaris-gcc64-sparc | Solaris-forte32-sparc | Solaris-forte64-sparc | Mingw-32 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| NUMPY EP | + | + | | + | | | | | | | | | | |

**Input:** A time series of ticks

**Output:** A time series of ticks

**Parameters:** The EP supports the following set of parameters to specify the input and output variables as well as Python scripts to perform evaluations over the input data. Any valid Python expressions can be used as evaluation parameter values.

- **NUMPY_INPUT** - specifies the list of variables mapped to tick fields which are transferred into Python. It has the following syntax:

numpy_var1=field1, numpy_var2=field2, ..., numpy_varn=fieldn

 All input variables are created as instances of multi-dimensional NumPy arrays. The number of dimensions is taken from the input field properties. Note that atomic fields are converted into 1x1 NumPy arrays.
- **NUMPY_OUTPUT** - specifies the list of output tick fields mapped to variables which are returned from Python. It has the following syntax:

type1 field1[k1]=numpy_var1, type2 field2[k2]=numpy_var2, ..., typen fieldn[kn]=numpy_varn

where typei must be one of the following types: int32, int64, double, float or string[size], and both the language variable and output fields must have equal dimensions (k1, k2, ..., kn). By default, dimensions are equal to 1, which means that all outgoing variables from the language are one sized arrays (1xN matrices).

- **NUMPY_INITIALIZER** - the evaluation script which is executed only once per input time series. It is designed to initialize the local state of the Python evaluation object, including the initial values of input and output variables as well as other local variables.
- **NUMPY_CALCULATOR** - the evaluation script which is executed per each input tick event. Upon each event, the EP reads the input fields, converts them into NumPy variables, passes to Python and invokes the NUMPY_CALCULATOR script. Once script is finished, the specified output variables are read from the Python, converted into OneTick Matrices and the output tick is propagated further.
- The scripts of NUMPY_INITIALIZER and NUMPY_CALCULATOR evaluators are wrapped as two separate method in an automatically generated Python class and can access common variables by **self** prefix. Similarly, the INPUT and OUTPUT variables are wrapped as class members and the **self** prefix should be used to access them from the evaluators.
- **NUMPY_HELPER**- may contain Python functions and classes to be used from the evaluation scripts. Default is empty.
- The option is not supported in Python versions below 3.1, since older versions do not support nested classes/function access.

**Isolation and concurrency**

To achieve interface and concurrency support between different queries using NUMPY event processors, unique Python classes are automatically generated on the top of the specified scripts. In the same way, in order to isolate the data between different time series feeding the same event processor unique instances of generated classes are created per each time series.

To avoid ambiguity, there should be no methods named set/get_<variable_name>() in NUMPY_HELPER, because these names are reserved to set and get input and output variables.

**Examples:** See the examples in numpy_demo_script.otq and numpy_matrix.otq.

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)

Tags: language, external, outside vendor, tools, programming
