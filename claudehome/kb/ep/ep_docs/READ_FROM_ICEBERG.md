---
name: READ_FROM_ICEBERG
kind: event_processor
category: Other
source: ep_guide/EP/READ_FROM_ICEBERG.htm
---

# READ_FROM_ICEBERG

**Type:** Other

**Description:** Reads data from an Iceberg table specified by the **TABLE_IDENTIFIER** using the catalog settings provided in the **CATALOG_CONFIG** file. The processor converts the retrieved rows into a time series of ticks.

**Note:** The EP is supported only on 64-bit Windows/Linux platforms.

**Input:** None

**Output:** A time series of ticks

**Parameters:**

- **CATALOG_CONFIG** (string, mandatory)

Specifies the path to a configuration file containing Iceberg catalog parameters. For more details on the file structure and how parameters are processed, see the Iceberg Catalog Configuration section below.

- **TABLE_IDENTIFIER** (string, mandatory)

Specifies the Iceberg table identifier, including the namespace and table name (for example, "namespace.tablename").

- **AS_OF_TIME** (long)

Specifies the timestamp for Iceberg time travel queries as a millisecond granularity timestamp (Unix epoch time). The processor will read the table snapshot that was current as of this timestamp, following standard Iceberg time travel semantics.

- **FIELDS** (string)

A comma-separated list of specific fields to be included in the output ticks. If omitted, all available fields from the table are returned.

- **DROP_FIELDS** (Boolean)

If set to true, the fields listed in the FIELDS parameter will not be propagated. However, the fields that are not listed in the FIELDS parameter will be propagated.
 Default: false

- **TIME_ASSIGNMENT** (string)

Determines how the timestamps of the generated ticks are set. Possible values are _START_TIME, _END_TIME, or a specific field name.
 When a field name is selected, it is assumed that the data within the underlying files is already sorted by that field in non-descending order. The event processor performs a k-way merge-sort during the reading process to propagate ticks in chronological order. While individual files must be internally sorted, the time ranges covered by different files may overlap. Additionally, reading will be filtered by the query start and end times. If the chosen field does not possess timestamp metadata, it will be treated as a nanosecond timestamp.
 Default value: _END_TIME.

- **SYMBOLOGY** (string)

Specifies the symbology of the symbol names found in the **SYMBOL_NAME_FIELD**. If provided, the EP uses the reference database to find synonyms for the query symbols within this symbology. It then retrieves the history for these symbols over the query interval and finally queries the Iceberg table using the symbol names from history.

- **SYMBOL_NAME_FIELD** (string)

Specifies the field expected to contain symbol names. When this parameter is set and specific symbols are bound to the query, only rows matching those symbols are propagated. If multiple symbols are present, rows are routed to the appropriate subqueries based on this field's value.
 Default value: SYMBOL_NAME.

- **BATCH_SIZE** (integer)

Specifies the maximum number of rows to be collected in the Java layer before they are transferred to the C++ layer. The Java code reads and accumulates rows into an Arrow frame of this size; once the batch is full or the end of data is reached, the frame is passed to C++ to be converted into ticks.
 Default value: 1000.

- **WHERE** (expression)

Specifies a criterion for selecting the rows to propagate. It is an expression built with Boolean operators AND, OR, and NOT, which accepts arithmetic operators: +, -, *, / and comparison operators =, !=, <, <=, >, >=. Field names are represented without quotes, are case-sensitive, and have to be present in the database. String literals must be wrapped by single or double quotes.

The **WHERE** expression accepts [OneTick built-in functions](_reference/BuiltIn.md). You can also use [OneTick event processors that act as a filter](_reference/Filters.md). Fields of preceding ticks (those corresponding to the Iceberg database tuples that were already considered) can also be involved in computations, such field names are followed by a negative integer index in square brackets, specifying how far to look back (for example, PRICE[-1] or SIZE[-3]). The expression can involve [state variables](_reference/StateVariables.md). You can also use the TIMESTAMP, _START_TIME, and _END_TIME (described in detail in the [Pseudo-fields](_reference/Pseudo-fields.md) document).

Wherever possible, Iceberg database predicate push-down is performed for certain sub-clauses of the specified expression.

**Examples**:

Read all rows from an Iceberg table using a local catalog configuration:

READ_FROM_ICEBERG(CATALOG_CONFIG="/path/to/catalog.cfg", TABLE_IDENTIFIER="reporting.sales_data")

Read specific fields from a table as they existed at a specific point in time (represented as a millisecond epoch), assigning tick times based on a "trade_time" field:

READ_FROM_ICEBERG(CATALOG_CONFIG="/path/to/catalog.cfg", TABLE_IDENTIFIER="exchange.trades", AS_OF_TIME=1672574400000, FIELDS="PRICE,SIZE,trade_time", TIME_ASSIGNMENT="trade_time")

**Iceberg Catalog Configuration:**

The **CATALOG_CONFIG** file is a plain text file containing catalog properties. This file is parsed at the Java layer using the java.util.Properties.load() method. Consequently, lines in the file should **not** be escaped.

All parameters defined in the file are collected into a properties dictionary and passed to the Iceberg Java library's CatalogUtil.buildIcebergCatalog function. The catalog object is constructed as follows:

CatalogUtil.buildIcebergCatalog(catalog_name, props, new Configuration())

- **catalog_name**: Taken from the mandatory catalog.name property within the configuration file.
- **props**: A dictionary containing all key-value pairs parsed from the file.

**Example CATALOG_CONFIG file content:**

```
catalog.name=rest_catalog
uri=http://localhost:8181
type=rest
warehouse=s3://warehouse/
s3.endpoint=http://localhost:9002
s3.region=us-east-1
client.region=us-east-1
s3.path-style-access=true
s3.access-key-id=admin
s3.secret-access-key=password
io-impl=org.apache.iceberg.aws.s3.S3FileIO
s3.delete.enabled=true
s3.acceleration-enabled=false
```

**Java Environment and JVM Loading:**

This event processor utilizes Iceberg Java libraries. **Java SE 17 (LTS) or higher is required.** The Java Virtual Machine (JVM) must be loaded into the process. The loading behavior depends on the calling process:

- **Java Calling Process**: If the process is already running in Java, the JVM is already loaded. In this case, your CLASSPATH must include jomd.jar and iceberg_module\iceberg_module.jar from the OneTick installation folder.
- **Non-Java Calling Process**: OneTick library initialization will attempt to load the JVM automatically along with the necessary JAR files.

By default, the system attempts to load jvm.dll (Windows) or libjvm.so (Unix). To ensure the Java runtime is located correctly:

- Add the library path to the appropriate environment variable: PATH (Windows) or LD_LIBRARY_PATH (Unix).
- Alternatively, set the OMD_JAVALIBPATH variable in the OneTick configuration file to the full path of the library, **excluding the extension**.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
