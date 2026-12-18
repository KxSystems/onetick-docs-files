---
name: CAPTURE_REPLAY_OT_EVENTS
kind: event_processor
category: Other
source: ep_guide/EP/CAPTURE_REPLAY_OT_EVENTS.htm
---

# CAPTURE_REPLAY_OT_EVENTS

**Type:** Other

**Description:** Writes all the callbacks to a binary file. After which, in the case of an error, it can find the problematic symbol leading to an error or a crash. Also, it can replay the callbacks from that file for any given symbol.

Python class name: CaptureReplayOtEvents

**Input:** A time series of ticks

**Output:** A time series of ticks

**Parameters:**

- **OPERATION_MODE** (string)

Specifies the operational mode of the EP:

 - RECORD - Writes all callbacks to a file.
 - FIND_PROBLEMATIC_SYMBOL - Outputs the symbol that should be set in the non-bound symbols list to reproduce the issue. In this mode, the event processor cannot have a destination event processor; route its output directly to the query's output.
 - REPLAY_PROBLEMATIC_SYMBOL - Propagates all callbacks in the file for that symbol. In this mode, the non-bound symbols list must contain only one symbol or it must be empty.

Default: RECORD

- **RECORDED_DATA_FILE** (string)

The path to the file to write to (for the RECORD mode) or to read from (for the REPLAY_PROBLEMATIC_SYMBOL and FIND_PROBLEMATIC_SYMBOL modes).

**Notes**:

In RECORD mode, it can have only one input. In REPLAY mode, it is a data source and cannot have any input. Its destination EP cannot have another input in all modes.

**Examples**:

In this example, CAPTURE_REPLAY_OT_EVENTS writes callbacks to D:\CaptureReplayOtEvents\output.txt:

CAPTURE_REPLAY_OT_EVENTS ("RECORD", "D:\CaptureReplayOtEvents\\output.txt")

In this example, CAPTURE_REPLAY_OT_EVENTS replays all callbacks for the non-bound symbol from D:\CaptureReplayOtEvents\output.txt:

CAPTURE_REPLAY_OT_EVENTS ("REPLAY_PROBLEMATIC_SYMBOL", "D:\CaptureReplayOtEvents\\output.txt")

In this example, CAPTURE_REPLAY_OT_EVENTS returns the symbol that leads to an error for the recorded data in D:\CaptureReplayOtEvents\output.txt:

CAPTURE_REPLAY_OT_EVENTS ("FIND_PROBLEMATIC_SYMBOL", "D:\CaptureReplayOtEvents\\output.txt")

See the examples in capture_replay_ot_events.otq.

[OtherProcessors](_reference/OtherProcessors.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)
