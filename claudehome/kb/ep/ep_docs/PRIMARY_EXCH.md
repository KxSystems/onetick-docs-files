---
name: PRIMARY_EXCH
kind: event_processor
category: Filter
source: ep_guide/EP/PRIMARY_EXCH.htm
---

# PRIMARY_EXCH

**Type:** Filter

**Description:** Propagates the tick if its exchange is the PRIMARY exchange of the security. The primary exchange information is supplied through the Reference Database. It expects the security level symbol (IBM, not IBM.N) and works for both types of databases - whether built as composite or by exchange.

For composite databases **it can be anywhere in the graph**. It works by looking for a field called **EXCHANGE** and filtering out ticks where the field does not match the primary exchange for the security.

For exchange-based databases it **has to be the first node on the graph**. It works by simply replacing the security symbol with the exchange-based symbol (e.g. IBM with IBM.N).

Python class name: PrimaryExch

**Input:** A time series of ticks

**Output:** A time series of ticks

**Parameters:**

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)

**Examples:** Only keep ticks from the primary exchange:

PRIMARY_EXCH ()

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, primary, exchange, screen, filter
