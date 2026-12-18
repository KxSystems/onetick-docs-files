---
name: WRITE_TEXT
kind: event_processor
category: OutputAdapter
source: ep_guide/EP/WRITE_TEXT.htm
---

# WRITE_TEXT

**Type:** OutputAdapter

**Description:** Writes the input tick series to a text file for formatting the output. Also propagates input ticks if the **PROPAGATE_TICKS** parameter is set to TRUE.

This event processor must not be used with num_cores greater than 1 and batch_size not equal to 0.

Python class name: WriteText

**Input:** A time series of ticks.

**Output:** A time series of ticks or none.

**Parameters:**

- **PROPAGATE_TICKS** (Boolean)

Switches propagation of the ticks. If set to true, ticks will be propagated.
 Default: true

- **FLUSH** (Boolean)

When set to true, forces the output to be flushed to disk after every tick. Notice that while this setting makes results of the query recorded into a file without delay, making them immediately available to applications that read this file, it may slow down the query significantly.
 Default: true

- **OUTPUT_FILE_COMPRESSION_TYPE**

Specifies the compression type for the output file. Supported types include GZIP, ZSTD, and LZ4.
 Default: NONE

- **TREAT_INPUT_AS_BINARY** (Boolean)

Opens output file in binary mode to not modify content of ticks when printing them to the file. Also in this mode EP prints no new line to the file after every tick write.
 Default: false

- **OUTPUT_DIR** (string)

If specified, all output (output, warning, error, and data quality) files will be redirected to it. If this directory does not exist, it will get created.

- **OUTPUT_HEADERS** (Boolean)

Switches the output of the headers. If this parameter is set, a tick descriptor line appears in the output before the very first tick for that query. If the structure of the output tick changes, another tick descriptor line appears before the first changed tick. The header line starts with #. The field names are ordered as mandated by the **ORDER** parameter or, if it is empty, in the order of appearance in the tick descriptor. Fields that are not specified in the **ORDER** parameter will appear after specified ones in the order of their appearance in the tick descriptor.

The format of a tick descriptor header line is the following:

#<column1_name><sep><column2_name><sep>...<columnN_name>,

where sep is the separator defined in the **SEPARATOR** parameter.
 Default: true

- **OUTPUT_TYPES_IN_HEADERS** (Boolean)

Switches the output of field types in the header lines. Type can be *long*, *double,* *decimal* (128 bit base 10 floating point type), *nsectime*, *msectime*, *varstring* or *string[<size>]*. For backward compatibility *msectime* and *nsectime* can be printed as *long* if OneTick configuration parameter COMPATIBILITY.WRITE_TEXT.SHOW_TIME_TYPES_AS_LONG is set to true. **OUTPUT_TYPES_IN_HEADERS** can be set to true only when **OUTPUT_HEADERS** is set to true.
 Default: false

- **ORDER** (string)

The field appearance order in the output. Field names should be listed in the desired order separated with '|' signs. If it is empty, fields will be written in the order of their appearance in the tick descriptor.

For instance:

order=INTERNAL_CODE|ISIN|PRICE|SIZE

- **SEPARATOR** (string)

The delimiter string. This doesn't have to be a single character. Escape sequences are allowed for \t (tab), \\ (\) and \xHH (hex codes). If not set, "," will be used. If delimiter is a single character other than double quotes, it will be properly escaped, that is, the fields that contain it will be surrounded by double quotes.

- **OUTPUT_FILE** (string)

The output file name for generated text data. If not set, the standard output will be used. It allows adding symbol name, database name, tick type, date of tick and query start time to the name. For this parameter special words should be used, and then they will be replaced with the appropriate values:

 - %SYMBOL% - will be replaced with symbol name,
 - %DBNAME% - with database name,
 - %TICKTYPE% - with tick type,
 - %DATE% - with date of tick,
 - %STARTTIME% - with start time of the query.

For instance:

output_%SYMBOL%_%DBNAME%.txt

This format is also available for **ERROR_FILE, WARNING_FILE** and **DATA_QUALITY_FILE** input parameters.

- **ERROR_FILE** (string)

The file name where all error messages are directed. If not set the standard error will be used.

- **WARNING_FILE** (string)

The file name where all warning messages are directed. If not set the standard error will be used.

- **DATA_QUALITY_FILE** (string)

The file name where all data quality messages are directed. If not set the standard error will be used.

- **FORMATS_OF_FIELDS** (string)

Multiline input parameter. Each line contains field_name=field_output_format, where *field_output_format* is the format of the field *field_name*. *field_output_format* is simply the string with the placeholder for the field value like in the standard C printf function — for more details see https://pubs.opengroup.org/onlinepubs/009695399/functions/printf.html. For decimal fields "%f" and "%.[<precision>]f" formats are only supported, first one being the default an outputting 6 decimal digits. Also if the *field_output_format* starts with "%|", it means that this is a time field and should be in the format "%|*tz|time_format_spec*", where the *tz*is the time zone (if not specified GMT will be used), and *time_format_spec* is a custom time format specification, which is the same as the one used by the standard C*strftime* function (see http://pubs.opengroup.org/onlinepubs/009695399/functions/strftime.html). In addition, you can also use "%q" , "%Q" , "%k" and "%J" placeholders can also be used, which will be replaced by 3 and 2 sign milliseconds, 6 sign microseconds and 9 sign nanoseconds, respectively. "%#", "%-" , "%U", "%N" placeholders will be replaced by Unix timestamp, Unix timestamp in milliseconds, microseconds and nanoseconds, respectively. "%+" and "%~" placeholders will be replaced by milliseconds and nanoseconds passed since midnight.
 For instance, TIME=%|EST5EDT|%d-%m-%Y %H:%M:%S.%q or EXCH_TIME=%||%H:%M:%S, etc.

 Note, that TIMESTAMP=%|tz|time_format_spec pair carries a special meaning under certain circumstances. That is, if tick descriptors do not have a field, named TIMESTAMP, then such a format specification applies to tick timestamps and tick timestamps are output even if PREPEND_TIMESTAMP parameter is set to false. Moreover, if both TIMESTAMP field is present and PREPEND_TIMESTAMP parameter is set to true, then such a format specification applies both to tick timestamps and values of the TIMESTAMP field.

- **DOUBLE_FORMAT** (string)

This format will be used for fields that are holding double values, and which are not specified in **FORMAT_OF_FIELDS**.
 Default: %f

- **PREPEND_SYMBOL_NAME** (Boolean)

If set to true, prepends symbol_name before other fields and SYMBOL_NAME in the header line (if **OUTPUT_HEADERS** is set to true).
 Default: true

- **PREPENDED_SYMBOL_NAME_SIZE** (integer)

when **PREPEND_SYMBOL_NAME** is set to true, symbol will be adjusted to this size. If set to 0 no adjustment will be done
 Default: 0

- **PREPEND_TIMESTAMP** (Boolean)

If set to true, tick timestamps, formatted as YYYYMMDDhhmmss.qqqqqq in the GMT time zone, will be prepended to the output lines. Header lines, if present, will have TIMESTAMP as the first field name. If other, than the default output format for tick timestamps is preferred, it can be specified in the **FORMAT_OF_FIELDS** parameter.
 Default: true

- **APPEND** (Boolean)

If set to true, will try to append data to files (output, error, warning, data_quality), instead of overwriting.
 Default: false

- **ALLOW_CONCURRENT_WRITE** (Boolean)

Allows different queries running on the same server to write concurrently to the same files (output, error, warning, data_quality).
 Default: false

**Access control**:

By default, users are not allowed to use this event processor to write into server directories. To be able to use this event processor on the server, one should configure it in the access control file. If WRITE_TEXT is present in the access control event processor list, then only the specified roles can use this event processor for writing to files (writing to stdout and stderr is allowed in any case). Additionally, for each role allowed directories can be specified. If some directory is allowed, all of its subdirectories are allowed. Omitting this parameter means that all directories are allowed. If a user has several roles, she has access to a directory if it is allowed for at least one of her roles. One can also specify allowed directories list in the event processor level (not only role level). This means that directories listed in the event processor level are allowed for all users (whose roles aren't mentioned under the section for this event processor, or user does not have any role in the access control file). Role level permissions override event processor level permissions for the users whose roles are mentioned in access control for this ep.

Directories are specified using any separator symbol (colon is the default). Here is an example how to specify role level permissions:

<allow role="developers" directories="/home/developer;/work" path_separator=";"/>.

Here is an example how to specify event processor level permissions:

<ep id="WRITE_TEXT" directories="/home/developer;/work" path_separator=";">

**Notes**:

Previously, this EP displayed the tick scheme for each symbol, even if it was the same for all symbols. To enable this behavior for compatibility purposes, you can set the **COMPATIBILITY.SHOW_SCHEMA_PER_SYMBOL** configuration variable to **true**.

**Examples**:

In this example, ticks are written into the "output.txt file" in the "D:/WriteText/output" directory, error messages and warning messages are written into "errors_and_warnings.txt" in the same directory, and data quality messages are written into the standard error file (because the parameter is empty). It prepends symbol_name and timestamp. Output headers do not flush after every tick and propagate ticks. The fields will be written in "EXCH_TIME|INTERNAL_CODE|ISIN|PRICE|SIZE" order, the separator is a tab, and there are formats for three fields. The internal code is an integer and will be printed with a width of 10. The price is of double type and will be printed with 8 digits after the dot. The timezone for exch_time is EST5EDT, and the output will be in the form of:
 "01  hr  23  min  45  sec  678  msec".

```
WRITE_TEXT(true,false,"D:/WriteText/output",true,"EXCH_TIME|INTERNAL_CODE|ISIN|PRICE|SIZE","\t","output.txt","errors_and_warnings.txt","errors_and_warnings.txt",,"INTERNAL_CODE=%10d PRICE=%.8f EXCH_TIME=%|EST5EDT|%H hr %M min %S sec %q msec",true,true)
```

See the WRITE_TEXT example in Output_Adapters.otq.

[OutputAdapters](_reference/OutputAdapters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Write.Data, output, text file, write
