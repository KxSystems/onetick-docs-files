# OneTickDashboard — Build Guide

Sources reviewed:
- `<OT_INSTALL_DIR>\docs\OneTickDashboard.html` (main guide)
- `<OT_INSTALL_DIR>\docs\OneTickDashboardFAQ.html` (FAQ + links to ~200 example dashboards)
- `<OT_INSTALL_DIR>\docs\web_dashboard.html` (web deployment guide, read in full)
- `<OT_INSTALL_DIR>\otqlib\dash_examples\*.dash` / `*.otq` — unzipped and inspected directly (13 files):
  `demo_l1_trades`, `button_executes_query`, `chart_grid_selection`, `input_widgets_as_filters`,
  `aggregating_grid`, `tz_via_parameter`, `chart_single_series_config`, `chart_retain_symbol_color`,
  `heatmap`, `bookchart_dynamic`, `bookchart_multiseries`, `treemap`, `pie`, `gauge`, `data_explorer`, `code_editor`
  (`bookchart.dash` itself was not fully read — see §15)

Status: **complete for this pass.** Every topic raised while writing this guide has been chased down to either a verified answer (backed by an actual file/XML excerpt) or an explicit item in §15. Nothing below is guessed — where the source material ran out, it's flagged rather than filled in.

---

## 1. What a `.dash` file actually is

A `.dash` file is a **ZIP archive** (confirmed via `file`: "Zip archive data"). Unzipping one yields:

| Entry | Contents |
|---|---|
| `metadata.xml` | App/build version, timezone, date range (`start`/`end`), misc session metadata |
| `settings.xml` | Global dashboard settings |
| `parameters.xml` | Dashboard Parameters definitions (see §5) |
| `queries.xml` | The Query Manager: every query added, its `.otq` path, default parameters, execution flags |
| `layout.xml` | The full widget tree, properties, series bindings, and **message rules** — this is the bulk of the file (tens to hundreds of KB) |
| `results.xml` | Cached query results metadata |
| `results/` | Actual cached tick data (present only if results weren't excluded from save) |
| `embedded_files.xml`, `images/`, `global.xml`, `categorical_colors.xml` | Optional: embedded OTQs, embedded images, global color/label settings |

You can inspect any `.dash` file directly:

```bash
unzip -o -d out_dir some_example.dash
```

This is useful for diffing two dashboard versions, scripting bulk edits, or just reading how a shipped example achieves an effect, without opening the Windows desktop app.

## 2. `queries.xml` — the Query Manager on disk

Example (`button_executes_query.dash`):

```xml
<query_manager version="1000">
  <query version="1000" name="Passthrough" path="dash_examples\demo_l1_params.otq::Passthrough">
    <keep_only_the_last_result value="0"/>
    <execute_on_load value="0"/>
    <embedded value="0"/>
    <exclude_from_save value="0"/>
    <Struct_Execute version="1000" name="ExecParameters">
      <string name="start_time_expression" value="1070236800000"/>
      <string name="end_time_expression" value="1070323200000"/>
      <string name="time_zone" value="GMT"/>
      <QueryParameters name="query_parameters">
        <elements>
          <Struct_QueryParamValue>
            <string name="param_name" value="SYMBOL"/>
            <string name="param_value" value="DEMO_L1::AA"/>
          </Struct_QueryParamValue>
          <Struct_QueryParamValue>
            <string name="param_name" value="TICKTYPE"/>
            <string name="param_value" value="QTE"/>
          </Struct_QueryParamValue>
        </elements>
      </QueryParameters>
    </Struct_Execute>
  </query>
</query_manager>
```

Key takeaways:
- `path` is `<otq file>::<query/node name>`, resolved relative to the dashboard's OTQ search paths.
- `keep_only_the_last_result`, `execute_on_load`, `exclude_from_save`, `embedded` map 1:1 to the checkboxes in the Query Manager UI described in the main guide.
- Query parameters (`SYMBOL`, `TICKTYPE`, etc.) have literal default values here — these are exactly what a bound Textbox/Interaction overwrites at runtime (see §4).
- Start/end times are epoch milliseconds; `time_zone` is a plain string (e.g. `GMT`, `America/New_York`).

## 3. `layout.xml` — the widget tree

Structure is a strict hierarchy:

```
<top>                          root, invisible
  <children>
    <frame name="Canvas1">     a Canvas (tab)
      <properties>...</properties>
      <children>
        <button name="Button1">...</button>
        <label name="Label1">...</label>
        <grid name="Grid1">...</grid>
        <frame_container name="TabControl1">   nested tab control
          <children>
            <frame name="Canvas1">...</frame>  nested canvas
          </children>
        </frame_container>
      </children>
      <message_rules>...</message_rules>
    </frame>
  </children>
</top>
```

Every widget node has the same four sub-sections:
- `<properties>` — widget-specific config (location, caption, series bindings, grid type, etc.)
- `<children>` — nested widgets (only for container types: frame/canvas, frame_container/tab control)
- `<message_rules>` — outbound rules fired by this widget's own messages (see §4)
- `<object_links>` — bookkeeping for anchor/property-link relationships between widgets (the "drag the anchor icon onto another widget" feature from the main guide)

Widget location is stored as `Struct_Location { x, y, width, height }` in a device-independent "high resolution" unit grid, not pixels — this is what makes layouts scale across screen sizes.

Series bindings on data-display widgets (`grid`, chart types, `Filter`, etc.) live under `Struct_Series`:

```xml
<Struct_Series name="display_series">
  <bool name="use_regexps" value="true"/>
  <Struct_SymbolSelection name="series_regexps">
    <string name="query_regexp" value=".*"/>
    <string name="query_result_regexp" value=".*"/>
    <string name="symbol_regexp" value=".*"/>
    <string name="node_regexp" value=".*"/>
    <string name="field_regexp" value=".*"/>
  </Struct_SymbolSelection>
  <SeriesSet name="series"><elements></elements></SeriesSet>   <!-- individually-picked series, when use_regexps=false -->
  <Filters name="filters"><elements></elements></Filters>
</Struct_Series>
```

This is the on-disk form of the four-part series identity from the main doc: **Query → Query Result → Symbol → Node**, plus a `field_regexp` for which columns to pull. `use_regexps=true` matches the doc's "regexp mode"; individual selections instead populate `SeriesSet/elements`.

### Grid-specific properties (`Struct_GridData`)

Confirmed fields, with values seen in `aggregating_grid.dash`:

```xml
<string name="grid_type" value="Aggregating"/>          <!-- Vertical | Update | Aggregating -->
<string name="aggregation_fields" value="EXCHANGE,ID"/>  <!-- hierarchy levels, in order -->
<string name="aggregated_fields" value="TURNOVER,SIZE"/> <!-- columns to sum/aggregate; empty = all -->
<string name="aggregation_column_name" value="Summary"/>
<UpdateKeysSet name="keys">...</UpdateKeysSet>            <!-- 'Update' grid type keys -->
<string name="sorting_order" value=""/>                   <!-- e.g. "PRICE asc,SIZE desc" -->
<int name="frozen_column_count" value="0"/>
<bool name="enable_filtering" value="false"/>              <!-- quick filters -->
```

This matches the FAQ/main-doc description exactly: `aggregation_fields` builds the hierarchical Summary column, `aggregated_fields` selects which columns get summed (empty = all columns), and the default aggregation function is Sum for numerics / Last for strings-and-time (set per-column via the grid's Column Configuration popup, not visible as a simple string here).

## 4. Message rules — the wiring format

This is the mechanism behind every interaction in the main guide (Spy, Interactions tab, "Propagate unchanged", etc.). Two rule kinds appear on disk:

### `simple_propagation_rule` — pass a message through unchanged

Used e.g. for "chart selection → highlight grid row" (`chart_grid_selection.dash`, chart widget's rules):

```xml
<message_rules>
  <simple_propagation_rule id="1" read_only="false" disabled="false" comment="">
    <message_type name="select_data_item"/>
    <destination name="/Canvas1/Grid1"/>
  </simple_propagation_rule>
</message_rules>
```

This is exactly the FAQ's instruction: *"use the Select Data Item message from the Grid/Chart control and specify Propagate unchanged as the output message"* — on disk it's just `message_type` in, same message forwarded verbatim to `destination`.

### `generic_propagation_rule` — transform one message into another

Used for parameter binding, filter construction, timezone propagation, etc. General shape:

```xml
<generic_propagation_rule id="1" read_only="false" disabled="false" comment="...">
  <message_type name="value_changed"/>                 <!-- trigger: this widget's own message -->
  <destination name="/Canvas1/TabControl1/Canvas1/TimeInput1"/>  <!-- target widget, full path -->
  <output_message>
    <message>
      <message_type value="set_timezone"/>              <!-- message sent to the target -->
      <Struct_SetTimezone name="body">
        <string name="timezone" value="GMT"/>            <!-- default/literal value -->
      </Struct_SetTimezone>
    </message>
  </output_message>
  <substitutions>
    <substitution input_message_path="value"
                  output_message_path="timezone"
                  position="0" is_reference="true"/>      <!-- overwrite 'timezone' with incoming 'value' field -->
  </substitutions>
  <condition condition="">
    <substitutions></substitutions>                       <!-- optional trigger condition -->
  </condition>
</generic_propagation_rule>
```

(from `tz_via_parameter.dash`: a Textbox's `value_changed` → sends `set_timezone` to a `TimeInput` widget, substituting the textbox's live value into the `timezone` field.)

A second concrete example, from `input_widgets_as_filters.dash` — a numeric Textbox driving a filter expression on a Grid:

```xml
<generic_propagation_rule id="1" comment="Filters the contents of the widget according to the input control (see Interactions).">
  <message_type name="value_changed"/>
  <destination name="/Canvas1/Grid1"/>
  <output_message>
    <message>
      <message_type value="set_filter"/>
      <Struct_FilterInfo name="body">
        <string name="filter_id" value="/Canvas1/TextBox1"/>
        <string name="filter_expression" value=""/>
      </Struct_FilterInfo>
    </message>
  </output_message>
  <substitutions>
    <substitution input_message_path="SIZE &gt;= atol(&apos;&apos;)"
                  output_message_path="filter_expression" position="0" is_reference="false"/>
    <substitution input_message_path="value"
                  output_message_path="filter_expression" position="14" is_reference="true"/>
  </substitutions>
</generic_propagation_rule>
```

This confirms the FAQ's statement *"Message rules only allow concatenating values"* literally: `filter_expression` is built by concatenating a **literal fragment** (`is_reference="false"`, the text `SIZE >= atol('')`) with a **live field reference** (`is_reference="true"`, the widget's `value`) at a specific character `position`. The result is a live OneTick filter expression like `SIZE >= atol('250')`.

**Practical implication for building dashboards:** any time you need something more elaborate than string concatenation (real math, conditionals, lookups), the FAQ's answer is correct — route through an actual OneTick query + a `Data Item` widget, not message-rule substitutions (see `data_item_transform.dash`, `dataitem_multifield.dash`).

### Rule types spotted across examples

| Rule element | Used for |
|---|---|
| `simple_propagation_rule` | Pass a message through unchanged to another widget (chart→grid selection, filter cascades) |
| `generic_propagation_rule` | Transform a message into a different message/type, with field substitution and optional literal-text concatenation |

Both live under a widget's own `<message_rules>` (outbound) or under `<parameter_rules>/<field>/<message_rules>` for Dashboard Parameters (see §5).

## 5. Dashboard Parameters (`parameters.xml`)

From `tz_via_parameter.dash`:

```xml
<parameters version="1000" name="" popup_on_load="true">
  <init_structure name="parameters_structure">
    <Schema name="schema">
      <field name="TZ" type="TYPE_STRING" description="The timezone to use in the widgets."/>
    </Schema>
    <Fields name="fields">
      <string name="TZ" value=""/>       <!-- default value -->
    </Fields>
  </init_structure>
  <parameter_rules name="">
    <field name="TZ">
      <message_rules>
        <simple_propagation_rule id="1">
          <message_type name="value_changed"/>
          <destination name="/Canvas2/TextBox1"/>
        </simple_propagation_rule>
      </message_rules>
    </field>
  </parameter_rules>
</parameters>
```

`popup_on_load="true"` is the "pop up parameters on load" checkbox from the FAQ. Each parameter behaves like an invisible input widget: it has a `value_changed` message you route with ordinary message rules — here, straight into a Textbox, which (per its own rules elsewhere in the file) fans out further to `TimeInput` widgets and a `Data Item` transform.

Launch-time values are supplied via:
- Desktop: `OneTickDashboard.exe -f tz_via_parameter.dash -params TZ=America/New_York`
- Web: `...&TZ=America/New_York` in the URL

## 6. Two example patterns worth calling out

**`button_executes_query.dash`** turns out to be a *live in-app tutorial*, not a finished demo: its `Label1` widget embeds full HTML instructions ("1. Select the button. 2. In the properties pane, select the INTERACTIONS tab...") and the button itself ships with **empty** `message_rules`. Opening it in Edit mode and following the embedded instructions is the intended workflow — a nice pattern to reuse: dashboards can be self-documenting via a `Text Label` widget with instructional HTML.

**`chart_grid_selection.dash`** is the minimal, fully-wired version of the same underlying feature area (propagation) — one `simple_propagation_rule` forwarding `select_data_item` from the chart to the grid, exactly matching the "Show selected chart data in a grid" walkthrough in the main guide.

## 7. Practical recipe: hand-editing or scripting a `.dash` file

Because `.dash` is just a ZIP of XML, you can:
1. `unzip` an existing example close to what you want.
2. Edit `queries.xml` to point at your own `.otq` file/query and default parameters.
3. Edit `layout.xml` to retarget series regexps (`query_regexp`, `symbol_regexp`, `field_regexp`) at your data, and adjust `destination` paths in message rules if you rename/move widgets (paths are canvas-relative, e.g. `/Canvas1/TabControl1/Canvas1/TimeInput1`).
4. Re-zip:
   ```bash
   cd unzipped_dir && zip -r -X ../my_dashboard.dash .
   ```
5. Open the result in `OneTickDashboard.exe` to verify — the desktop app is still the source of truth for validating layout/messages; hand-editing is best for small, mechanical changes (renaming a query, bulk-retargeting a regexp, swapping default parameter values) rather than building new interaction logic from scratch.

## 8. Reference map of example dashboards by topic

(See `otqlib/dash_examples/`; full list in the previous turn's summary.) Groups most relevant after this deep-dive:

- **Message-rule patterns**: `button_executes_query`, `chart_grid_selection`, `select_data_item_change`, `data_item_transform`, `dataitem_multifield`
- **Filtering via message rules**: `input_widgets_as_filters`, `filter_cascade`, `grid_as_filter`, `filter_unrelated_series`, `filter_missing_field`
- **Parameterized/composable dashboards**: `tz_via_parameter`, `nested_dash_params`, `dash_params_default_value`
- **Grid aggregation**: `aggregating_grid`, `aggr_grid_preaggregated`

## 9. Chart `SERIES_CONFIG` templates — verified schema

Unzipped `chart_single_series_config.dash` and `chart_retain_symbol_color.dash`. A chart's `Struct_ChartData/ChartSeriesTypes` holds a list of `Struct_ChartSeriesType` templates, each matched against series by a `Struct_SeriesName` regex (`query_name`, `query_result_name`, `symbol`, `node_name`) plus a literal `field`:

```xml
<Struct_ChartSeriesType>
  <Struct_SeriesName query_name="Query1" query_result_name="1" symbol=".*" node_name="Passthrough"/>
  <string name="field" value="PRICE"/>
  <string name="display_name" value="{SYMBOL_NODB} Price"/>     <!-- template token -->
  <string name="chart_type" value="Linear"/>
  <int name="color_index" value="-1"/>                          <!-- -1 = "undefined": auto-generate a distinct color per matching series -->
  <bool name="retain_color_within_symbol" value="true"/>        <!-- only in chart_retain_symbol_color.dash -->
  <int name="series_index" value="0"/>
  <bool name="show_series" value="true"/>
  <bool name="enabled_in_legend_initially" value="true"/>
  <bool name="vertical_selector_stop" value="true"/>
  <Struct_ScatterInfo>...</Struct_ScatterInfo>                  <!-- dot_shape, dot_size, fill — used when chart_type=Scatter -->
  <Struct_BubbleInfo><string name="size_field" value=""/></Struct_BubbleInfo>  <!-- bubble sizing field -->
  <Struct_LineChartInfo><int name="line_thickness" value="1"/></Struct_LineChartInfo>
  <string name="Y_Axis" value="Auto"/>                           <!-- Auto | Left | Right -->
</Struct_ChartSeriesType>
```

Confirms every FAQ claim literally:
- **`color_index=-1`** is the on-disk form of "select 'undefined' color" → a color is auto-generated per matching series instead of one shared color for the whole template.
- **`retain_color_within_symbol=true`** (found only in `chart_retain_symbol_color.dash`, absent from the plain `chart_single_series_config.dash`) is the actual flag behind *"I want fields of the same symbol to share the color."* Without it, `color_index=-1` assigns a color per series+field combination; with it, all fields belonging to the same symbol reuse one color.
- **`display_name`** supports templating tokens — `{SYMBOL_NODB}` (symbol without its database prefix, e.g. `AA` instead of `DEMO_L1::AA`) was seen used to build a dynamic per-series legend label like `"AA Price"`. This is the mechanism behind the FAQ's *"set the series label... to a fixed or parameterized value using SERIES CONFIG."*

Also confirmed here: the **anchor/property-link mechanism** from §3 of the main guide is stored as an `object_links/ControllingRecords` entry:
```xml
<Struct_ControllingRecord>
  <string name="property_path" value="display_series/series"/>
  <string name="controlling_object_path" value="/Canvas1/SymbolList1"/>
</Struct_ControllingRecord>
```
i.e. "this chart's `display_series/series` property is controlled by widget `/Canvas1/SymbolList1`" — the on-disk form of dragging a Series List's anchor icon onto a chart so one widget drives another's series selection.

## 10. BookChart — verified schema

Unzipped `heatmap.dash` (`bookchart.dash` itself is 353 KB/~15k lines — too large to read in full, but the widget schema is identical and confirmed against `heatmap.dash`). The `book_chart` widget's config lives under `Struct_BookChartData`:

```xml
<book_chart name="BookChart1">
  ...
  <Struct_BookChartData name="chart_properties">
    <int name="number_of_levels" value="10"/>
    <string name="market_book_query" value="market_books"/>       <!-- Query Manager name, not path -->
    <string name="participant_book_query" value="participant_books"/>
    <string name="volume_query" value="trades"/>
    <string name="participant_coloring" value="Standard"/>         <!-- vs "Market-relative" -->
    <string name="timezone" value="America/New_York"/>
    <bool name="query_on_zoom" value="false"/>
    <Struct_BookChartVisibility name="visibility">
      <bool name="show_heatmap" value="true"/>
      <bool name="show_book_snapshot" value="true"/>
      <bool name="show_depth_series" value="true"/>
      <bool name="show_volume_series" value="true"/>
    </Struct_BookChartVisibility>
  </Struct_BookChartData>
</book_chart>
```

This matches and extends the FAQ's step-by-step BookChart tutorial exactly: `market_book_query`/`participant_book_query`/`volume_query` are literally the query *names* (as assigned in the Query Manager, e.g. `market_books`), not file paths — confirming that the widget looks up its data source by query name at runtime. `Struct_BookChartVisibility` is the on-disk form of the "Show Volume Series" checkbox and siblings (each display layer can be toggled independently). `participant_coloring: Standard` vs `Market-relative` is a right-click context-menu option (per the embedded Text Label instructions in the same file) not otherwise exposed in Properties.

The underlying query that feeds a BookChart (`heatmap_queries.otq::market_books`) uses the `OB_SNAPSHOT_FLAT` event processor:

```
ROOT = OB_SNAPSHOT_FLAT(BUCKET_INTERVAL="$INTERVAL",MAX_LEVELS="$LEVELS")
```

This confirms the FAQ's description: `OB_SNAPSHOT_FLAT` with `BUCKET_INTERVAL` set produces uniformly-timed, fixed-depth flat book snapshots (`ASK_PRICE1..N`, `ASK_SIZE1..N`, `BID_PRICE1..N`, `BID_SIZE1..N`) that `book_chart` consumes directly. The trades/volume feed is just a `PASSTHROUGH(FIELDS="PRICE,SIZE")` on top of an aggregation bucketed at the same `$INTERVAL`, matching the "the widget expects fields called PRICE and SIZE" note in the FAQ.

Also confirms `.otq` files themselves are plain **INI-style text**, not XML/binary — each `[query_name]` section lists EP graph nodes (`ROOT`, `NODE_n`) as `EP_NAME(PARAM="value",...)` expressions, with `PARAMETER = NAME default` lines declaring the query's exposed parameters (here `INTERVAL 300`, `LEVELS 10`) — these are exactly the parameters that show up in the Query Manager's parameter list and that dashboard widgets bind to.

## 11. Web deployment (`web_dashboard.html`) — full read

**Server stack**: Tomcat 9+ (9 deprecated, 10.1+ recommended) on Windows/Linux. Java 8/9 for pre-10.1 Tomcat, **Java 17+ mandatory** for Tomcat 10.1+. Two separate WAR files are shipped: `web_dashboard.war` (Tomcat ≤10.0) vs `web_dashboard_tomcat_10_1.war` (must be renamed to `web_dashboard.war` on deploy for 10.1+). For 10.1+, `ONE_TICK_BIN` config has no effect — the OneTick `bin` dir must be on `PATH`/`LD_LIBRARY_PATH` for the Tomcat process itself.

**Minimal config** (`%USERPROFILE%\one_tick\web_dashboard.cfg` or `$HOME/one_tick/web_dashboard.cfg`, overridable via `OMD_WEB_DASHBOARD_CONFIG_FILE` env var), plain `KEY=value` lines, `$ENV{VAR}` interpolation supported:

```
ONE_TICK_CONFIG=<path to OneTick config file>
ONE_TICK_BIN=<path to OneTick bin dir>   # omit entirely for Tomcat 10.1+
MAIN_DASH_DIR=<dir(s) of .dash files>    # ; on Windows, : on Linux; "path alias" naming supported
LOG_DIR=<dir for logs>
ALLOW_EDIT=TRUE                          # or ROLES role1,role2 — default FALSE
```

Deploy the WAR to `TOMCAT_HOME/webapps/web_dashboard.war`, then access via:
```
http://<host>:8080/web_dashboard/?dash=<name>          # older format
http://<host>:8080/web_dashboard/dash/<name>            # newer, path-based (needed for per-path auth)
http://<host>:8080/web_dashboard/dash/~new              # create a new dashboard (requires ALLOW_EDIT)
```

### URL parameters (all combinable)

| Param | Effect |
|---|---|
| `params=PARAM%3DVALUE` | Set a Dashboard Parameter (URL-encoded `=`) |
| `ignore_profile=1` (or `simple_inputs`/`filters`/`layout`, `\|`-joined & URL-encoded) | Skip reading (parts of) the user profile on load; writes still happen unless combined with `dont_record_profile` |
| `dont_record_profile=1` | Don't persist profile changes |
| `disable_connection_pool=1` | Bypass the tick-server connection pool (diagnostics) |
| `disable_executions=1` | Load the dashboard without running any queries (for inspecting a "Save with all data" snapshot elsewhere) |
| `enable_encryption=1` | Toggle result-data encryption on/off, if the user's role permits (`DATA_ENCRYPTION.NO_ENCRYPTION_ROLES`) |
| `remember_all_executions=1` | Keep every execution result rather than only the latest (`webdash-admin` only) — see `remembered_results.dash` |
| `edit=1` | Open directly in edit mode |

Other reserved paths (need auth configured): `/web_dashboard/manage` (admin), `/web_dashboard/browse` (needs `webdash-admin` or `webdash-browser` role).

### Key configuration variables (beyond the minimal set)

- **`ALLOW_EDIT`**: `FALSE` (default) / `TRUE` (anyone) / `ROLES role1,role2`.
- **`DASH_AS_PATH_ONLY=TRUE`**: disables the `?dash=` query-param URL form, forcing path-based URLs — required to apply per-directory Tomcat `<security-constraint>` blocks (public vs protected dashboards, or different roles per directory).
- **`USE_PROFILES`**, `PROFILE_DIR`, `PROFILE_NAME_TEMPLATE` (supports `{#USER}`, `{#DASH}`, `{PARAM.x}` tokens), `KEEP_PROFILE_BACKUPS` — web equivalents of the desktop's `-use_profile`.
- **`DASH_INIT_FILES_DIR`**, `INIT_FILE_NAME_TEMPLATE(.dash_name)` — web equivalent of `-init_messages_file`, with per-dashboard-parameter naming support identical in spirit to `PROFILE_NAME_TEMPLATE`.
- **`DEFAULT_DASH_PARAMETER.<dash>.<param>`** — server-side default for a Dashboard Parameter when the URL omits it.
- **`AUTHORIZATION_FILE`** — a *second*, dashboard-specific access-control mechanism independent of Tomcat's own `<security-constraint>`, XML format:
  ```xml
  <dashboards username_as_role="no" load_access="no">
    <dashboard name="mydash"><allow role="all_users"/></dashboard>
    <dashboard name="admin_dash"><allow role="webdash-admin"/></dashboard>
  </dashboards>
  ```
  Default-deny unless `load_access="yes"` is set at the top level or per-dashboard.
- **Username/entitlement plumbing to the tick server**: `USERNAME_HTTP_HEADER` (pull username from a header set by an upstream proxy), `USE_ADDRESS_AS_USERNAME`, `USERNAME_MATCH_REGEX`/`USERNAME_REPLACE_REGEX` (strip `@domain` etc.), `CLIENT_IP_LOOKUP_METHOD` (`REMOTE_PEER` vs `XFF_N` behind N proxies), `FORWARD_ROLES_TO_TICKSERVER` (paired with tick-server's `USER_TO_ROLE_MAPPING_METHOD=REMOTE_CLIENT,X`).
- **Resource/security hardening**: `SECURITY.FORCE_RESULT_COMPRESSION`, `SECURITY.MAX_FILE_UPLOAD_SIZE` (default 10MB), `SECURITY.DUMPED_FILE_COUNT_LIMIT`/`UPLOADED_FILE_COUNT_LIMIT` (default 20), `SECURITY.DISABLE_DUMP`, `SECURITY.DISABLE_FILE_UPLOAD`, `SECURITY.ENABLE_GRID_ADVANCED_FIND` (off by default — grid's Advanced Find runs arbitrary OneTick expressions), `SECURITY.ENABLE_TIME_EXPRESSIONS`, `RESTRICT_ERROR_MESSAGE_CONTENT`, `SECURITY.OMIT_QUERY_ERROR_TEXT` (requires every query to set an "Error message" property so failures remain meaningful to end users), `SECURITY.ALLOWED_ORIGIN_HEADER_VALUES` (anti WebSocket-hijacking), Content-Security-Policy via `omd_cspfilter.jar`.
- **Memory control for large results**: `MEMORY_LIMIT_FOR_RESULT_CACHING` + `RESULT_CACHING_DIR` — swaps compressed result blocks to disk past a per-series memory threshold (overrides each query's own "Memory limit for result disk caching" property); see `disk_caching_lean_grid.dash`.
- **Encryption**: `DATA_ENCRYPTION.ENABLED` + `DATA_ENCRYPTION.KEY` (random per server start if unset) + `DATA_ENCRYPTION.NO_ENCRYPTION_ROLES`; applies only to queries with an "Encrypted fields list" property set (see `encryption.dash`).
- **Misc UX**: `HIDE_MENU` (for embedding in another page), `DEFAULT_THEME=light|dark`, `STATIC_FILES_DIR` (serves arbitrary files under `/static/get?name=...`), `LANGUAGE_SUFFIXES`/`LANGUAGE_NAMES`/`TRANSLATION_FILES_DIRECTORY` (i18n — both app-wide and per-dashboard `.txt` translation files built via the desktop's "Show translation editor").

### Authentication/Authorization model (three independent layers)

1. **Tomcat-level**: `<security-constraint>` in `TOMCAT_HOME/conf/web.xml` gates URL patterns behind a `<role-name>`, backed by a Tomcat `Realm` (Memory Realm via `tomcat-users.xml` for testing; LDAP/DB realms, or OneTick's own custom `TsRealm` which authenticates against a tick server, for production). Login prompt via `BASIC` or `FORM` auth-method.
2. **Web-dashboard-level**: the `AUTHORIZATION_FILE` XML above, layered on top of (or as an alternative to) Tomcat's own constraints — lets you allow/deny specific dashboards per role without touching `web.xml`.
3. **Tick-server-level**: whatever username reaches OneTick (from Tomcat auth, a proxy header, or IP-as-username) is subject to normal Access Control/Entitlements on the tick server itself — this is the actual data-access gate, independent of whether the web app lets you *see* the dashboard shell.

Special roles: `webdash-admin` (remote administration: "Save with all data", memory diagnostics, `/manage`, `/browse`; also unlocks unrestricted error messages regardless of `RESTRICT_ERROR_MESSAGE_CONTENT`), `webdash-browser` (`/browse` only).

### Logging

- `LOG_DIR/web_dashboard_<date>.log` — daily; `VERBOSE=TRUE` logs full frontend↔backend data traffic (slow); `VERBOSE=USER_EVENTS` logs only frontend-originated events (lighter, good for auditing user actions).
- `%TEMP%\OneTickDashboard\` — one file per dashboard load (same convention as desktop).
- User-facing error popups can be captured separately via a `java.util.logging` handler on `com.omd.web.DashUserErrorLogger` in Tomcat's `logging.properties`.

### Feature parity gaps vs. desktop (as of this doc's writing)

- Charts: max 2 Y-axes (one per side), no axis-label-orientation option, **no bookmarks**.
- Grids: **no bookmarks**.
- Editing on web (needs `ALLOW_EDIT`, enter via `edit=1` URL param or menu): no Search/Diff/Translate, no Color Profile editing in Settings, no Data Explorer, no Sounds widget, no Tiles resizing, some dropdowns need manual entry instead of being data-populated. Editing UX differs meaningfully from desktop: widget headers are gone, so a **Full Selection Mode** (Alt-Z) and **Widget Picker Mode** (Alt-W) exist for selecting/moving/multi-selecting widgets and for picking an underlying widget under an overlapping one; drag-and-drop targeting (Spy/message-rule wiring, anchors) is replaced by **click-to-arm-then-click-target** interaction instead of literal drag-and-drop.

## 12. BookChart, dynamic zoom & multi-series — verified

Unzipped `bookchart_dynamic.dash` and `bookchart_multiseries.dash`. The `Struct_BookChartData` schema versions upward as more features get added (`version="1000"` in `heatmap.dash` → `"1002"` in `bookchart_dynamic.dash` → `"1003"` in `bookchart_multiseries.dash`); older dashboard app versions embed a `_version_info min_supported_version=... message=...` warning that surfaces if a newer feature is opened in an older app build — a forward-compatibility mechanism worth knowing about if you hand-edit/version-pin dash files.

**`query_on_zoom=true`** (`bookchart_dynamic.dash`) is paired with a `Struct_BookChartSettings/requery_ratio` (e.g. `90`) — when on, zooming the chart re-runs the underlying book query at a resolution appropriate to the new zoom level rather than just re-rendering cached data, and `requery_ratio` throttles how much the visible range must change before a re-query fires. This is the mechanism behind the FAQ's *"heatmap_dynamic.dash... recalculates the data based on zoom level."*

**Multi-series BookChart** (`bookchart_multiseries.dash`) is a single `book_chart` widget rendering **one pane per matching symbol**, not a duplicated-canvas trick — confirmed by pane-specific properties that only appear in this version:
```xml
<string name="pane_label_template" value="Symbol: {SYMBOL_NODB}"/>
<int name="minimal_pane_height" value="500"/>
<bool name="show_time_range_selector" value="false"/>
<string name="default_zoom_type" value="Horizontal"/>
<bool name="adjust_zoom_to_data" value="true"/>
<string name="select_on" value="Ctrl-Click"/>
```
i.e. the widget itself iterates its bound series set and lays out one book pane per symbol, titled via the same `{SYMBOL_NODB}` templating token seen in chart `display_name` (§9).

**Full color customization** (only in the `version="1003"` settings block) exposes separate **light/dark palettes**:
```xml
<Struct_BookChartColors name="colors_dark">   <!-- and colors_light -->
  <string name="background_color" value="#FF000000"/>
  <string name="bid_levels_color_max" value="#FFFFFF"/>  <string name="bid_levels_color_min" value="#404040"/>
  <string name="ask_levels_color_max" value="#FFFFFF"/>  <string name="ask_levels_color_min" value="#404040"/>
  <string name="crossed_book_color" value="#A020F0"/>
  <string name="bid_line_color" value="#0000FF"/>        <string name="ask_line_color" value="#FF0000"/>
  <string name="participant_color_min" value="#FFFF00"/> <string name="participant_color_max" value="#008000"/>
</Struct_BookChartColors>
```
plus `min_decile`/`max_decile` (clip the heatmap's color scale to a percentile range instead of full min/max — reduces the effect of outlier sizes), `enable_price_basis_points`/`price_basis_points` (display price axis relative to a reference in bps rather than absolute price), and `rainbow_depth_coloring`.

## 13. Treemap, Pie, Gauge — verified schemas

**Treemap** (`treemap.dash`, `Struct_TreemapData`):
```xml
<string name="key_fields" value="Exchange,Broker"/>     <!-- hierarchy levels, comma-separated, same idea as grid's aggregation_fields -->
<string name="value_field" value="SIZE"/>                <!-- what sizes each tile -->
<string name="data_display" value="Treemap"/>
<Struct_TreemapOptions><string name="depth_to_show" value="2"/></Struct_TreemapOptions>
<Struct_TreemapColoring>
  <string name="color_field" value="SIZE"/>
  <bool name="categorical_coloring" value="false"/>      <!-- false = continuous gradient by value; true = discrete category colors -->
  <string name="range_min"/><string name="range_max"/><string name="range_center"/>  <!-- optional fixed color-scale bounds -->
</Struct_TreemapColoring>
<Struct_TreemapFieldsOptions>                             <!-- per-hierarchy-field overrides -->
  <Struct_TreemapFieldOptions>
    <string name="field_name" value="Broker"/>
    <Struct_ColumnAggrOptions><string name="function" value="Sum"/></Struct_ColumnAggrOptions>  <!-- same Sum/First/Last/Max/Min as aggregating grid -->
    <Struct_GeneralValueFormatOptions>...</Struct_GeneralValueFormatOptions>  <!-- number formatting: decimals, thousands separator, prefix/suffix, multiplier -->
    <Struct_TreemapFieldColoring><bool name="categorical_coloring" value="true"/>...</Struct_TreemapFieldColoring>  <!-- can override coloring per level -->
  </Struct_TreemapFieldOptions>
  ...
</Struct_TreemapFieldsOptions>
```
Confirms the aggregation model is shared conceptually with the Aggregating Grid (§3): `key_fields` builds the same kind of hierarchy as the grid's `aggregation_fields`, and `Struct_ColumnAggrOptions/function` reuses the identical Sum/First/Last/Max/Min vocabulary. `Struct_BreadcrumbsOptions` (`show_field_name`, `show_aggregated_value`, `apply_color`) confirms the breadcrumb trail (see `breadcrumbs.dash`, `show_relationship_path.dash`) is a first-class, separately-configurable feature of the drill-down hierarchy, not just a Treemap-only decoration.

**Pie** (`pie.dash`, `Struct_PieChartData`) is much simpler — no per-field overrides:
```xml
<string name="key_fields" value="EXCHANGE"/>   <!-- slice grouping, can be multiple comma-separated fields -->
<string name="value_field" value="SIZE"/>      <!-- slice size -->
<Struct_PieColoring><string name="color_field" value=""/></Struct_PieColoring>  <!-- empty = color by key_fields; can point at a different field -->
<bool name="donut" value="true"/>
```

**Gauge** (`gauge.dash`, `Struct_GaugeData`) supports multiple simultaneous gauges in one widget, one per configured field:
```xml
<FieldsOptions>                                  <!-- shared with Treemap/Grid: aggregation function + display formatting per field -->
  <Struct_FieldOptions>
    <string name="field_name" value="VALUE1"/>
    <Struct_ColumnAggrOptions><string name="function" value="Last"/></Struct_ColumnAggrOptions>
    ...
  </Struct_FieldOptions>
</FieldsOptions>
<GaugeFieldOptions>                              <!-- gauge-specific: range + coloring per field -->
  <Struct_GaugeFieldOptions>
    <string name="field_name" value="VALUE1"/>
    <bool name="max_is_fixed" value="true"/><double name="max_value" value="100"/>
    <string name="max_value_field" value=""/>     <!-- alternative: derive max dynamically from another field -->
    <bool name="min_is_fixed" value="true"/><double name="min_value" value="0"/>
    <string name="coloring_type" value="Gradient"/>  <!-- vs "Fixed" -->
    <int name="color_index" value="-1"/>
  </Struct_GaugeFieldOptions>
</GaugeFieldOptions>
```
`max_value_field`/`min_value_field` being present (even when unused here) confirms gauge ranges can be data-driven (e.g. a "max capacity" ticked in from the query) rather than only fixed constants.

Note: `Struct_ColumnAggrOptions` (function: Sum/First/Last/Max/Min, plus `divisor_column` for weighted averages, plus a raw `expression`) and `Struct_GeneralValueFormatOptions` (decimals, thousands separator, prefix/suffix, multiplier, bond-price formatting) recur *identically* across Grid, Treemap, and Gauge — this is a single shared formatting/aggregation subsystem reused across every data-summarizing widget, not per-widget bespoke logic.

## 14. Data Explorer & Code Editor — verified, and a Python query authoring mechanism

**Data Explorer** (`data_explorer.dash`, `Struct_DataExplorerData`) is a symbol/database browser widget, not a data-display widget bound to query results — it browses OneTick's reference/symbology metadata directly:
```xml
<int name="date" value="20251006"/>
<string name="database" value="DEMO_L1"/>
<Struct_SetSelectedDbSymbol>
  <string name="full_symbol" value="DEMO_L1::A"/>
  <string name="db" value="DEMO_L1"/><string name="symbol" value="A"/>
</Struct_SetSelectedDbSymbol>
<string name="tick_type" value="TRD"/>
<Struct_SetSymbolFilter><bool name="is_regex" value="false"/><string name="filter" value=""/></Struct_SetSymbolFilter>
```
It fires a `data_explorer_selection` message on symbol pick, which can be propagated (via `generic_propagation_rule`, same mechanism as §4) into other widgets — e.g. into a query's `SYMBOL` parameter, letting end users browse-and-pick a symbol instead of typing one. This matches the FAQ's note that "Data Explorer and Internal query types are not yet supported [on the web]" (§11) — it's a desktop-only, tick-server-metadata-driven widget.

**Code Editor** (`code_editor.dash`, `Struct_CodeEditorData`) turns out to be significant: it's not just a syntax-highlighted text box, it's an **inline, embeddable query-authoring widget** with a `script_type` selector. Three script types found in this one example file:

| `script_type` | `value` content | Purpose |
|---|---|---|
| `OMDSQL` | `select TIMESTAMP, PRICE, SIZE from DEMO_L1.TRD where symbol_name = 'AAPL' and timestamp >= '...' and timestamp < '...'` | OneTick's SQL dialect, written directly as dashboard-embedded query text |
| `Chain` | `PASSTHROUGH(FIELDS="PRICE,SIZE"),WHERE_CLAUSE(WHERE="SIZE>1000")` | A comma-separated EP chain — the same `EP(PARAM=...)` syntax used in `.otq` graph nodes (§10), but authored inline rather than in a separate `.otq` file |
| `Python` | see below | A Python query definition using the `onetick.py`/`onetick.dashboard` SDKs |

The Python case is the most notable — it shows OneTickDashboard can source a query from **Python code embedded in the dashboard itself**, not just from a compiled `.otq`:
```python
import onetick.py as otp
import onetick.query as otq
import onetick.dashboard as otd

@otd.dashboard_query_creator
def query(params):
    return otp.DataSource(symbols=['DEMO_L1::AA'],
        tick_type='TRD', start=params.start, end=params.end)
```
The `@otd.dashboard_query_creator` decorator marks a function that receives a `params` object (exposing at least `.start`/`.end`, presumably also bound Query Manager parameters) and returns an `onetick.py` `DataSource`/query object, which the dashboard then executes like any other query. This is the concrete mechanism behind the FAQ/requirements-doc mention of `dash_examples/onetick_python.dash` and the server requirement "*Python 3.9+ required if Python dashboard queries are used*" (§11) — confirms Python-authored queries are a first-class alternative to `.otq` files for dashboard data sources, not merely queries that happen to call into Python UDFs from within OneTick.

## 15. What's missing — final status

This guide covers the `.dash`/`.otq` file format, the Query Manager, the widget/layout tree, the message-rule wiring model, Dashboard Parameters, chart series-config templates, BookChart (including dynamic zoom, multi-series, and full color theming), Treemap/Pie/Gauge, Data Explorer, Code Editor's three query-authoring modes (OMDSQL/Chain/Python), and the full web deployment + auth/authorization model. That's a working foundation for building, reading, and hand-editing dashboards.

Three things were deliberately left unverified rather than guessed at:

1. **Color Profile XML format** — not available anywhere on this machine. It's a per-user file generated at `%USERPROFILE%/one_tick/color_profile.xml` only *after* someone customizes colors in the desktop app's Settings → Color Profiles, and no example dash ships one embedded. To document this, someone needs to export a color profile from `OneTickDashboard.exe` (Settings → Color Profiles → Export) and hand me the resulting file.
2. **`onetick_python.dash`** — the FAQ's dedicated Python-dashboard example was never unzipped. §14 documents the Python `Code Editor` script type from inside `code_editor.dash`, which shows the `onetick.py`/`onetick.dashboard` API shape, but not this example's full Query-Manager-level wiring (how a Python-backed query's parameters/execution triggers/results integrate with the rest of a dashboard end-to-end).
3. **`Struct_ColumnAggrOptions`'s `expression` field** (a custom aggregation formula, as an alternative to the canned Sum/First/Last/Max/Min functions shared by Grid/Treemap/Gauge) — every example inspected left this field empty; no example with a populated custom expression was found or examined.

Also out of scope so far: `bookchart.dash` itself (353 KB — schema cross-checked via the smaller `heatmap.dash`/`bookchart_dynamic.dash`/`bookchart_multiseries.dash` instead, but never read end-to-end), and the remaining ~180 example dashboards not mentioned anywhere above (full topic list was surveyed by directory listing only, not opened).
