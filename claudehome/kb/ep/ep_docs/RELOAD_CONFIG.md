---
name: RELOAD_CONFIG
kind: event_processor
category: Other
source: ep_guide/EP/RELOAD_CONFIG.htm
---

# RELOAD_CONFIG

**Type:** Other

**Description:** Forces the server to reload its configuration specified by the CONFIG_TYPE parameter.
 If access control and remote monitoring are enabled on the server, then the CONFIG_CHANGE permission should be enabled for the user.

Previously, this EP was called REREAD_CONFIG. Queries that use the old name will still function correctly.

Python class name: ReloadConfig

**Input:** None

**Output:** A single tick with RESULT field.
 If succeeded, a single tick with a field RESULT=0 is propagated, otherwise an exception is thrown.

**Parameters:**

- **CONFIG_TYPE** (LOCATOR, MAIN_CONFIG, ACCESS_LIST)

Specifies the configuration to reload.
 Default value is LOCATOR.

**Example:**

```
RELOAD_CONFIG(CONFIG_TYPE=ACCESS_LIST)
```

will force the server to reload its access control file.

See the RELOAD_CONFIG example in OTHER_EXAMPLES.otq.

[Other processors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
