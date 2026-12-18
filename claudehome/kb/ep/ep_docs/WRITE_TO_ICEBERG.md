---
name: WRITE_TO_ICEBERG
kind: event_processor
category: OutputAdapter
source: ep_guide/EP/WRITE_TO_ICEBERG.htm
---

# WRITE_TO_ICEBERG

**Type:** OutputAdapter

**Description:** Writes the input tick series into an existing Iceberg table specified by **TABLE_IDENTIFIER**, using the catalog settings provided in the **CATALOG_CONFIG** file. The ticks are written as parquet data files, which are then registered with the Iceberg catalog. The creation and writing of the parquet files is delegated to an internal [WRITE_TO_PARQUET](WRITE_TO_PARQUET.md) event processor. This EP also propagates input ticks if the **PROPAGATE_INPUT_TICKS** parameter is set to TRUE.

**How it works:**

1. At query start-up the EP contacts the catalog described by CATALOG_CONFIG and loads the table named by **TABLE_IDENTIFIER**, retrieving the table's **schema** and its **partitioning keys**. If the table does not exist, or the catalog cannot be reached, the query fails.
2. The retrieved Iceberg schema is converted into an equivalent OneTick schema. The EP produces a tick descriptor and ticks that conform to it:

 - fields present in both the input and the destination (table) schema are converted to the destination type;
 - input fields that do not exist in the destination schema are dropped;
 - destination-schema fields that do not exist in the incoming tick descriptor are default-initialized.

3. Partitioning keys are **not** exposed as an EP parameter. They are taken from the table's partition specification retrieved from the catalog and, if the table defines any, are passed to the internal [WRITE_TO_PARQUET](WRITE_TO_PARQUET.md) EP automatically.
4. The adapted ticks are handed to the internal [WRITE_TO_PARQUET](WRITE_TO_PARQUET.md) EP, which writes the parquet data file(s) under **OUTPUT_PATH**. As each file is completed, WRITE_TO_ICEBERG registers it with the Iceberg table.

**Note:** The target Iceberg table must already exist (table creation is not performed), and only identity partitioning is supported.

**Input:** A time series of ticks.

**Output:** A time series of ticks or none.

**Access control:** The event processor cannot be used by default. To enable it, access control should be used.

**Parameters:**

- **CATALOG_CONFIG** (string, mandatory)

Path to a configuration file containing the Iceberg catalog parameters. For details on the file structure and how it is processed, see the Iceberg Catalog Configuration section below.

- **TABLE_IDENTIFIER** (string, mandatory)

The Iceberg table identifier, including the namespace and table name (for example, "namespace.tablename"). The table must already exist.

- **OUTPUT_PATH** (string, mandatory)

The output location for the parquet data files. This value is passed through to the internal [WRITE_TO_PARQUET](WRITE_TO_PARQUET.md) EP; see its [OUTPUT_PATH](WRITE_TO_PARQUET.md) parameter for the supported path handling (writing to a directory or directly to a single file). Cannot be empty.

- **COMPRESSION_TYPE** (string)

Compression algorithm used when writing the parquet files.
 Supported values: NONE, SNAPPY, GZIP, LZ4, ZSTD
 Default: SNAPPY

- **MEMORY_THRESHOLD** (Float)

How much, in megabytes, is buffered per thread before ticks are passed to be written.
 Default: 50

- **PROPAGATE_INPUT_TICKS** (Boolean)

Switches propagation of the input ticks. If set to true, ticks are propagated downstream.
 Default: false

- **FIELDS_FOR_DISABLED_DICTIONARY_ENCODING** (string)

Comma-separated list of fields for which dictionary encoding should be disabled. By default, dictionary encoding is enabled for all fields.
 **Note:** This parameter can only be used when the table is partitioned.

**Examples**:

Write the input ticks into an existing Iceberg table:

WRITE_TO_ICEBERG(CATALOG_CONFIG="/path/to/catalog.cfg", TABLE_IDENTIFIER="reporting.sales_data", OUTPUT_PATH="/data/staging/sales")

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

[OutputAdapters](_reference/OutputAdapters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Write.Data, file, iceberg, output
