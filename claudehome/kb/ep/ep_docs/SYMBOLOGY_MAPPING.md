---
name: SYMBOLOGY_MAPPING
kind: event_processor
category: Other.
source: ep_guide/EP/SYMBOLOGY_MAPPING.htm
---

# SYMBOLOGY_MAPPING

**Type:** Other.

**Description:** Shows symbology mapping information for specified security(ies) stored in the reference database. Input (source) symbology is taken from the input symbol, if it has a symbology part in it (e.g., RIC::REUTERS::MSFT), or defaults to that of the input database, which is specified in the locator file.

This event processor must be an input node of the graph, since it generates ticks.

Python class name: SymbologyMapping

**Input:** None

**Output:** A time series of ticks.

**Parameters:**

- **DEST_SYMBOLOGY** (string)

A mandatory parameter specifying the destination symbology for symbol translation.

**Example:**

SYMBOLOGY_MAPPING(DEST_SYMBOLOGY='OID')

**Access control:** We can prevent symbol translation to certain symbologies by specifying a comma-separated list of symbologies for DISALLOWED_TARGET_SYMBOLOGIES restriction in MISCELLANEOUS_RESTRICTIONS.

```
<MISCELLANEOUS_RESTRICTIONS>
 <restr id="DISALLOWED_TARGET_SYMBOLOGIES" symbologies="">
	<allow role="role1" symbologies="SYMBOLOGY1,SYMBOLOGY2">
 </restr>
</MISCELLANEOUS_RESTRICTIONS>
```

In this example users in role1 won't be able to perform translation into SYMBOLOGY1 and SYMBOLOGY2, no restrictions for users of other roles.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: DB, symbol, symbology, metadata, ref data, reference, stored
