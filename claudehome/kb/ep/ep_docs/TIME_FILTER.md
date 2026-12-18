---
name: TIME_FILTER
kind: event_processor
category: Filter
source: ep_guide/EP/TIME_FILTER.htm
---

# TIME_FILTER

**Type:** Filter

**Description:** Propagates ticks if their timestamp falls within a range between the **START_TIME** and **END_TIME** parameters of the filter, for a specified **TIMEZONE** parameter.

Python class name: TimeFilter

**Input:** A time series of ticks.

**Output:**A time series of ticks.

**Parameters:** See the [parameters common to many filters](_reference/FilterParams.md) section.

- [**DISCARD_ON_MATCH**](_reference/FilterParams.md) (Boolean)
- **START_TIME** (HHMMSSmmm or HH:MM:SS[.mmm])
 Default: 0
- **END_TIME** (HHMMSSmmm or HH:MM:SS[.mmm])

To filter ticks for an entire day, this parameter should be set to 24:00:00.000.
 Default: 0

- **TIMEZONE**

Time zone of **START_TIME** and **END_TIME**.
 Default: GMT

- **DAY_PATTERNS** (string)

A comma-separated list of patterns that determines days for which the ticks can be propagated.

A tick can be propagated if its date matches one or more of the patterns. Three supported pattern formats are:

 - **Format1:** month.week.weekdays, 0 month means any month, 0 week means any week, 6 week means the last week of the month for a given weekday(s), weekdays are digits for each day, 0 being Sunday.
 - **Format2:** month/day, 0 month means any month.
 - **Format3:** year/month/day, 0 year means any year, 0 month means any month.

The query get_patterns (CSV_FILE_LISTING) is used to read files containing DAY_PATTERNS and substitutes the parameters (see Event Processor Parameters).

The parameter DAY_PATTERNS can become long if particular dates for which ticks should be filtered/propagated are listed.
 In this case, it is recommended to save the dates in an ASCII file and substitute the DAY_PATTERN parameter by eval, which will call a separate query to read a file:

DAY_PATTERNS = eval("THIS::get_pattern").PATTERN

which implies that the current OTQ contains a query get_pattern that returns a single field, PATTERN, that contains all holiday patterns.
You can also use [?THIS_DIR?](_reference/EvalStatements.md) to refer to queries in other OTQ files in the same directory.

Some practical examples include the following:

 - Every May 1 each year:

5/1

 - Every first Monday of July:

7.1.1

 - Every last Thursday of November:

11.6.4

 - All workdays (ignoring holidays)

0.0.1,0.0.2,0.0.3,0.0.4,0.0.5

- **END_TIME_TICK_MATCHES** (Boolean)

If set to true, a tick with timestamp hour/minute/second of which matches the value of END_TIME is considered to belong to the time interval between START_TIME and END_TIME. 
 Default: false

**Note:** If **START_TIME** is greater than **END_TIME**, then **END_TIME** is considered to be the time of the next day.

**Examples:** Only keep ticks that arrived between 10 am and 2 pm New York time:

TIME_FILTER (100000000,140000000,EST5EDT,false)

To eliminate weekends from a data range, set DAY_PATTERNS to 0.0.06 and DISCARD_ON_MATCH to "true."

TIME_FILTER (true,0,240000000,,"0.0.06")

See time_filter_holidays.otq and the TIME_FILTER example in FILTER_EXAMPLES.otq.

 Also see the corresponding [MATCHES_TIME_FILTER built-in function](_reference/BuiltIn.md)

[Filters](_reference/Filters.md)

[Catalog of built-in event processors](_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](_reference/BuiltIn.md)

Tags: Tick.Edit, logical, start, time, end, timestamp, timezone
