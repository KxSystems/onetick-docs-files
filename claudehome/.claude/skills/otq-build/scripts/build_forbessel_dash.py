#!/usr/bin/env python3
"""
Build ForBessel.dash: a OneTickDashboard for ForBessel_Dash.otq (BesselImbalance, BesselLevels, Trades).

Canvas layout (top to bottom):
  Label1  title + definitions
  Chart1  IMBALANCE = (ASK_J - BID_J) / (ASK_J + BID_J) on the left axis, average trade price per bucket
          (Trades query, red line) on the right axis
  Chart3  MID price with the average trade price per bucket (red), same price axis
  Chart2  ASK_J and BID_J (sum of J_(LEVEL-1) over each side's levels)
  Chart4  ASK_LEVELS and BID_LEVELS (levels kept under MAX_NOTIONAL_VALUE)
  Grid1   one row per snapshot (BesselImbalance)
  Grid2   one row per book level (BesselLevels): PRICE, SIZE, NOTIONAL, NORM, X, BESSEL_ORDER, BESSEL_J
Each chart propagates select_data_item (Ctrl-click) to Grid1.

Widget XML is copied from the shipped example otqlib/dash_examples/chart_grid_selection.dash
and retargeted (queries, series regexps, locations, captions); nothing is invented beyond
values the same schema already carries. Run the dashboard with:
  OneTickDashboard.exe -context CLOUD2 -f ForBessel.dash
"""
import argparse
import html
import os
import re
import zipfile

EXAMPLE = r"<OT_INSTALL_DIR>\otqlib\dash_examples\chart_grid_selection.dash"
OTQ = r"<WORK_DIR>\ForBessel_Dash.otq"
QUERY = "BesselImbalance"
LEVELS = "BesselLevels"
TRADES = "Trades"
BOOK_PARAMS = {"SYMBOL": "NASDAQ::TSM", "BUCKET": "30", "MAX_NOTIONAL": "50000", "WINDOW": "86400"}
TRADE_COLOR_INDEX = 6   # red in the standard palette (#F55154 dark / #F3303D bright)
QUERIES = {QUERY: BOOK_PARAMS, LEVELS: BOOK_PARAMS, TRADES: {"SYMBOL": "NASDAQ::TSM", "BUCKET": "30"}}
START_MS, END_MS = 1791972340854, 1792145140854   # 2026-10-14 06:05:40.854 .. 10-16, New York
TZ = "America/New_York"

SNAPSHOT_COLUMNS = ["Timestamp", "MID", "IMBALANCE", "ASK_J", "BID_J", "ASK_LEVELS", "BID_LEVELS",
                    "NORM", "ASK_PRICE1", "BID_PRICE1"]
LEVEL_COLUMNS = ["Timestamp", "BUY_SELL_FLAG", "LEVEL", "PRICE", "SIZE", "NOTIONAL", "NORM", "X",
                 "BESSEL_ORDER", "BESSEL_J"]

# --weight j: sum J per side (ForBessel_Dash.otq); --weight j2: sum J^2 per side (ForBessel_J2_Dash.otq)
VARIANTS = {
    "j": {"otq": OTQ, "out": r"<WORK_DIR>\ForBessel.dash", "sfx": "J", "title": "ForBessel",
          "sum_text": "where ASK_J / BID_J sum J over that side. J can be negative, so IMBALANCE can leave [-1, 1]."},
    "j2": {"otq": r"<WORK_DIR>\ForBessel_J2_Dash.otq",
           "out": r"<WORK_DIR>\ForBessel_J2.dash", "sfx": "J2", "title": "ForBessel J2",
           "sum_text": "where ASK_J2 / BID_J2 sum J squared over that side. J^2 is never negative, so IMBALANCE "
                       "always stays within [-1, 1]."},
}
VARIANT = VARIANTS["j"]


def block(xml, tag, name):
    m = re.search(rf'(\t*)<{tag} version="1000" name="{name}" comment="">.*?</{tag}>\n', xml, re.S)
    if not m:
        raise SystemExit(f"template block <{tag} name={name}> not found in example")
    return m.group(0)


def set_location(xml, x, y, w, h):
    return re.sub(r'(<Struct_Location version="2001" name="location">\s*<int name="x" value=")\d+("/>\s*'
                  r'<int name="y" value=")\d+("/>\s*<int name="width" value=")\d+("/>\s*'
                  r'<int name="height" value=")\d+(")',
                  rf"\g<1>{x}\g<2>{y}\g<3>{w}\g<4>{h}\g<5>", xml, count=1)


def set_regexps(xml, field_regexp, query_regexp=QUERY):
    xml = xml.replace('<bool name="use_regexps" value="false"/>', '<bool name="use_regexps" value="true"/>', 1)
    for key, val in (("query_regexp", query_regexp), ("query_result_regexp", ".*"), ("symbol_regexp", ".*"),
                     ("node_regexp", ".*"), ("field_regexp", field_regexp)):
        xml = re.sub(rf'(<string version="1000" name="{key}" value=")[^"]*(")', lambda m: m.group(1) + val + m.group(2), xml, count=1)
    # individually-picked series are not used in regexp mode
    return re.sub(r'(<SeriesSet version="1000" name="series">\s*<elements version="1000">).*?(\s*</elements>\s*</SeriesSet>)',
                  r"\1\2", xml, count=1, flags=re.S)


def make_chart(tmpl, name, loc, series, optimize=False):
    """series: list of (query, field, label, chart_type[, y_axis[, color_index]]); chart_type Linear
    (line + markers) or Scatter; y_axis Auto (default), Left or Right; color_index -1 = automatic."""
    xml = tmpl.replace('name="Chart1"', f'name="{name}"', 1)
    xml = set_location(xml, *loc)
    queries = list(dict.fromkeys(q for q, *_ in series))
    xml = set_regexps(xml, "Timestamp," + ",".join(f for _, f, *_ in series), "|".join(queries))
    st = re.search(r'\t*<Struct_ChartSeriesType version="1002" name="element">.*?</Struct_ChartSeriesType>\n', xml, re.S).group(0)
    types = []
    for i, (query, field, label, chart_type, *opt) in enumerate(series):
        t = re.sub(r'<Struct_SeriesName version="2001" name="series_name"[^/]*/>',
                   f'<Struct_SeriesName version="2001" name="series_name" query_name="{query}" query_result_name=".*" '
                   f'symbol=".*" parameters="" node_name=".*"/>', st, count=1)
        t = re.sub(r'(name="field" value=")[^"]*', lambda m: m.group(1) + field, t, count=1)
        t = re.sub(r'(name="display_name" value=")[^"]*', lambda m: m.group(1) + label, t, count=1)
        t = re.sub(r'(name="chart_type" value=")[^"]*', lambda m: m.group(1) + chart_type, t, count=1)
        t = re.sub(r'(name="series_index" value=")\d+', lambda m: m.group(1) + str(i), t, count=1)
        t = re.sub(r'(name="Y_Axis" value=")[^"]*', lambda m: m.group(1) + (opt[0] if opt else "Auto"), t, count=1)
        t = re.sub(r'(name="color_index" value=")-?\d+', lambda m: m.group(1) + str(opt[1] if len(opt) > 1 else -1), t, count=1)
        if chart_type == "Linear":
            t = t.replace('<bool name="has_point_marker" value="false"/>', '<bool name="has_point_marker" value="true"/>')
            t = t.replace('<int name="line_thickness" value="1"/>', '<int name="line_thickness" value="2"/>')
        types.append(t)
    xml = xml.replace(st, "".join(types), 1)
    if optimize:   # many points (trades): let the chart decimate instead of drawing every tick
        xml = xml.replace('<bool name="enable_optimization" value="false"/>', '<bool name="enable_optimization" value="true"/>', 1)
    # drop the example's saved selection (it points at DEMO_L1::AA)
    xml = re.sub(r'(<SelectDataValues version="1000" name="data_values">\s*<elements version="1000">).*?(\s*</elements>)',
                 r"\1\2", xml, count=1, flags=re.S)
    xml = re.sub(r'(<Struct_SelectDataItem version="1000" name="selected_item">.*?<Struct_SeriesName version="2001" name="symbol")[^/]*/>',
                 r'\1 query_name="" query_result_name="" symbol="" parameters="" node_name=""/>', xml, count=1, flags=re.S)
    xml = xml.replace('<string version="1000" name="legend_placement" value="Bottom"/>',
                      '<string version="1000" name="legend_placement" value="Top"/>')
    xml = xml.replace('<string version="1000" name="timezone" value="Local"/>',
                      f'<string version="1000" name="timezone" value="{TZ}"/>')
    return xml


def make_grid(tmpl, name, loc, query, columns):
    xml = tmpl.replace('name="Grid1"', f'name="{name}"', 1)
    xml = set_location(xml, *loc)
    xml = set_regexps(xml, ".*", query)
    cols = "".join(
        f'\t\t\t\t\t\t\t\t\t\t<Struct_GridColumnPosition version="1000" name="element">\n'
        f'\t\t\t\t\t\t\t\t\t\t\t<int name="index" value="{i}"/>\n'
        f'\t\t\t\t\t\t\t\t\t\t\t<Struct_SeriesName version="2001" name="series_name" query_name="" query_result_name="" symbol="" parameters="" node_name=""/>\n'
        f'\t\t\t\t\t\t\t\t\t\t\t<string version="1000" name="field_name" value="{c}"/>\n'
        f'\t\t\t\t\t\t\t\t\t\t</Struct_GridColumnPosition>\n' for i, c in enumerate(columns))
    xml = re.sub(r'(<ColumnSequence version="1000" name="column_sequence">\s*<elements version="1000">\n).*?(\t*</elements>\s*</ColumnSequence>)',
                 lambda m: m.group(1) + cols + m.group(2), xml, count=1, flags=re.S)
    xml = re.sub(r'(name="column_order" value=")[^"]*', lambda m: m.group(1) + "Symbol," + ",".join(columns), xml, count=1)
    xml = re.sub(r'(<Struct_GridPosition version="1000" name="grid_position">\s*<int name="first_column" value=")\d+("/>\s*<int name="first_row" value=")\d+',
                 r"\g<1>0\g<2>0", xml, count=1)
    return xml.replace('<string version="1000" name="timezone" value="America/New_York"/>',
                       f'<string version="1000" name="timezone" value="{TZ}"/>')


def make_label(tmpl, loc):
    text = (
        '<HTML><BODY><DIV STYLE="text-align:Left;font-family:Roboto;font-size:11;color:#D4DDE8;">'
        f'<P><SPAN STYLE="font-size:16;font-weight:bold;">{VARIANT["title"]}: Bessel-weighted book imbalance</SPAN></P>'
        f'<P><SPAN STYLE="font-size:12;">{BOOK_PARAMS["BUCKET"]}-second book snapshots of NASDAQ::TSM (PRL_FULL) with MAX_NOTIONAL_VALUE=50000: each side keeps '
        'levels from the best price outward until its PRICE*SIZE total reaches 50,000. Per level x = PRICE*SIZE / '
        'average PRICE*SIZE over the trailing 24h (both sides, all levels); level n uses J(n-1)(x): level 1 = J0, '
        f'level 2 = J1, level 3 = J2, ... IMBALANCE = (ASK_{VARIANT["sfx"]} - BID_{VARIANT["sfx"]}) / '
        f'(ASK_{VARIANT["sfx"]} + BID_{VARIANT["sfx"]}), {VARIANT["sum_text"]} Trades (NASDAQ::TSM TRD, same CLOUD2 database) '
        f'are averaged per bucket (same {BOOK_PARAMS["BUCKET"]}-second buckets as the book) and drawn in red on the right axis of the imbalance '
        'chart, and again with the mid price below it. '
        'Ctrl-click a chart point to select its snapshot row; the bottom grid lists every level with its Bessel order and J.'
        '</SPAN></P></DIV></BODY></HTML>')
    xml = set_location(tmpl, *loc)
    return re.sub(r'(<string version="1000" name="text" value=")[^"]*', lambda m: m.group(1) + html.escape(text, quote=True), xml, count=1)


def query_block(tmpl, name, params):
    xml = tmpl.replace('name="Passthrough_with_ID" path="dash_examples\\demo_l1_params.otq::Passthrough_with_ID"',
                       f'name="{name}" path="{OTQ}::{name}"')
    xml = xml.replace('<execute_on_load value="0"/>', '<execute_on_load value="1"/>')
    xml = re.sub(r'(name="start_time_expression" value=")\d+', lambda m: m.group(1) + str(START_MS), xml)
    xml = re.sub(r'(name="end_time_expression" value=")\d+', lambda m: m.group(1) + str(END_MS), xml)
    xml = re.sub(r'(name="time_zone" value=")[^"]*', lambda m: m.group(1) + TZ, xml)
    info = "".join(
        f'\t\t\t\t\t<Struct_QueryParamInfo version="1000" name="element">\n'
        f'\t\t\t\t\t\t<string version="1000" name="param_name" value="{k}"/>\n'
        f'\t\t\t\t\t\t<string version="1000" name="description" value=""/>\n'
        f'\t\t\t\t\t</Struct_QueryParamInfo>\n' for k in params)
    vals = "".join(
        f'\t\t\t\t\t<Struct_QueryParamValue version="1000" name="element">\n'
        f'\t\t\t\t\t\t<string version="1000" name="param_name" value="{k}"/>\n'
        f'\t\t\t\t\t\t<string version="1000" name="param_value" value="{v}"/>\n'
        f'\t\t\t\t\t</Struct_QueryParamValue>\n' for k, v in params.items())
    xml = re.sub(r'(<QueryParametersInfo version="1000" name="query_parameters_info">\s*<elements version="1000">\n).*?(\t*</elements>)',
                 lambda m: m.group(1) + info + m.group(2), xml, count=1, flags=re.S)
    return re.sub(r'(<QueryParameters version="1000" name="query_parameters">\s*<elements version="1000">\n).*?(\t*</elements>)',
                  lambda m: m.group(1) + vals + m.group(2), xml, count=1, flags=re.S)


def queries_xml(src):
    tmpl = re.search(r'\t<query version="1000" name="Passthrough_with_ID".*?</query>\n', src, re.S).group(0)
    return src.replace(tmpl, "".join(query_block(tmpl, n, p) for n, p in QUERIES.items()), 1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--weight", choices=sorted(VARIANTS), default="j", help="sum J (default) or J^2 per side")
    ap.add_argument("--bucket", type=int, default=30,
                    help="BUCKET seconds passed to all queries: book snapshot interval and trade-average bucket")
    ap.add_argument("--out", help="output .dash (default depends on --weight)")
    a = ap.parse_args()
    global VARIANT, OTQ, SNAPSHOT_COLUMNS, LEVEL_COLUMNS
    VARIANT = VARIANTS[a.weight]
    OTQ = VARIANT["otq"]
    s = VARIANT["sfx"]
    SNAPSHOT_COLUMNS = [c.replace("ASK_J", f"ASK_{s}").replace("BID_J", f"BID_{s}") if c in ("ASK_J", "BID_J") else c
                        for c in SNAPSHOT_COLUMNS]
    if s == "J2":
        LEVEL_COLUMNS = LEVEL_COLUMNS + ["BESSEL_J2"]
    out = a.out or VARIANT["out"]
    BOOK_PARAMS["BUCKET"] = QUERIES[TRADES]["BUCKET"] = str(a.bucket)   # QUERIES shares the BOOK_PARAMS dict

    with zipfile.ZipFile(EXAMPLE) as z:
        src = {n: z.read(n).decode("utf-8") for n in z.namelist() if n.endswith(".xml")}  # skip cached results/
    layout = src["layout.xml"]
    grid_t, chart_t, label_t = block(layout, "grid", "Grid1"), block(layout, "chart", "Chart1"), block(layout, "label", "Label1")

    widgets = [
        make_label(label_t, (200, 150, 9600, 900)),
        make_chart(chart_t, "Chart1", (200, 1100, 9600, 2100),
                   [(QUERY, "IMBALANCE", "Imbalance (ask - bid) / (ask + bid)", "Linear", "Left"),
                    (TRADES, "AVG_PRICE", "Avg trade price per bucket (right axis)", "Linear", "Right", TRADE_COLOR_INDEX)]),
        make_chart(chart_t, "Chart3", (200, 3300, 9600, 2300),
                   [(QUERY, "MID", "Mid price (book snapshot)", "Linear", "Left"),
                    (TRADES, "AVG_PRICE", "Avg trade price per bucket", "Linear", "Left", TRADE_COLOR_INDEX)]),
        make_chart(chart_t, "Chart2", (200, 5700, 4750, 1500),
                   [(QUERY, f"ASK_{s}", f"Ask sum of {'J^2' if s == 'J2' else 'J'}", "Linear", "Left"),
                    (QUERY, f"BID_{s}", f"Bid sum of {'J^2' if s == 'J2' else 'J'}", "Linear", "Left")]),
        make_chart(chart_t, "Chart4", (5050, 5700, 4750, 1500),
                   [(QUERY, "ASK_LEVELS", "Ask levels", "Step", "Left"), (QUERY, "BID_LEVELS", "Bid levels", "Step", "Left")]),
        make_grid(grid_t, "Grid1", (200, 7300, 9600, 1150), QUERY, SNAPSHOT_COLUMNS),
        make_grid(grid_t, "Grid2", (200, 8550, 9600, 1350), LEVELS, LEVEL_COLUMNS),
    ]
    children_start = layout.index(grid_t)
    children_end = layout.index(label_t) + len(label_t)
    layout = layout[:children_start] + "".join(widgets) + layout[children_end:]
    layout = layout.replace('<string version="1000" name="title" value="Dashboard"/>',
                            f'<string version="1000" name="title" value="{VARIANT["title"]}"/>', 1)
    layout = layout.replace('<string version="1000" name="caption" value="Canvas1"/>',
                            '<string version="1000" name="caption" value="Bessel imbalance"/>', 1)

    files = {
        "metadata.xml": src["metadata.xml"],
        "settings.xml": src["settings.xml"],
        "parameters.xml": src["parameters.xml"],
        "embedded_files.xml": src["embedded_files.xml"],
        "queries.xml": queries_xml(src["queries.xml"]),
        "results.xml": '<RESULTS version="1000">\n</RESULTS>\n',
        "layout.xml": layout,
    }
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for name, text in files.items():
            z.writestr(name, text)
    print(f"wrote {out} ({os.path.getsize(out)} bytes)")


if __name__ == "__main__":
    main()
