---
name: CSV_FILE_QUERY
kind: event_processor
category: Other
source: ep_guide/EP/CSV_FILE_QUERY.htm
---

# CSV_FILE_QUERY

**Type:** Other

**Description:** Converts each line of a *delimiter*-separated ASCII file into a tick, and queries the result against a list of symbols. Each row of the file must contain the same number of columns. The first line of the file must begin with #. Fields on this line are considered to be field names for generated ticks. A field name can be preceded by type name, for supported type names see **[here](_reference/FieldTypeDeclarations.md)**. The only exception is the matrix type declaration which for this EP should have the following format: matrix(<subtype>:<num_dimensions>). White spaces within matrix type declaration are not allowed. Column descriptions are separated by comma or white space. When a white space character (i.e., space or tab) is chosen as a delimiter, a continuous sequence of white space characters is considered a single delimiter.

The string/varstring field SYMBOL_NAME must always be present among fields for values of one of the columns to be interpreted as symbol names.

The CSV_FILE_QUERY will run on the computer to which the queried symbols belong, which is determined by the database of the queried symbols. Use of LOCAL:: for symbol names will trigger local operation.

Python class name: CsvFileQuery

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **FILE** (string)

The path to a comma-separated or white space-separated ASCII file. The parameter CSV_FILE_PATH in the OneTick configuration file specifies the set of directories where CSV_FILE_QUERY looks for the file if the value of this parameter is a relative path to this file. When this function is invoked on a remote server, the value of this parameter must name a file on the remote file system, and CSV_FILE_PATH specified in the configuration file of the remote server will be used.

Under certain circumstances, namely, when run on a tick server with TICK_SERVER_CSV_CACHE_DIR OneTick configuration variable pointing to some local directory, CSV_FILE_QUERY EP will make an attempt to fetch the file from the client host, in case if the file is not found locally. Fetched files are cached in the directory, pointed by TICK_SERVER_CSV_CACHE_DIR variable. In case if the file is fetched from the client, FILE_READ_INTERVAL and ALLOW_FILE_OVERWRITE parameters are not expected to be specified. Note, that the client might itself be a tick server, too (proxy server), which, after a failed attempt to find the file locally on its own host, will then try to delegate the request to its client, and so on until the file is found somewhere or not found at all, resulting in an exception. Each client in such a chain will use its own CSV_FILE_PATH configuration variable to look for files specified by relative paths.

Compressed/archive files are also supported, such as gzip, zip and other file types for which custom compression module is specified in the OneTick configuration file (for example: EXTRA_COMPRESSION_MODULES=OMD_LIBARCHIVE for reading tar files).

URLs (like: http://csvfiles.com/data.csv) are also supported in this parameter. For compressed/archive files specified via URL only gzip format is supported currently.

Files stored in Amazon S3 (s3://), Azure Blob Storage (azblob://), and Google Cloud Storage (gsc://) are also supported.

- **SYMBOLOGY** (string)

SYMBOLOGY of symbol names (values of SYMBOL_NAME field) of the csv file. If specified, in order to find correct time series in the file for query symbol the EP will first find synonym[s] of this symbols in the specified symbology using reference database. Then it will find the history of this new symbol for the query interval and finally will query the csv file using the symbol names from history.

- **DISCARD_TIMESTAMP_COLUMN** (Boolean)

Switches propagation of the column named TIMESTAMP as a tick field, if one exists. If TIME_ASSIGNMENT parameter is set to a field name, this option applies to that field, rather than to TIMESTAMP field.
 Default value: false.

- **TIME_ASSIGNMENT**

Possible values are _START_TIME, _END_TIME and <field name>. In case of _START_TIME and_END_TIME, the timestamps of the ticks are set to the start and end time of the query respectively. If it's set to a field name, the timestamps of the ticks are extracted from that field. Possible types for timestamp fields are long, ulong, msectime, nsectime, double, decimal, string and varstring. For string and varstring types, both YYYYMMDDhhmmss[.qqqqqq] and an offset in milliseconds from 19700101 00:00:00 GMT are supported. The timezone of the field is always assumed to be GMT. Only the lines with timestamp represented by this field being greater than or equal to the start time of the query and less than the end time of the query will be propagated to the output of this EP. If TIME_ASSIGNMENT parameter is not set to a field name, but TIMESTAMP column exists, it'll be used as timestamp field. **Note that when timestamp field is used, the CSV file needs to be sorted by that field in ascending order.**
 Default value: _END_TIME.

- **FILE_READ_INTERVAL** (real)

A nonnegative real number (time in seconds) which, if not 0, allows reading the file continuously. Once in every specified duration of time the EP would check whether the file has been updated and then propagate new added ticks. (The file can be updated only by adding new lines starting at the end of the file. Even if the file was overwritten, its previous content wouldn't be changed). To make this option work, the "continuous query" flag should be switched on. Also, the last character of the file should be a newline (CRLF, CR or LF), otherwise characters after the last newline would be interpreted as a partial line and wouldn't be processed. Default value: 0 (for non-continuous reading).

- **ALLOW_FILE_OVERWRITE** (Boolean)

If set to true, overwriting or replacing the file during the query is allowed. As a result, the EP works a bit slower because it has to reopen the file after every file read interval. If ALLOW_FILE_OVERWRITE is set to false, the file is expected to be only appended to.

Notice that editors replace the file when it is saved. When using an editor to make changes to the file, ALLOW_FILE_OVERWRITE must be set to true.

Default value: false.

- **FIELD_DELIMITERS** (string)

A list of characters enclosed in single or double quotes (for instance "=, :" equal sign, comma, space, colon or '.@;' dot, at and semicolon). These characters are used to tokenize each line of the .csv file. For a tab character *\t* should be specified. The same character cannot be marked both as quote char and as field delimiter.
 Default value: ", " (comma, space)

- **QUOTE_CHARS** (string)

A list of characters enclosed in single or double quotes that are used to mark quotation in the input .csv file[s] (for instance, " " ' " double quotes and single quote or '|:/' vertical bar, colon and slash). A piece of text in the .cvs file enclosed between the same quote chars does not get tokenized no matter whether it contains field delimiters or not. The same character cannot be marked both as quote char and as field delimiter, besides that space characters cannot be used as quotes so they are ignored when specified.
 Use "" in order for QUOTE_CHARS to be empty.
 Default value: " " ' " (double quotes, single quote)

- **FILE_CONTENTS** (string)

If not empty, the EP treats its value as a content of the file from which it should read and construct ticks. The file name can be omitted as it is not used.

Default value: <empty>

- **HANDLE_ESCAPED_CHARS** (Boolean)

If set, the backslash char **'\'** gets a special meaning and everywhere in the input text the combinations **\'**, **\"** and **\\** are changed correspondingly by **'**, **"** and **\**, which are processed then as regular chars. Besides that combinations like **\x??**, where **?**-s are hexadecimal digits (0-9, a-f or A-F), are changed by the chars with the specified ASCII code. For example **\x0A** will be replaced by a newline character, **\x09** will be replaced by tab, etc..

Default value: false

- **FIRST_LINE_IS_TITLE** (Boolean)

If set to true, the first line should be treated as title even if it does not start from #. If set to false, the first line should be treated as title only if it starts from #
 Default value: false

- **FIELDS** (string)

Lists field names for the generated ticks. A field name can be preceded by a type name, for supported type names see [here](_reference/FieldTypeDeclarations.md). If a CSV file does not have a title line at all, it can be taken directly from this parameter (in this case, this parameter must list as many field names as there are columns in the file). If a CSV file does have a title line (with or without initial hash character) and it mismatches with FIELD parameter, an exception would be thrown.
 Default value: <empty>

**Access control:** By default, all users are allowed to use this event processor for reading from any directory. Limitations can be applied using access control. If CSV_FILE_QUERY is present in the access control event processor list, only the specified roles can use this event processor. Additionally, for each role allowed directories can be specified. If some directory is allowed, all of its subdirectories are allowed. Omitting this parameter means that all directories are allowed. If a user has several roles, she has access to a directory, if allowed, for at least one of her roles. Extra search paths for .csv files (in addition to CSV_FILE_PATH) can be specified for roles and in event processor level as well. One can also specify allowed directories list in the event processor level (not only role level). This means that directories listed in the event processor level are allowed for all users (whose roles aren't mentioned under the section for this event processor, or user does not have any role in the access control file). Role level permissions override event processor level permissions for the users whose roles are mentioned in access control for this ep.

Directories are specified using any separator symbol (comma is the default). Here is an example how to specify role level permissions:

<allow role="developers" directories="/home/developer;/work" extra_search_path="/home/developer/csv" path_separator=";"/>

Here is an example how to specify event processor level permissions:

<ep id="CSV_FILE_QUERY" directories="/home/developer;/work" path_separator=";">

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.CSV, CSV, comma delimited, whitespace, flat file, Excel, read, symbols, match, filter
