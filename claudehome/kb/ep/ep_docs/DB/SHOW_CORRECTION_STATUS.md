---
name: SHOW_CORRECTION_STATUS
kind: event_processor
category: Other
source: ep_guide/EP/DB/SHOW_CORRECTION_STATUS.htm
---

# SHOW_CORRECTION_STATUS

**Type:** Other

**Description:** When correction EP's (DB/UPDATE, DB/DELETE, DB/INSERT_ROW, DB/INSERT_DATA_QUALITY_EVENT) are executed against an in-memory database and do not return an immediate outcome (because memory loader is either not running or does not get to apply the correction within the specified time frame), this event processor can later be used to check the result.

Python class name: DbShowCorrectionStatus

**Input:** None

**Output:** A single tick with the following fields:

- **NUM_AFFECTED_ROWS**

The number of rows affected by the correction

- **STATUS**

The status of the operation. Possible values are *SUCCESS*, *FAILURE* and *IN_PROGRESS*

- **OPERATION_ID**

The operation ID (basically the same as the input param)

- **ERROR_MESSAGE**

The error message, in case the correction has failed

- **MESSAGE_TIMESTAMP**

The time at which the correction operation was completed

- **PROCESS_TYPE**

The type of the process that has applied the correction. At the moment the only possible value is *MEMORY LOADER*

- **PROCESS_HOST**

Host name of the process that has applied the correction.

- **EXECUTABLE_PATH**

Path of the executable that has applied the correction.

**Parameters:**

- **OPERATION_ID**

The operation ID, returned by the corresponding correction EP.

[Other processors](../_reference/OtherProcessors.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Tick.Edit, operation id, database
