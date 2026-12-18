---
name: COMMAND_EXECUTE
kind: event_processor
category: Other
source: ep_guide/EP/COMMAND_EXECUTE.htm
---

# COMMAND_EXECUTE

**Type:** Other

**Description:** Executes a command and processes its standard output and standard error streams.

Converts each delimiter-separated line of the standard output into a tick. If the first line of the standard output begins with #, the fields of this line are considered field names for the generated ticks. Otherwise, field names are named COLUMN1, COLUMN2, etc. A field name can be preceded by *long*, *double,* or *string[<size>]*, stating that the field has a long integer, a double precision floating number, or a string of certain length, respectively. Each row of the standard output must contain the same number of columns.

Converts each row of the standard error stream of the executed command into a warning with omd::SymbolError::EXECUTED_COMMAND_STDERR code. If executed command finishes with 0 exit status an info message with omd::SymbolError::EXECUTED_COMMAND_DONE code is returned; otherwise, a warning message with omd::SymbolError::EXECUTED_COMMAND_ERROR code is returned. All info/warning messages are sent through omd::EventProcessor::OutputCallback::process_error callback.

Python class name: CommandExecute

**Input:** None

**Output:** A time series of ticks

**Parameters:**

- **COMMAND** (string)

The name of the executable.

- **COMMAND_ARGS** (string)

A space-separated list of arguments that may have the executable specified in **COMMAND**.

- **ENV** (string)

A comma-separated list of <name> = <value> pairs. Sets the process environment that will be created for the command. If this parameter is not specified, the environment of the parent process — in other words, the process that runs the query (tick_server, am_server) — will be used instead. If it is specified, new variables will be added to the existing ones. If conflicting with existing ones, environment variable values specified here have precedence.

- **TIMEOUT** (double)

A nonnegative real number (time in seconds) that shows how long the EP will wait for data from standard output and standard error streams of the spawned process. If there is no data from both these streams during the specified time, the spawned process will be terminated (by SIGTERM signal in case of UNIX-like systems) and a warning with omd::SymbolError::EXECUTED_COMMAND_TIMEOUT code will be returned, alerting that there was no data during the last <timeout> seconds and the spawned process was terminated. To disable this restriction (i.e., wait for data until the process is running), 0 should be specified.
 Default: 3.0

- **TIME_ASSIGNMENT** (enum)

The possible values _START_TIME and _END_TIME cause produced ticks to have their timestamp set to the start time and end time of the query, respectively. For a CEP, only _START_TIME is allowed, and in that case each tick will have the heartbeat timestamp when it is received.
 Default: _END_TIME

- **FIELD_DELIMITERS** (string)

A list of delimiters in quotes or in apostrophe-quotes (for instance "=, :" equal sign, comma, space, colon or '.@;' dot, at and semicolon). They are used to tokenize each line of arriving data (STDOUT of child process). For the tab character '\t' should be specified. Quote and apostrophe-quote cannot be used as a field delimiter.
 Default: <empty>: entire line is considered as a single field

- **WORKING_DIRECTORY** (string)

This is not a parameter of the EP, but a symbol parameter. It specifies the directory path, where the command will be executed. It can be given by an absolute value or relative to the current working directory of the parent process.

- **LINE_DELIMITERS** (string)

A list of delimiters surrounded by double or single quotes (for instance "=, :" means *equal sign, comma, space, and colon* ; '.@;' means *dot, at*, and *semicolon* ). These characters, as well as '\n', are used to tokenize arriving data (STDOUT of child process) into lines. For the tab character, '\t' should be specified. Single and double quotes cannot be used as line delimiters.
 Default: <empty>, but '\n' is treated as a line delimiter and cannot be canceled.

- **PROCESS_LINE_WITH_COLUMN_NAMES** (Boolean)

If set to true, the first line of the arriving data, if possible, will be treated as a description of data in next lines. The format of column lines description is the same as in [CSV_FILE_LISTING](CSV_FILE_LISTING.md) and [CSV_FILE_QUERY](CSV_FILE_QUERY.md) EPs.
 Default: true

- **KEEP_LINE_DELIMITERS** (Boolean)

If set to true, the line delimiter of each line will be appended to the last field of that line.
 Default: false

- **FLUSH_AFTER_EACH_TICK** (Boolean)

If this flag is set in the historical query mode, then after propagation of each tick or error message the EP flushes the client-server connection socket; otherwise, the ticks and error messages are buffered on server-side and are sent to the client when the buffer is full or the query is ended. This flag has no effect in CEP mode, in which the server-side buffering is disabled.
 Default: false

**Access control:** The event processor cannot be used by default. To enable it, access control should be used. If the COMMAND_EXECUTE is present in the list of event processors in the access control file, then the specified roles can use the EP. Additionally, you can specify allowed directories for executable files for each role using the COMMAND_PATH parameter. If a directory is allowed, all of its subdirectories are allowed, too. Omitting this parameter means that all executables from all directories are allowed. A user with several roles has access to executables of a directory, if the directory is allowed for at least one of her roles.

Directories are specified using any separator symbol (colon is the default). Here is an example of how to specify the role level permissions:

<allow role="developers" command_path="/home/developer/bin;/usr/bin" path_separator=";"/>

**Examples:**

See the COMMAND_EXECUTE examples in command_execute_examples.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
