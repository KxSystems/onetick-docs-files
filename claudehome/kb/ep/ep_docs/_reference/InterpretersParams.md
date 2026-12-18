---
name: InterpretersParams
kind: reference
category: Guide
source: ep_guide/EP/InterpretersParams.htm
---

# InterpretersParams

- **<Language_name>_INITIALIZER** (string)

An expression in the external language that is executed only once at the beginning.

- **INPUT** (string)

Specifies the mapping between tick values and language objects. It must be in the following format:

[matrix] var1=field1, [matrix] var2=field2, …; [matrix] varn=fieldn

(white spaces are acceptable). Objects in the language interpreter workspace will be created and initialized with the tick values of corresponding fields (special value of field*i* TIMESTAMP can also be used; in that case the timestamp of the tick expressed as number of milliseconds since 1970/01/01 GMT will be passed). If the *matrix* keyword is specified for var*i*, then field*i* is expected to be a wildcard (where % matches any number of symbols and _ matches exactly one symbol, and a backslash can be used to escape those symbols in the wildcard string). In this case for each aggregation bucket a matrix will be created where columns correspond to tick fields matching the specified wildcard (column names will be set to field names) and rows correspond to ticks. If IS_RUNNING_AGGR is true and <Language_name>_ENTERING_TICK_HANDLER or <Language_name>_LEAVING_TICK_HANDLER is specified, then language objects will represent arrays containing the values for the current bucket. Otherwise, they contain a single value from the current tick (entering or leaving).

- **OUTPUT** (string)

Specifies the mapping between language objects and tick values. It must be in the following format:

[type1] {field1,field1[k1]} = var1, [type2] {field2,field2[k2]} = var2, …; [typen] {fieldn,fieldn[kn]} = varn

(white spaces are acceptable). There are scalar types and matrix types, and dimensions can be specified only for scalar types.

 - **Scalar types:** Two types are supported: double and string[<size>], which, if omitted, will default to double. If no dimension is specified for field*i* then var*i* is expected to be a vector; otherwise, var*i* is expected to be a matrix with at least k*i* columns. In the latter case, output ticks will have fields field*i*_0, field*i*_1, …, field*i*_(k*i*-1). Each field will receive the corresponding column of the matrix. The output tick count equals the size of the biggest vector (matrix columns are also vectors). If all vectors are empty, no tick is outputted. Vectors don’t have to be the same size; when the end of an array is reached the value of the corresponding field will not be set in forthcoming ticks. The special value of field*i* called TIMESTAMP can also be used to define the timestamp of the output tick expressed as number of milliseconds since 1970/01/01 GMT.
 - **Matrix types:** They should be in the matrix or matrix(subtype) format; subtype can be double or string[<size>], and in the first case it is defaulted to double. var*i* is expected to be a matrix. In this case, M * N ticks will be output where M is the number of rows in matrix var*i* and N is the corresponding number of columns. Each tick will represent one matrix cell with three fields: field*i*_ROW, field*i*_COLUMN and field*i*_VALUE. Row and column names will be fetched from the matrix if available -- otherwise, they will be simply set to row/column number.

- **<Language_name>_CALCULATOR** (string)

An expression in the external language. It is executed before the output ticks are propagated.

- **<Language_name>_ENTERING_EVENT_HANDLER** (string)

An expression in the external language. For running aggregations, it is executed when a new tick enters the current window.
 For non-running aggregations, it is ignored.

- **<Language_name>_LEAVING_EVENT_HANDLER** (string)

An expression in the external language. For sliding window aggregations, it is executed when a tick leaves the current window.
 For non-sliding window aggregations, it is ignored.

- **ONE_TICK_PER_RESULT** (Boolean)

If the result for any one bucket is going to be represented by zero or more than one ticks, the value of this parameter should be set to false.

- **MACRO_PREFIX** (char)

If the value of this parameter is set, <Language_name>_INITIALIZER, <Language_name>_CALCULATOR , <Language_name>_ENTERING_EVENT_HANDLER , and <Language_name>_LEAVING_EVENT_HANDLER fields are checked for the presence of macros, which are expected to begin with the character represented by this value.
 Default value: $

[External language interpreters](Interpreters.md)

[Catalog of built-in event processors](EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](BuiltIn.md)
