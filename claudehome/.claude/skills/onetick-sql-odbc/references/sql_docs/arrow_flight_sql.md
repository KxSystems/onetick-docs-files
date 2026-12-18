Documentation Home

Table of contents

Overview

Client Code Examples

Passing Parameters

Authentication

# Overview

 In OneTick we support Arrow FlightSQL server interface. To enable it, you have to specify ARROW_FLIGHT_SERVER_PORT config variable in the OneTick configuration. This will dynamically load arrow_flight_sql_server library into tick server when it's started.

# Client Code Examples

 The following example uses the Python ADBC FlightSQL driver, which can be used as a client to query the server and retreive server meta data and table schema. More details can be found in the official ADBC FlightSQL driver documentation.

```
import adbc_driver_flightsql.dbapi

location = "grpc://localhost:32010"
query = (
	"SELECT * FROM FULL_DEMO_L1.TRD "
	"WHERE symbol_name = 'A' "
	"AND start_time = '2003-12-01 00:00:00.000 GMT' "
	"AND end_time = '2003-12-01 15:00:00.000 GMT'"
)

with adbc_driver_flightsql.dbapi.connect(location) as conn:
	meta_info = conn.adbc_get_info()
	print("META_INFO:\n" + str(meta_info))
	db_schema = conn.adbc_get_table_schema("TRD", db_schema_filter="FULL_DEMO_L1")
	print("FULL_DEMO_L1.TRD schema:\n" + str(db_schema))

	with conn.cursor() as cursor:
		cursor.execute(query)

		print("Schema description:")
		for desc in cursor.description:
			print(f" Name: {desc[0]}")
			print(f" Type: {desc[1]}")

		print("----")
		table_rows = cursor.fetch_arrow_table()
		print(f"Read one chunk: {len(table_rows)} rows")
		for row in table_rows:
			print(row)

```

 If you need examples in other languages, please refer to the official ADBC FlightSQL driver documentation.

# Passing Parameters

 Besides the SQL query text, you can pass optional per-request parameters to the Arrow FlightSQL server as **gRPC call metadata** (also known as call headers). There is no special protocol message — these are ordinary gRPC headers, so any client that can attach metadata to a Flight RPC can set them (ADBC, PyArrow, the Flight SQL JDBC driver, or a raw gRPC client). The server inspects the incoming headers on each call and applies the behavior for every recognized parameter.

 Every recognized parameter is sent as a header named onetick-<parameter-name> with a string value, for example onetick-preserve-decimal: true.

When sending these headers, keep in mind the following rules:

- Header names are case-insensitive and are normalized to lowercase by the gRPC transport. Always send the name in lowercase (e.g. onetick-preserve-decimal).
- Use ASCII string values; boolean parameters must be sent as explicit strings.
- Use hyphens, not underscores, in parameter names, and do not use the -bin suffix (gRPC treats any *-bin header as base64-encoded binary metadata).
- Each onetick- prefixed header may be specified **at most once** per request. Specifying the same parameter more than once is rejected with an error.
- Unrecognized onetick- prefixed headers are ignored (the server logs a warning, and the request still runs).

The following parameters are currently recognized:

| Header name | Values | Default | Description |
|---|---|---|---|
| onetick-preserve-decimal | true / false | false | Preserve decimal field types instead of converting them into double type. Also accepts 1, 0, t, f, yes, no, y, n. Any other value is rejected with an error. |

 With the Python ADBC FlightSQL driver, parameters are passed as connection options whose names start with the RPC call-header prefix; the driver forwards them as gRPC headers with that prefix stripped.

```
import adbc_driver_flightsql
import adbc_driver_flightsql.dbapi

location = "grpc://localhost:32010"
query = (
	"SELECT * FROM FULL_DEMO_L1.TRD "
	"WHERE symbol_name = 'A' "
	"AND start_time = '2003-12-01 00:00:00.000 GMT' "
	"AND end_time = '2003-12-01 15:00:00.000 GMT'"
)

# "adbc.flight.sql.rpc.call_header."
header_prefix = adbc_driver_flightsql.ConnectionOptions.RPC_CALL_HEADER_PREFIX.value

db_kwargs = {header_prefix + "onetick-preserve-decimal": "true"}

with adbc_driver_flightsql.dbapi.connect(location, db_kwargs=db_kwargs) as conn:
	with conn.cursor() as cursor:
		cursor.execute(query)
		table_rows = cursor.fetch_arrow_table()
		print(f"Read one chunk: {len(table_rows)} rows")

```

 The same header can be attached from any other Flight client. The contract is identical regardless of client — only the way you attach the header differs:

- **PyArrow Flight** — pass the header (as lowercase bytes) through FlightCallOptions:

```
import pyarrow.flight as flight

client = flight.FlightClient("grpc://localhost:32010")
options = flight.FlightCallOptions(
	headers=[(b"onetick-preserve-decimal", b"true")]
)
info = client.get_flight_info(descriptor, options=options)

```

- **Flight SQL JDBC driver** (DBeaver, DataGrip, etc.) — any connection parameter the driver does not recognize is forwarded to the server as a gRPC header, so put onetick-<param> directly in the URI:

```
jdbc:arrow-flight-sql://localhost:32010/?useEncryption=0&onetick-preserve-decimal=true

```

- **Raw gRPC client** (any language) — add the metadata entry the same way you would any custom header, using a lowercase key of the form onetick-<param>:

```
metadata = (("onetick-preserve-decimal", "true"),)
stub.DoGet(ticket, metadata=metadata)

```

# Authentication

We allow to configure the OneTick server in a way, so it requres credential flow OAuth2 authentication for Arrow FlightSQL.
To do so, you need to set OPENID_CONNECT_AUTHENTICATION.CONFIG_FILE parameter and in the OpenID Connect configuration file specify OAUTH.CONFIG_URL and OAUTH.CLIENT_KEY parameters. For Arrow FlightSQL server interface we support following parameters for OpenID Connect configuration file (see also Authentication).:

- OAUTH.CONFIG_URL
- OAUTH.CLIENT_KEY
- OAUTH.ACCESS_TOKEN_CLIENT_KEY_VALIDATION_FIELD
- OAUTH.USERNAME_FIELD
- OAUTH.ROLES_FIELD
- OAUTH.ROLES_DELIMITER
- OAUTH.ACCESS_TOKEN_USERNAME_FIELD
- OAUTH.ACCESS_TOKEN_ROLES_FIELD
- OAUTH.DEFAULT_ROLE(

Below is an example of OPENID_CONNECT_AUTHENTICATION.CONFIG_FILE

```
OAUTH.CONFIG_URL="https://dev-878650.okta.com/oauth2/default/.well-known/openid-configuration"
OAUTH.CLIENT_KEY=ccf_omd_ps_app_1,0oa19ugf6hR0n8NF94x7

```

If the server requires authentication, python client code using ADBC FlightSQL driver will look like this.

```
import adbc_driver_flightsql
import adbc_driver_flightsql.dbapi

location = "grpc+tcp://localhost:32010"
query = (
	"SELECT * FROM FULL_DEMO_L1.TRD "
	"WHERE symbol_name = 'A' "
	"AND start_time = '2003-12-01 00:00:00.000 GMT' "
	"AND end_time = '2003-12-01 15:00:00.000 GMT'"
)
access_token = "my_access_token"

db_kwargs = {adbc_driver_flightsql.DatabaseOptions.AUTHORIZATION_HEADER.value: f"Bearer {access_token}"}

with adbc_driver_flightsql.dbapi.connect(location, db_kwargs=db_kwargs) as conn:

 with conn.cursor() as cursor:
 cursor.execute(query)

 print("Schema description:")
 for desc in cursor.description:
 print(f" Name: {desc[0]}")
 print(f" Type: {desc[1]}")

 print("----")
 table_rows = cursor.fetch_arrow_table()
 print(f"Read one chunk: {len(table_rows)} rows")
 for row in table_rows:
 print(row)

```
