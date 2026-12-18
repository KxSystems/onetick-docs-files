---
name: SHOW_QUERY_PROPERTIES
kind: event_processor
category: Other
source: ep_guide/EP/SHOW_QUERY_PROPERTIES.htm
---

# SHOW_QUERY_PROPERTIES

**Type:** Other

**Description:** This EP extracts the properties of an OTQ query.

SHOW_QUERY_PROPERTIES must be the first (that is to say, the source) EP on the graph.

Python class name: ShowQueryProperties

**Input:** OTQ query

**Output:** OTQ query properties

**Parameters:**

- **QUERY_NAME** (string)

Specifies the OTQ query, the properties of which must be shown. The following format should be used:

<OTQ_FILENAME>::<QUERY_NAME>

- **PROPERTY** (enumerated type)

Specifies the information that should be returned from the OTQ query. Possible properties are:

 - **QUERY_PARAMETERS** - Gets parameters for the corresponding OTQ query
 - **OUTPUT_SCHEMA** - Gets the output schema(string FIELD_NAME, string FIELD_TYPE, long FIELD_SIZE) for the corresponding OTQ (see also, **REQUIRE_OUTPUT_PROTOTYPE** parameter)
 - **QUERY_PROPERTIES** - Gets properties for the corresponding OTQ query (start time, end time, timezone, batch size, etc.)
 - **SYMBOL_LIST** - Gets unbound symbol list for the corresponding OTQ query
 - **QUERY_DESCRIPTION** - Gets description for the corresponding OTQ query

Default: QUERY_PARAMETERS

- **REQUIRE_OUTPUT_PROTOTYPE** (Boolean)

If set to TRUE, schemas of only those queries are returned which end with TABLE EP. When a query doesn't end with TABLE EP that query needs to be executed to determine its actual schema. To allow execution specify FALSE for this parameter. Note, that executing a query potentially takes very long time.
 Default: TRUE

- **RESOLVE_OTQ_PARAMETERS** (Boolean)

If set to TRUE, OTQ parameters of the queries are resolved and their values are placed, otherwise parameters are not resolved. This works for all properties except for OUTPUT_SCHEMA.
 Default: TRUE

- **SHOW_QUERY_PARAMETER_DESCRIPTIONS** (Boolean)

If set to TRUE, descriptions of query parameters are fetched. This works only for QUERY_PARAMETERS.
 Default: FALSE

**Examples:** Shows parameters for TICK_GENERATOR.otq::Graph_1 query:

SHOW_QUERY_PROPERTIES(QUERY_NAME="OTHER_EXAMPLES.otq::SHOW_EP_LIST",PROPERTY=SYMBOL_LIST)

See the SHOW_QUERY_PROPERTIES example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: OTQ, properties, parameters, schema
