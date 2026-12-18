---
name: SET_APPLICATION_NAME
kind: event_processor
category: Other
source: ep_guide/EP/SET_APPLICATION_NAME.htm
---

# SET_APPLICATION_NAME

**Type:** Other

**Description:** Sets the application name for the query that will be used in OT entitlement module for logging.

Python class name: SetApplicationName

**Input:** A time series of ticks.

**Output:** A time series of ticks.

**Parameters:**

- **APPLICATION_NAME** (string)

The application name.

Overriding application name isn't allowed, so either the query should contain only one instance of SET_APPLICATION_NAME EP, of the values of APPLICATION_NAME parameter should be the same.

**Examples:**

SET_APPLICATION_NAME(APPLICATION_NAME=app_name)
