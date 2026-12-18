---
name: CODE
kind: event_processor
category: Other
source: ep_guide/EP/CODE.htm
---

# CODE

**Type:** Other

**Description:** Allows for writing a UDF (refer to the OneTick developer's guide for details) code directly in a query graph as a parameter to this EP, automating further work of getting it compiled (whenever applicable), loaded and the respective instance of CODE EP behaving as if that UDF was used in place of it. This EP does not pay any performance penalty with respect to real UDFs and built-in EPs, except for compilation, which is part of the execution and occurs once only for each new piece of code.

**Access control**

In order to use this event processor, access control must be setup (refer to the OneTick Installation and Administration Guide). For each role, one can specify a comma-separated list of languages that can be used by that role (e.g., <allow role="developers" languages="C++,Perl"/>). By omitting the "languages" parameter, all languages are allowed. If a user has several roles and at least one of them omits the "languages" parameter or allows the required language, then access control is passed. One can also specify comma-separated list of "languages", that can be used, in the event processor level (not only role level). This means that "languages" listed in the event processor level are allowed for all users (whose roles aren't mentioned under the section for this event processor, or user does not have any role in the access control file). Role level permissions override event processor level permissions for the users whose roles are mentioned in access control for this ep.

**C++ and Java setup**

Source code in these languages is compiled using makefiles. Users may have their own or may use default makefiles provided in the OneTick distribution under one_market_data/one_tick/src/code_ep_makefiles. It has platform-specific makefiles for C++ language at ./cpp/Makefile_CODE.nt and ./cpp/Makefile_CODE.unix for Windows and Unix-likes respectively, as well as a portable makefile for Java at ./java/Makefile_CODE_java.nt. DYNAMIC_CPP_CODE_MAKEFILE for C++ and DYNAMIC_JAVA_CODE_MAKEFILE for Java serve the purpose of overriding paths to makefiles in the OneTick main configuration file.

The maker executable name is subject to be controlled via the configuration variable MAKE_COMMAND, the default being nmake on Windows and make on Unix. The maker executable is invoked with the following parameters set (using name=value syntax, usual for make):

- **ONE_TICK_INSTALL_DIR**

The path to the OneTick installation directory.

- **STORE_DIR**

The path to the source file directory within the repository.

- **CODE_NAME**

The real name of the source file, without an extension. In fact, this is <CODE_NAME>_<SIGNATURE>.

Users may not only write their own makefiles, but may also alternate the underlying build-system providing their own makers and input files to them. In any case, invocation of a makefile has to either result in the corresponding library or an error log file with compilation errors present at the expected path (within DYNAMIC_CPP_CODE_DIR and DYNAMIC_JAVA_CODE_DIR).

**Perl setup**

DYNAMIC_PERL_CODE_DIR, together with the usual environment variables used for real Perl UDFs (see the Perl API documentation for details), are sufficient.

**Python setup**

DYNAMIC_PYTHON_CODE_DIR, together with the usual environment variables used for real Python UDFs (see the Python API documentation for details), are sufficient. Also, the UDF_PY_DIR ONE_TICK_CONFIG parameter should contain the path to the Python library repository (as DYNAMIC_PYTHON_CODE_DIR does).

**Summary of ONE_TICK_CONFIG parameters:**

- **SHOW_DEV_ONLY_EP**

Switches CODE EP appearance among the list of available EPs.

- **DYNAMIC_CPP_CODE_MAKEFILE**

The path to an alternative maker file for C++.

- **DYNAMIC_CPP_CODE_DIR**

The path to the C++ library repository.

- **DYNAMIC_JAVA_CODE_MAKEFILE**

The path to an alternative maker file for Java.

- **DYNAMIC_JAVA_CODE_DIR**

The path to the Java library repository.

- **DYNAMIC_PERL_CODE_DIR**

The path to the Perl library repository.

- **DYNAMIC_PYTHON_CODE_DIR**

The path to the Python library repository.

- **MAKE_COMMAND**

The path to an alternative maker.

Python class name: CodeEp

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **LANGUAGE** (enum)

UDF language. Possible choices are C++, JAVA, PERL and Python.
 Default: C++

- **UDF_TYPE** (enum)

UDF type. Possible types are GENERIC, FILTER and AGGREGATION.
 Default: GENERIC

- **CODE_ENTRY_METHOD** (enum)

Two possible values, ONLY_EVENT_HANDLER and FULL_UDF, indicate the user's intention of either providing a body for the main event handler method only (process_event for generic and aggregation type UDFs and tick_matches for filter type UDFs) or the whole UDF code, respectively. The latter case is applicable to more complex UDFs, when default implementations are not appropriate for other methods as well.
 Default: ONLY_EVENT_HANDLER

- **CODE** (string)

UDF code. In GUI mode, this parameter can be set only after the above three parameters are chosen, which allows for opening a convenient code editor with language-driven syntax highlighting an appropriate code template suggestion based on the values of UDF_TYPE and CODE_ENTRY_METHOD parameters. Note: Beware of placeholders <CODE_NAME> and <SIGNATURE> in templates -- these should not be modified by users (see below).

- **CODE_NAME** (string)

The UDF name, used similar to the real UDF name (see below for details).

- **CODE_PARAMETERS** (string)

A comma-separated list of name=value pairs that are passed as parameters directly to the generated UDF.

- **SUPPORTS_MULTIPLE_SOURCES** (Boolean)

Should be set to true when the compiled UDF is supposed to support multiple sources.
 Default: false

- **REMOVE_GEN_CODE_WHEN_DONE** (Boolean)

Normally, when compilation of a piece of code fails, all intermediate files (language- and platform-specific source and object files, log files, etc.) are removed to avoid garbage accumulation. A false value of this parameter prevents those files from being removed if needed for some reason.
 Default: true

- **MACRO_PREFIX** (char)

If the value of this parameter is set, the CODE field is checked for the presence of macros, which are expected to begin with the character represented by this value.
 Default: empty

**Storage**

All intermediate files (language- and platform-specific source and object files, log files, etc.) and final libraries produced during execution of graphs containing instances of CODE EP are centralized in a single repository for a given programming language. Repositories have different structures depending on UDF language and platform. Paths to the repositories are specified in the main configuration file and are per UDF language: DYNAMIC_CPP_CODE_DIR, DYNAMIC_JAVA_CODE_DIR, DYNAMIC_PERL_CODE_DIR and DYNAMIC_PYTHON_CODE_DIR for C++, Java, Perl and Python languages, respectively. Before manual clean up, please make sure that no one tick process is accessing these repositories.

All files for a particular piece of code are formed by appending a signature to the value of the CODE_NAME parameter. A signature is generated internally for each piece of code to efficiently differentiate between different UDFs with the same name as well as different versions of the same UDF, to avoid clashes and multiple compilations of the same piece of code. Placeholders <CODE_NAME> and <SIGNATURE>, used in code templates opened in the GUI for user convenience, are treated internally and should not in any way be modified by users.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Write.UDF, write, graph query, UDF, function, user defined
