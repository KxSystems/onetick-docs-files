---
name: PER_TICK_SCRIPT
kind: event_processor
category: Transformer
source: ep_guide/EP/PER_TICK_SCRIPT.htm
---

# PER_TICK_SCRIPT

Table of contents

EP description and params

Declaring and accessing variables

Script Language Features

Control flow

If else statement

While statement

Switch statement

For statement

Comments

_ONCE attribute

Defining functions

Importing other scripts

Primitive types

Non-primitive types

Special Local Variables

Tick Processing

Tick generation and filtering

Return statement

Special functions

Error handling

Access Control

Temporary Directory

Config Variables

Examples

# EP description and params

**Type:** Transformer

**Description:** The PER_TICK_SCRIPT event processor allows you to transform input time series by adding new fields, modifying existing field values, filtering ticks, or generating multiple output ticks. It provides a C-like scripting language with support for control flow, functions, and complex data manipulation. The script is compiled and cached for performance (see the description of the PERF.PER_TICK_SCRIPT.CODE_CACHE_MAX_ENTRIES configuration variable). The PER_TICK_SCRIPT EP is currently supported on Windows and Linux, it also has limited support for Mac, with only "gcc" compiler supported (see the description of the PER_TICK_SCRIPT.DEFAULT_COMPILER and PER_TICK_SCRIPT.TMP_SCRIPT_COMPILATION_DIR configuration variables).

Python class name: PerTickScript

**Input:** A time series of ticks.

**Output:** A modified time series of ticks.

**Parameters**:

- **SCRIPT** (string)

A mandatory parameter containing script code. The script has the syntax described in the sections below.

# Declaring and accessing variables

TYPE NAME = EXPRESSION;

This adds a new field to the tick. All types listed in [Field Type Declarations](_reference/FieldTypeDeclarations.md) are supported. It is also possible to declare "script local" variables by adding the LOCAL:: prefix to the variable name. This will not add fields to the tick descriptor and the variables will be visible only from the script. For local variables supported types are: long, ulong, double, decimal, string, msectime and nsectime. Note that local string variables can store values of arbitrary size, so unlike tick fields, size can not be specified (when size is set for local string variables PER_TICK_SCRIPT logs WARNING message, which can be disabled using COMPATIBILITY.PER_TICK_SCRIPT.ALLOW_LEN_FOR_LOCAL_STR main config variable).

All variables must be declared before accessing them, and variable declarations must be at the beginning of the script. The static storage type is also supported for local variables (see Example 5), which are initialized once, unlike non-static local variables that are initialized on every input tick event.

The following syntax allows you to modify the value of a variable:

VARIABLE_NAME = EXPRESSION;

Where VARIABLE_NAME can be a tick field name, a local variable name (LOCAL::A), or a state variable name (STATE::A). The EXPRESSION is a [Logical Expression](_reference/LogicalExpressions.md). Instead of the "=" operator, "+=", "-=", "*=", and "/=" operators can be also used.

Names used in PER_TICK_SCRIPT must comply with C++ variable naming conventions.
 Note that, some valid OneTick names (for example, field, TICK_SET, and TICK_LIST names), including those that start with a number, are not valid C++ variable names.

Pseudo-fields such as TIMESTAMP, _START_TIME, and _END_TIME also can be used in the expression (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

Both positive and negative history indexes are supported (see Example 11).

Filter EPs (like [TIME_FILTER](TIME_FILTER.md)) also can be used in expressions. Note that all parameters of [Filter EPs](_reference/Filters.md) should be specified as strings by being enclosed in quotes, like TIME_FILTER("START_TIME=093000000","END_TIME=153500000");

Please note that unlike EPs that use [logical expressions](_reference/LogicalExpressions.md) (e.g. [ADD_FIELDS](ADD_FIELDS.md), [UPDATE_FIELDS](ADD_FIELDS.md) ... ), PER_TICK_SCRIPT applies integer arithmetic to division of integers, whereas logical expression treat the division as division of double numbers.

# Script Language Features

## Branching and loops

The following constructions can be used correspondingly for branching operations and loops:

### If else statement

```
if (CONDITIONAL_EXPRESSION) { ...} else if (CONDITIONAL_EXPRESSION) { ...} else { ...}
```

### While statement

```
while (CONDITIONAL_EXPRESSION) { ...}
```

where CONDITIONAL_EXPRESSIONs are expressions of Boolean type (expressions of integer type are implicitly converted to bools) that can be composed of various expressions using the AND (&&) or the OR(||) logical operations. While equality can be checked with both "==" or "=" operators, it is recommended to use "==". The "LIKE" and "ILIKE" operators also can be used in expressions.

### Switch statement

```
switch (EXPRESSION) { case const-expression: { statement(s); break; /* optional */ } case const-expression: { statement(s); break; /* optional */ } ... default: /* optional */ { statement(s); }}
```

Where EXPRESSION should be of integral type.

### For statement

The following two types of for-loops are also supported:

```
for (INITIALIZATION; CONDITIONAL_EXPRESSION; INCREASE) { ...}
```

```
for (TICK_LIST_TICK LOCAL::T : STATE::TICK_LIST_STATE_VAR) { ...}
```

INITIALIZATION and INCREASE are comma-separated lists of assignment statements.

The second construction allows iterating over ticks from [tick list](_reference/StateVariables.md) or [tick set](_reference/StateVariables.md) state variable. TICK_LIST_TICK and TICK_SET_TICKs are special types of user-defined objects representing a tick correspondingly from a tick list or a tick set. TICK_LIST_TICK has member functions (GET_LONG_VALUE, SET_LONG_VALUE, GET_STRING_VALUE, SET_STRING_VALUE, GET_DOUBLE_VALUE, SET_DOUBLE_VALUE, GET_DECIMAL_VALUE, SET_DECIMAL_VALUE, GET_DATETIME_VALUE and SET_DATETIME_VALUE see Examples 3 and 4, below) to access tick fields. It is also possible to copy tick field values from iterated ticks to the current output tick, e.g. LOCAL::OUTPUT_TICK, (for the fields that are present in both ticks) using COPY_TICK function (see Example 7). The same methods are also present for TICK_SET_TICK ( note that key fields of the tick set are read-only). To access original tick field values, the special variable LOCAL::INPUT_TICK can be used, which (like TICK_LIST_TICK) supports theGET_LONG_VALUE, GET_STRING_VALUE, GET_DOUBLE_VALUE and GET_DATETIME_VALUE member functions. All these objects also have GET_TIMESTAMP method to get tick timestamp.

continue and break statements can also be used in the loop bodies.

## Comments

C-style comments are allowed in the script, like: /* comment in PER_TICK_SCRIPT */. Note that if comment contains an otq parameter, then rules for parameter substitution applies to the contents of the comments as well.

## _ONCE attribute

You can use the _ONCE pseudo attribute before a statement or a code block (within curly brackets) to make it run only once (the first time control reaches to the statement). See Example 10.

## Defining functions

It is allowed to define functions in the script and call them from other functions (see Example 6).

The syntax for defining a function is as follows:

```
return_type function_name(arg1_type arg1, arg2_type arg2, .... , argN_type argN) {...}
```

The following restrictions apply to scripts that have functions:

- Scripts containing functions should also contain an entry point function main, that returns long and takes no arguments. The order of function definitions is not important. The value returned by main indicates whether to propagate or filter out the tick.
- Tick fields may be declared (that is, new fields can be added) only in the main function (static/non-static local variable declarations are allowed in all functions and all functions can access/modify tick fields).

## Importing other scripts

The script can import other per tick script queries and call functions from there.

You can use the following syntax to import other script queries (see the examples in PER_TICK_SCRIPT_EXAMPLES.otq):

```
import "otq_file_name::query_name" [as sript_alias];
```

Where script alias is optional and if specified, functions from the imported query are referenced via script_alias, otherwise via query name (see Example 8).

Note that, only queries with per tick script query type can be imported.

## Primitive types

The following primitive types are supported for both local variables and tick fields:

long, ulong, double, string, msectime and nsectime

For tick fields, besides the ones mentioned above, all the types that are listed in [Supported field types](_reference/FieldTypeDeclarations.md) are also acceptable.

For integral types and floating point numbers +, -, *, / operations are supported. Currently, no modulus operator is supported, but there is [MOD](_reference/BuiltIn.md) built-in function for computing remainder.

+ is allowed between strings for concatenation.

Between datetime (msectimetime and nsectimetime) types, only the - operator is allowed. It is also possible to add an integral value to datetime or subtract an integer from it. Any operation between floating point and datetime types are not allowed.

## Non-primitive types

The script can define non-primitive static local variables (see Example 5b), non-static objects are not currently supported. All [User-defined](_reference/StateVariables.md) and [Built-in](_reference/StateVariables.md) types are supported. Currently, the available built-in types are:

- [TICK_SET,TICK_SET_UNORDERED](_reference/StateVariables.md) / [TICK_SET_TICK](_reference/StateVariables.md): Types for tick sets and corresponding ticks. The latter can be used to access and modify fields of a tick from TICK_SET or TICK_SET_UNORDERED
- [TICK_LIST](_reference/StateVariables.md) / [TICK_LIST_TICK](_reference/StateVariables.md): Types for tick list container and corresponding ticks
- [TICK_DEQUE](_reference/StateVariables.md) / [TICK_DEQUE_TICK](_reference/StateVariables.md): Types for tick deque container and corresponding ticks
- [DYNAMIC_TICK](_reference/StateVariables.md): Represents a tick with dynamic schema

For more info on non-primitive types and exposed functions see [User-defined types](_reference/StateVariables.md).

### Special Local Variables

The following special local variables are supported in the script (they are used without being defined):

- **LOCAL::INPUT_TICK**: Can be used to access input tick fields. Values from input tick are read-only. This variable has the following member functions: GET_LONG_VALUE, GET_STRING_VALUE, GET_DOUBLE_VALUE, GET_DECIMAL_VALUE and GET_DATETIME_VALUE.
- **LOCAL::OUTPUT_TICK**: Can be used to access and modify output tick fields. It has the following functions: GET_LONG_VALUE, SET_LONG_VALUE, GET_STRING_VALUE, SET_STRING_VALUE, GET_DOUBLE_VALUE, SET_DOUBLE_VALUE, GET_DECIMAL_VALUE, SET_DECIMAL_VALUE, GET_DATETIME_VALUE and SET_DATETIME_VALUE.
- **LOCAL::INPUT_TICK_DESCRIPTOR_FIELDS**: Can be used to iterate over all fields of an input tick. Tick fields are represented via **TICK_DESCRIPTOR_FIELD** type, it has GET_FIELD_NAME (returning string that contains field name, see Example 9), GET_TYPE and GET_SIZE functions.

# Tick Processing

## Tick generation and filtering

The script can filter or generate ticks. It may return a Boolean value indicating if the tick needs to be propagated (by default, all ticks are propagated), see Example 2. ThePROPAGATE_TICK() function can be used to generate ticks (that is, propagate the current tick). The script can also filter specific fields from the output tick, using the FILTER_FIELDS special function or from the input tick using the FILTER_INPUT_FIELDS function. If present, these functions should be at the beginning of the script/main-function (the first statement). Function parameters are as follows:

FILTER_FIELDS(DROP_FIELDS_FLAG,"FIELD_1","FIELD_2",...)

Where the first argument DROP_FIELDS_FLAG should have an integer value of 0 or 1, where 0 means that the specified fields should be propagated and 1 means that these fields should be dropped. Note that fields that are declared in the script can not be used in the arguments of FILTER_FIELDS.

## Return statement

All script-defined functions except main must return value. The type of return value expression must be the same as functions return type. The value returned from the main function or from a plain script (that is, with no functions) have special meaning and indicate if the current ticks need to be propagated (the values 0 / false mean that the tick needs to be skipped and for 1 / true the tick is propagated forward).

## Special functions

Beside [built-in](_reference/BuiltIn.md) functions (which can be called from different EPs) there are some functions that are PER_TICK_SCRIPT specific. Functions in the following table can only be called from the PER_TICK_SCRIPT EP.

| PER_TICK_SCRIPT special functions |
|---|
| **COPY_TICK**(tick object) | | For the fields from the given tick object that are also present in the current tick, copies the values into the current tick. |
| **FILTER_FIELDS**(int DROP_FIELDS_FLAG,string FIELD1,string FIELD2,...)
**FILTER_INPUT_FIELDS**(int DROP_FIELDS_FLAG,string FIELD1,string FIELD2,...) | | These functions can be used to filter fields from the output and input ticks correspondingly. DROP_FIELDS_FLAG should have an integer value of 0 or 1. If DROP_FIELDS_FLAG is 0, the specified fields are propagated and 1 means that these fields are dropped. |
| **PROPAGATE_TICK**() | | Propagates current tick to destination EPs. By default, after script execution, tick is propagated to the next EPs (if script returns false, the current tick is skipped and is not propagated further). If tick needs to be propagated before script exits, then PROPAGATE_TICK function can be called to propagate tick with current field values. |
| **THROW_EXCEPTION**(string message) | | Throws exception with the given message. |

## Error handling

The script can throw an exception by calling the THROW_EXCEPTION(*message*) function. This function takes one argument (a string) that defines the error message to be thrown.

# Access Control

By default, all users are allowed to use this event processor. If PER_TICK_SCRIPT is present in the access control event processor list, only the specified roles can use this event processor.

# Temporary directory

On Linux, PER_TICK_SCRIPT EP needs a temporary directory with write and execute permissions (default is /tmp directory). You can specify a custom temporary directory via the TCC_TMP_PATH environment variable.

# Config Variables

Here is the list of config variables that are related to PER_TICK_SCRIPT EP (see config_variables.html).

- PER_TICK_SCRIPT.DEFAULT_COMPILER - Specifies the compiler that is used to compile internally generated C code. Supported compilers are "clang" and "tcc" (additionally, it is possible to specify "gcc" and "vs" compilers, if they are present in the PATH env var). Default compiler is tcc (see config_variables.html).
- PER_TICK_SCRIPT.TMP_SCRIPT_COMPILATION_DIR - Specifies directory to store temporary files when compiling per tick script code, not needed for default compiler (i.e. "tcc").
- PERF.PER_TICK_SCRIPT.CODE_CACHE_MAX_ENTRIES - Maximum number of entries for PER_TICK_SCRIPT's global code cache.

# Examples

1. The following script adds a new field with the name "EVEN_SUM_1_TO_10" and accumulates the values in it using a for-loop counter:

```
long LOCAL::X = 0;long EVEN_SUM_1_TO_10 = 0; /* Add a new field */for ( LOCAL::X=0; LOCAL::X <= 10; LOCAL::X+=2){ /*Accumulate values*/ EVEN_SUM_1_TO_10 += LOCAL::X;}
```

2. Tick insertion/filtering.

 1. The following one-line script skips ticks which size is not 100:

```
/*Return true for ticks, which SIZE is 100*/return SIZE==100;
```

 2. The following one-line script filters out all input ticks:

```
/* Drop all ticks */return false;
```

 3. Propagate only ticks with size 100:

```
long main(){ if (SIZE == 100) { PROPAGATE_TICK(); } return false;}
```

 4. Modify a field and propagate tick (totally 3 ticks will be produced per input tick).

```
SIZE = 1000;PROPAGATE_TICK();SIZE = 2000;PROPAGATE_TICK();/*Restore original values from input tick*/COPY_TICK(LOCAL::INPUT_TICK);/* Optional, has the same effect as no return statement at all*/return true;
```

3. The following script adds a new "TOTAL_VOLUME" field and stores the sum of the volumes for all the ticks from the TATE::list [tick list](_reference/StateVariables.md) in it. It is assumed that the STATE::list state variable is declared by the [DECLARE_STATE_VARIABLES](DECLARE_STATE_VARIABLES.md) EP and is visible to the PER_TICK_SCRIP EP:

```
double TOTAL_VOLUME = 0.0;for (TICK_LIST_TICK LOCAL::t : STATE::list) { /* add current VOLUME */ TOTAL_VOLUME += LOCAL::t.GET_LONG_VALUE("SIZE") * LOCAL::t.GET_DOUBLE_VALUE("PRICE");}
```

4. The following script increases the price and size field values twice for the ticks found in the STATE::list [tick list](_reference/StateVariables.md):

```
long LOCAL::CURRENT_SIZE = 0;double LOCAL::CURRENT_PRICE = 0.0;for (TICK_LIST_TICK LOCAL::t : STATE::list) { LOCAL::CURRENT_SIZE = LOCAL::t.GET_LONG_VALUE("SIZE"); LOCAL::CURRENT_PRICE = LOCAL::t.GET_DOUBLE_VALUE("PRICE"); LOCAL::CURRENT_SIZE *= 2; LOCAL::CURRENT_PRICE *= 2; LOCAL::t.SET_LONG_VALUE("SIZE", LOCAL::CURRENT_SIZE); LOCAL::t.SET_DOUBLE_VALUE("PRICE", LOCAL::CURRENT_PRICE);}
```

5. Using static local variables:

 1. Primitive types

```
static double LOCAL::VOLUME = 0.0;double CURRENT_VOL = 0.0;LOCAL::VOLUME += PRICE * SIZE;CURRENT_VOL = LOCAL::VOLUME;
```

 2. Local variable with non primitive type

```
static TICK_LIST LOCAL::list;static TICK_SET LOCAL::S("LATEST_TICK", "SIZE,PRICE");static TICK_SET_UNORDERED LOCAL::SU("LATEST_TICK", 100, "SIZE");long LIST_SIZE = LOCAL::list.GET_SIZE();/* Add input tick to the list */LOCAL::list.PUSH_BACK(LOCAL::INPUT_TICK);/* Insert tick into the set */LOCAL::S.INSERT(LOCAL::OUTPUT_TICK);
```

6. Defining a function in a script:

```
string concat_strings(string s1, string s2){ return s1 + s2;}long main(){ string S = concat_strings("ABC","CBA");}
```

7. Using the COPY_TICK function:

```
for (TICK_LIST_TICK LOCAL::t1 : STATE::tl) { COPY_TICK(LOCAL::t1); PROPAGATE_TICK();}
```

8. Importing script queries:

 1.

```
/* Without alias use */import "helper_queries.otq::imported_functions";long main(){ long L = imported_functions.add_longs(1, 123);}
```

 2.

```
/* With alias use */import "THIS::imported_functions" as f;long main(){ long L = f.add_longs(1, 123);}
```

9. Using the LOCAL::INPUT_TICK_DESCRIPTOR_FIELDS special local variable:

```
string LOCAL::field_name = "";long LOCAL::field_value = 0;for (TICK_DESCRIPTOR_FIELD LOCAL::f : LOCAL::INPUT_TICK_DESCRIPTOR_FIELDS) { LOCAL::field_name = LOCAL::f.GET_FIELD_NAME(); if (REGEX_MATCH(LOCAL::field_name,".*SIZE.*") != 0.0) { LOCAL::field_value = LOCAL::OUTPUT_TICK.GET_LONG_VALUE(LOCAL::field_name); LOCAL::OUTPUT_TICK.SET_LONG_VALUE(LOCAL::field_name, LOCAL::field_value + 1); }}
```

10. Adding fields to DYNAMIC_TICK using _ONCE pseudo-attribute:

```
long main (){	static DYNAMIC_TICK LOCAL::t;	_ONCE	{			LOCAL::t.ADD_FIELD("EXCH","string[4]","XY");			LOCAL::t.ADD_FIELD("SIZE","long",100);			LOCAL::t.ADD_FIELD("PRICE","double",1.123);	}	LOCAL::t.SET_LONG_VALUE("SIZE", LOCAL::t.GET_LONG_VALUE("SIZE") + 1);	STATE::list.PUSH_BACK(LOCAL::t);}
```

11. Access fields of previous and succeeding ticks:

```
long main (){	long PREV_SIZE = SIZE[-1];	long NEXT_SIZE = SIZE[1];}
```

See the PER_TICK_SCRIPT examples in PER_TICK_SCRIPT_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
