---
name: TickBlocks
kind: reference
category: Guide
source: ep_guide/EP/TickBlocks.htm
---

# TickBlocks

Table of contents

Introduction

Limitations

Configurations

List of EPs that support tick blocks.

MERGE EP

# Introduction

Some EPs are able to handle a block of ticks at a time, as opposed to one tick at a time, which might give performance improvements as it reduces the cost of per-tick calls for passing a tick between EPs. Currently only limited number of EPs support blocks, for most of other EPs, we implicitly convert a block back into individual ticks before passing those ticks into such EP. As a tick block consists of columns (vectors of values for different fields), dbs with column storage are more likely to benefit block processing.

# Configurations

See the description of **Enable tick block support** query property in query_properties.html, as well as descriptions of **PERF.ENABLE_TICK_BLOCK_SUPPORT** and PERF.ENABLE_PARTIAL_TICK_BLOCK_PROCESSING in config_variables.html. In case if neither of those parameters is set explicitly, block processing is applied only if the query is not a CEP query, and every EP in the query is among the below listed EPs that provide explicit support for block processing.

# Limitations

Following restrictions apply for block processing:

- Only historical queries against daily archives and with a single input branch can receive ticks from db as blocks.
- To receive ticks in blocks query also should not contain [DECLARE_STATE_VARIABLES](../DECLARE_STATE_VARIABLES.md) and any of order book aggregation EPs. Otherwize an exception will be thrown.

# List of EPs that support tick blocks

Following [Aggregations](Aggregations.md) support block processing.

- [AVERAGE](../AVERAGE.md)
- [COMPUTE](../COMPUTE.md)
- [CORRELATION](../CORRELATION.md)
- [FIRST](../FIRST.md)
- [FIRST_TICK](../FIRST_TICK.md)
- [HIGH](../HIGH.md)
- [HIGH_TICK](../HIGH_TICK.md)
- [HIGH_TIME](../HIGH_TIME.md)
- [LAST](../LAST.md)
- [LAST_TICK](../LAST_TICK.md)
- [LAST_TIME](../LAST_TIME.md)
- [LIMIT](../LIMIT.md)
- [LOW](../LOW.md)
- [LOW_TICK](../LOW_TICK.md)
- [LOW_TIME](../LOW_TIME.md)
- [MEDIAN](../MEDIAN.md)
- [STDDEV](../STDDEV.md)
- [SUM](../SUM.md)
- [TW_AVERAGE](../TW_AVERAGE.md)
- [VARIANCE](../VARIANCE.md)
- [VWAP](../VWAP.md)

Following [Filters](Filters.md) support block processing.

- [WHERE_CLAUSE](../WHERE_CLAUSE.md)
- [TRD_VS_MID](../TRD_VS_MID.md)
- [TRD_VS_QUOTE](../TRD_VS_QUOTE.md)
- [TIME_FILTER](../TIME_FILTER.md)
- [UPTICK](../UPTICK.md)
- [VALUE_COMPARE](../VALUE_COMPARE.md)
- [VALUE_PRESENT](../VALUE_PRESENT.md)
- [VOLUME_LIMIT](../VOLUME_LIMIT.md)
- [REGEX_MATCHES](../REGEX_MATCHES.md)
- [BYTE_PRESENT](../BYTE_PRESENT.md)
- [CHARACTER_PRESENT](../CHARACTER_PRESENT.md)
- [INTERCEPT_HEARTBEATS](../INTERCEPT_HEARTBEATS.md)
- [INTERCEPT_DATA_QUALITY](../INTERCEPT_DATA_QUALITY.md)
- [INTERCEPT_SYMBOL_ERRORS](../INTERCEPT_SYMBOL_ERRORS.md)
- [SHOW_INITIALIZATION_TICKS](../SHOW_INITIALIZATION_TICKS.md)
- [CORRECT_TICK_FILTER](../CORRECT_TICK_FILTER.md)

The following EPs also support block processing.

- [ADD_FIELD](../ADD_FIELD.md)
- [ADD_FIELDS](../ADD_FIELDS.md)
- [JOIN](../JOIN.md)
- [MERGE](../MERGE.md)
- [UPDATE_FIELD](../UPDATE_FIELDS.md)
- [UPDATE_FIELDS](../UPDATE_FIELDS.md)
- [RENAME_FIELDS](../RENAME_FIELDS.md)
- [CREATE_TICK_BLOCKS](../CREATE_TICK_BLOCKS.md)
- [MID](../MID.md)
- [PASSTHROUGH](../PASSTHROUGH.md)
- [PER_TICK_SCRIPT](../PER_TICK_SCRIPT.md)
- [TABLE](../TABLE.md)
- [TICK_GENERATOR](../TICK_GENERATOR.md)

# MERGE EP

A time-ordered [MERGE](../MERGE.md) has to emit its ticks sorted by timestamp, while each of its inputs delivers whole blocks that overlap in time with the blocks of the other inputs. It therefore holds the blocks it receives and releases only those ticks that no tick still to arrive on another input can precede; whatever remains held is released once all inputs are done. Short released runs are coalesced into larger output blocks, so the blocks a merge produces do not correspond one-to-one to the blocks it received.

The fields that IDENTIFY_INPUT_TS adds (SYMBOL_NAME, TICK_TYPE, and the like) become additional columns of the output block. The inputs are not required to share a schema: every block is released under the tick descriptor it was received with.

The cases in which MERGE processes blocks as individual ticks instead are listed in [MERGE](../MERGE.md).
