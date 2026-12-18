---
name: READ_FROM_URL
kind: event_processor
category: Other
source: ep_guide/EP/OMD/READ_FROM_URL.htm
---

# READ_FROM_URL

**Type:** Other

**Description:** Reads data from arbitrary web sites and propagates the resulting set of tuples as a time series of ticks. A time series is generated for every symbol of the graph/chain query. The whole content of a website is propagated as a single tick if no separator is specified and the maximum output chunk size is 0. The timestamps of all ticks are equal to the query start time.

To enable this feature, please add the following line to the one_tick_config file:

LOAD_READ_FROM_URL_UDF=true

Python class name: Omd_readFromUrl

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **URL** (string)

URL of a website, from where we are going to read data.

- **MAX_OUTPUT_CHUNK_SIZE** (integer)

Amount of data (in bytes) that will be carried in a single output tick.

Default: 0. In this case, all data between separators are delivered in a single tick.

- **SEPARATOR** (string)

If a separator character is specified, a new chunk is created after each continuous sequence of a separator character.

- **REQUEST_HEADER_FIELDS** (string)

Name and value pairs of HTTP request header fields with the following form:

```
FIELD_1=VALUE_1, FIELD_2=VALUE_2, … ,FIELD_N=VALUE_N
```

- **HTTP_METHOD** (string)

Default: GET. HTTP method type for request

Currently the following HTTP request types are supported:

 - **POST**

Do a POST HTTP request.

 - **PUT**

Do a PUT HTTP request.

 - **GET**

Do a GET HTTP request.

 - **HEAD**

Do a HEAD HTTP request.

- **REQUEST_BODY** (string)

Body text for request. Allowed only for POST and PUT.

- **IP_V6_CONNECTION_WAIT_TIME_MSEC** (integer)

Head start for ipv6 for happy eyeballs.

Default: 0.

**Usage example:** OMD::READ_FROM_URL(URL="http://examplehost.com/post",REQUEST_HEADER_FIELDS="Content-type=application/json,Content-length=100,HTTP_METHOD=POST,REQUEST_BODY=TEST_DATAAAA)

Authentication: REQUEST_HEADER_FIELDS can be used for authentication, as shown in the example below that uses OAuth authentication:

REQUEST_HEADER_FIELDS: Authorization=Bearer ${accessToken}

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Data.Access, URL, WEB, query, external, source
