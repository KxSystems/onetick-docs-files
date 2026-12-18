---
name: CREATE_TICKS_FROM_MATRIX
kind: event_processor
category: Transformer
source: ep_guide/EP/CREATE_TICKS_FROM_MATRIX.htm
---

# CREATE_TICKS_FROM_MATRIX

**Type:** Transformer

**Description:** Modifies the input tick series by splitting the specified matrix fields into lower dimensional pieces, each becoming separate tick.

Python class name: CreateTicksFromMatrix

**Input:** A time series of ticks, that contains matrix field(s).

**Output:** A time series of ticks.

**Parameters:**

- **FIELDS** - The name of the matrix fields that should be split.
- **DIMENSIONS_TO_REDUCE** - The number of dimensions of the input matrix that will be reduced. For example, if 1 is specified and the input field contains 3-dimensional matrices, the output will be 2-dimensional matrices.

**Example:**

See MATRICES_EXAMPLES.otq.

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: matrix
