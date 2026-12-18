---
name: CSV_FILE_LISTING
kind: event_processor
category: Other
source: ep_guide/EP/CSV_FILE_LISTING.htm
---

# CSV_FILE_LISTING

**Type:** Other

**Description:** Converts each line of a *delimiter*-separated ASCII file into a tick. If the first line of the file begins with #, the fields of this line are considered field names for the generated ticks. Otherwise, field names are named COLUMN1, COLUMN2, etc. A field name can be preceded by a type name, for supported type names see **[here](_reference/FieldTypeDeclarations.md)**. The only exception is the matrix type declaration which for this EP should have the following format: matrix(<subtype>:<num_dimensions>). White spaces within matrix type declaration are not allowed. Each row of the file must contain the same number of columns. Column descriptions are separated by a comma or a whitespace (that is, space or tab).

Files read by CSV_FILE_LISTING are determined by the list of symbols for the graph or by both the list of symbols and FILE_NAME_REGEX parameter. Each symbol contains an absolute or relative path of the file or directory of files to be read. Compressed/archive files are also supported, such as GZIP, ZIP and other file types for which custom compression module is specified in the OneTick configuration file (for example, EXTRA_COMPRESSION_MODULES=OMD_LIBARCHIVE for reading TAR files).

URLs (like http://csvfiles.com/data.csv) are also supported. For compressed/archive files specified via URL only GZIP format is supported currently.

Files specified via HDFS location (like java_com/omd/fs/hdfs/HDFSFileSystemCreator:/<namenode>:<port>/<hdfs path>) are also supported. For this the OMD HDFS driver is used, which allows reading data without using additional programs, like FUSE and NFS. The OMD HDFS driver uses HDFS native API to retrieve data from HDFS without the need of the filesystem to be mounted. For OMD HDFS configuration see hdfs_support.html

Files stored in Amazon S3 (s3://), Azure Blob Storage (azblob://), and Google Cloud Storage (gsc://) are also supported.

The CSV_FILE_PATH parameter in the OneTick configuration file (one_tick_conf.txt) specifies the set of directories where CSV_FILE_LISTING looks for the file if an input symbol contains a relative path to this file or its directory.

Under certain circumstances, namely, when running on a tick server with the TICK_SERVER_CSV_CACHE_DIR OneTick configuration variable pointing to a local directory, CSV_FILE_LISTING EP will make an attempt to fetch the file from the client host, in case if the file is not found locally. Fetched files are cached in the directory, pointed by TICK_SERVER_CSV_CACHE_DIR variable. In case if the file is fetched from the client, FILE_READ_INTERVAL, ALLOW_FILE_OVERWITE, and FILE_NAME_REGEX parameters are not expected to be specified. Note that the client might itself be a tick server, too (proxy server), which, after a failed attempt to find the file locally on its own host, will then try to delegate the request to its client, and so on until the file is found somewhere or not found at all, resulting in an exception. Each client in such a chain will use its own CSV_FILE_PATH configuration variable to look for files specified by relative paths.

When this function is invoked on the remote server, symbol names for the graph must name the files/directories on the remote file system, and the CSV_FILE_PATH specified in the configuration file of the remote server will be used.

To convert the contents of the client's local file into ticks, the database of the input symbols should be specified as LOCAL.

Non-first lines of the file that begin with #  are considered to be commented out.

Python class name: CsvFileListing

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **DISCARD_TIMESTAMP_COLUMN** (Boolean)

Switches propagation of the column named TIMESTAMP as a tick field, if any. If TIME_ASSIGNMENT parameter is set to a field name, this option applies to that field, rather than to TIMESTAMP field.
 Default value: false

- **TIME_ASSIGNMENT**

Possible values are _START_TIME, _END_TIME and <field name>. In case of _START_TIME and_END_TIME, the timestamps of the ticks are set to the start and end time of the query respectively. If it's set to a field name, the timestamps of the ticks are extracted from that field. Possible types for timestamp fields are long, ulong, msectime, nsectime, double, decimal, string and varstring. For string and varstring types, both YYYYMMDDhhmmss[.qqqqqq] and an offset in milliseconds from 19700101 00:00:00 GMT are supported. The timezone of the field is always assumed to be GMT. Only the lines with timestamp represented by this field being greater than or equal to the start time of the query and less than the end time of the query will be propagated to the output of this EP.  **Note that when timestamp field is used, the CSV file needs to be sorted by that field in ascending order.**
 Default value: _END_TIME.

- **FILE_READ_INTERVAL** (real)

A nonnegative real number (time in seconds) which, if not 0, allows reading the file continuously. Once in every specified duration of time, the EP would check whether the file has been updated and then propagate the newly added ticks. (The file can be updated only by adding new lines starting at the end of the file. Even if the file was overwritten, its previous content would not be changed). To make this option work, the "continuous query" flag should be switched on. Also, the last character of the file should be a newline (CRLF, CR or LF). Otherwise, characters after the last newline would be interpreted as a partial line and wouldn't be processed.
 Default value: 0 (for non-continuous reading)

- **ALLOW_FILE_OVERWRITE** (Boolean)

If set to true, overwriting or replacing the file during the query is allowed. As a result, the EP works a bit slower because it has to reopen the file after every file read interval. If ALLOW_FILE_OVERWRITE is set to false, the file is expected to be only appended to.

Notice that editors replace the file when it is saved. When using an editor to make changes to the file, ALLOW_FILE_OVERWRITE must be set to true.
 Default value: false

- **FIELD_DELIMITERS** (string)

A list of characters enclosed in single or double quotes (for instance "=, :" equal sign, comma, space, colon or '.@;' dot, at and semicolon). These characters are used to tokenize each line of the CSV file. For a tab character *\t* (back-slash followed by t) should be specified. The same character cannot be marked both as the quote character and as the field delimiter.
 Default value: ", " (comma, space)

- **QUOTE_CHARS** (string)

A list of characters enclosed in single or double quotes that are used to mark quotation in the input CSV file[s] (for instance " " ' " double quotes and single quote or '|:/' vertical bar, colon, and slash). A piece of text in the .cvs file enclosed between the same quote chars does not get tokenized no matter whether it contains field delimiters or not. The same character cannot be marked both as the quote character and as the field delimiter. Besides, space characters cannot be used as quotes so they are ignored when specified.
 Use "" in order for QUOTE_CHARS to be empty.
 Default value: " " ' " (double quotes, single quote)

- **STORE_FILE_IN_ONE_FIELD** (Boolean)

If set, the EP creates a single tick with the field COLUMN1 from the entire contents of the file and the field FILE_LOCATION that will contain the full path of the file on the host.
 Default value: false

- **FILE_NAME_REGEX** (string)

If set, then it is assumed that each symbol of the graph is an absolute or relative directory path where the CSV files should be looked for. And that all files from that directory that match the specified regex pattern should be processed by the EP in lexicographic order of their names.
 In the case of continuous file listing, at first all-matching files will be listed and only the file with the highest lexicographic name will be tracked for further changes. Apart from that, if the new file with a higher lexicographic name appears in the tracking directory during the continuous file listing, it will start to be listed by the EP and the previous file will be released.
 Default value: <empty>

- **FILE_CONTENTS** (string)

If not empty, the EP treats its value as a content of the file from which it should read and construct ticks. The file name can be omitted as it is not used. CSV_FILE_LISTING will use the contents of the local file rather than open a file on the server. In order to fill the FILE_CONTENTS parameter, this parameter can be set to the value of eval(...) where eval will call CSV_FILE_LISTING for LOCAL::<filename> and STORE_FILE_IN_ONE_FIELD=true.
 Default value: <empty>

- **USE_FIELD_DELIMITERS_FOR_TITLE** (Boolean)

If set, the EP will use field delimiters while processing the first line starting with # (title). Formerly only ", " (comma, space) were used as title delimiters.
 Default value: false

- **HANDLE_ESCAPED_CHARS** (Boolean)

If set, the backslash char **'\'** gets a special meaning and everywhere in the input text the combinations **\'**, **\"** and **\\** are changed correspondingly by **'**, **"** and **\**, which are processed then as regular chars. Besides, combinations like **\x??**, where **?**-s are hexadecimal digits (0-9, a-f or A-F), are changed by the chars with the specified ASCII code. For example, **\x0A** will be replaced by a newline character, **\x09** will be replaced by tab, and so on.
 Default value: false

- **FIRST_LINE_IS_TITLE** (Boolean)

If set to true, the first line should be treated as the title even if it does not start by #. If set to false, the first line should be treated as the title only if it starts by #.
 Default value: false

- **FIELDS** (string)

Lists field names for the generated ticks. A field name can be preceded by a type name, for supported type names see [here](_reference/FieldTypeDeclarations.md). If a CSV file does not have a title line at all, it can be taken directly from this parameter (in this case, this parameter must list as many field names as there are columns in the file). If a CSV file does have a title line (with or without the initial hash character) and it mismatches with FIELD parameter, an exception would be thrown.
 Default value: <empty>

- **WHITESPACE_DELIM_HANDLING** (enum)

Sets handling mode of adjacent whitespace delimiters. Supported values are TREAT_ADJACENT_AS_ONE and IGNORE_ADJASCENCE. If WHITESPACE_DELIM_HANDLING is set to TREAT_ADJACENT_AS_ONE, a continuous sequence of whitespace characters is considered a single delimiter, to ignore this use IGNORE_ADJASCENCE.

**Access control:**

By default, all users are allowed to use this event processor for reading from any directory. Limitations can be applied using access control. If CSV_FILE_LISTING is present in an access control event processor list, then only the specified roles can use this event processor. Additionally, for each role allowed directories can be specified. If some directory is allowed, all of its subdirectories are allowed. Omitting this parameter means that all directories are allowed. If a user has several roles, she has access to a directory, if allowed, for at least one of her roles. Extra search paths for CSV files (in addition to CSV_FILE_PATH) can be specified for roles and in event processor level as well. One can also specify allowed directories list in the event processor level (not only role level). This means that directories listed in the event processor level are allowed for all users (whose roles are not mentioned under the section for this event processor, or the user does not have any role in the access control file). Role level permissions override event processor level permissions for the users whose roles are mentioned in access control for this EP.

Directories are specified using any separator symbol (comma is the default). Here is an example on how to specify role level permissions:

<allow role="developers" directories="/home/developer;/work" extra_search_path="/home/developer/CSV" path_separator=";"/>

Here is an example on how to specify item level permissions:

<ep id="CSV_FILE_LISTING" directories="/home/developer;/work;" path_separator=";">

**Examples**:

Convert the contents of files specified as input symbols into ticks:

CSV_FILE_LISTING ()

See CSV_FILE_LISTING in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.CSV, CSV, comma delimited, whitespace, flat file, Excel, read
