---
name: EXECUTE_EXPRESSIONS
kind: event_processor
category: Transformer
source: ep_guide/EP/EXECUTE_EXPRESSIONS.htm
---

# EXECUTE_EXPRESSIONS

**Type:** Transformer

**Description:** Executes a group of expressions.

Python class name: ExecuteExpressions

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **EXPRESSIONS** (string)

A mandatory parameter in the following form: EXPR_1;EXPR_1;…;EXPR_N, where EXPR_1,…,EXPR_N are expressions as described below.

Expressions used in this EP usually involve calling UD functions having user defined types (see [User defined types](_reference/StateVariables.md)) in their argument list.

Expressions used in the **EXPRESSIONS** parameter are  [logical expression](_reference/LogicalExpressions.md).

**Examples:**

EXECUTE_EXPRESSIONS (EXPRESSIONS="STATE::MATRIX1.MULTIPLY(2.0)")

[Transformers](_reference/Transformers.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

[Logical expressions](_reference/LogicalExpressions.md)
