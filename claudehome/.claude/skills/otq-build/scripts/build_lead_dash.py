#!/usr/bin/env python3
"""
Build ForBessel_Lead.dash: does the Bessel book imbalance precede trades? (ForBessel_Lead.otq)

Canvas layout (top to bottom):
  Label1  question, definitions, and the week's results (non-overlapping-window statistics computed
          in Python from the same CLOUD2 data, see lead_week_stats.txt)
  Chart1  IMB_J2 (left axis) with the 30-second average trade price in red (right axis)
  Chart2  rolling 24h correlation of the imbalance (J and J^2) with
            - the next 30-second trade direction  (CORR_FLOW_J, CORR_FLOW_J2)
            - the next 10-minute trade move vs mid (CORR_J, CORR_J2)
  Chart3  MID and the 30-second average trade price (red), one price axis
  Grid1   every LeadSnapshot field
Widget code is reused from build_forbessel_dash.py (copied from the shipped
chart_grid_selection.dash example). Run with:
  OneTickDashboard.exe -context CLOUD2 -f ForBessel_Lead.dash
"""
import html
import os
import re
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # also works under python -I
import build_forbessel_dash as bfd

OUT = r"<WORK_DIR>\ForBessel_Lead.dash"
LEAD, TRADES = "LeadSnapshot", "Trades"
bfd.OTQ = r"<WORK_DIR>\ForBessel_Lead.otq"
bfd.QUERIES = {
    LEAD: {"SYMBOL": "NASDAQ::TSM", "BUCKET": "30", "MAX_NOTIONAL": "50000", "WINDOW": "86400",
           "FWD_SEC": "600", "FWD_DELAY_MSEC": "-600000", "CORR_WINDOW": "86400", "NEXT_DELAY_MSEC": "-30000"},
    TRADES: {"SYMBOL": "NASDAQ::TSM", "BUCKET": "30"},
}
bfd.START_MS, bfd.END_MS = 1791540340854, 1792145140854   # 2026-10-09 06:05:40.854 .. 10-16, New York
RED = bfd.TRADE_COLOR_INDEX
GRID_COLUMNS = ["Timestamp", "MID", "IMB_J", "IMB_J2", "NXT_FLOW", "FWD_MOVE", "FWD_AVG", "FWD_N",
                "CORR_FLOW_J", "CORR_FLOW_J2", "CORR_FLOW_N", "CORR_J", "CORR_J2", "CORR_N",
                "ASK_J", "BID_J", "ASK_J2", "BID_J2", "ASK_LEVELS", "BID_LEVELS", "NORM"]

LABEL = (
    '<HTML><BODY><DIV STYLE="text-align:Left;font-family:Roboto;font-size:11;color:#D4DDE8;">'
    '<P><SPAN STYLE="font-size:16;font-weight:bold;">ForBessel lead: does the Bessel imbalance precede trades? '
    '(NASDAQ::TSM, 2026-10-09 .. 10-16, 30-second buckets)</SPAN></P>'
    '<P><SPAN STYLE="font-size:12;">IMB_J / IMB_J2 = book imbalance with J or J^2 weights (MAX_NOTIONAL_VALUE=50000, level n = J(n-1)). '
    'NXT_FLOW = (buy - sell) / volume of aggressor-flagged trades in the next 30 s. FWD_MOVE = average trade price over the next 10 min '
    'minus the mid. The middle chart shows their rolling 24h correlations; FWD_MOVE and NXT_FLOW look ahead, so this is a research view.</SPAN></P>'
    '<P><SPAN STYLE="font-size:12;"><B>Result for the week</B> (independent windows): '
    'price trend after the imbalance - no lead at 1, 5, 10, 30 or 60 min (all p &gt; 0.09, hit rates 43-56%). '
    'Next 30 s trade direction - yes, weak: Spearman -0.071 (J) and -0.081 (J^2), p &lt; 1e-7, negative on every trading day: '
    'a high imbalance is followed by more seller-initiated trades.</SPAN></P></DIV></BODY></HTML>')


def make_label(tmpl, loc):
    xml = bfd.set_location(tmpl, *loc)
    return re.sub(r'(<string version="1000" name="text" value=")[^"]*', lambda m: m.group(1) + html.escape(LABEL, quote=True), xml, count=1)


def main():
    with zipfile.ZipFile(bfd.EXAMPLE) as z:
        src = {n: z.read(n).decode("utf-8") for n in z.namelist() if n.endswith(".xml")}
    layout = src["layout.xml"]
    grid_t, chart_t, label_t = (bfd.block(layout, "grid", "Grid1"), bfd.block(layout, "chart", "Chart1"),
                                bfd.block(layout, "label", "Label1"))
    widgets = [
        make_label(label_t, (200, 150, 9600, 1150)),
        bfd.make_chart(chart_t, "Chart1", (200, 1350, 9600, 2100),
                       [(LEAD, "IMB_J2", "Imbalance J^2", "Linear", "Left"),
                        (TRADES, "AVG_PRICE", "Avg trade price per 30 s (right axis)", "Linear", "Right", RED)]),
        bfd.make_chart(chart_t, "Chart2", (200, 3550, 9600, 2300),
                       [(LEAD, "CORR_FLOW_J2", "corr(IMB_J2, next 30 s trade direction)", "Linear", "Left"),
                        (LEAD, "CORR_FLOW_J", "corr(IMB_J, next 30 s trade direction)", "Linear", "Left"),
                        (LEAD, "CORR_J2", "corr(IMB_J2, next 10 min trade move)", "Linear", "Left"),
                        (LEAD, "CORR_J", "corr(IMB_J, next 10 min trade move)", "Linear", "Left")]),
        bfd.make_chart(chart_t, "Chart3", (200, 5950, 9600, 1700),
                       [(LEAD, "MID", "Mid price", "Linear", "Left"),
                        (TRADES, "AVG_PRICE", "Avg trade price per 30 s", "Linear", "Left", RED)]),
        bfd.make_grid(grid_t, "Grid1", (200, 7750, 9600, 2100), LEAD, GRID_COLUMNS),
    ]
    start, end = layout.index(grid_t), layout.index(label_t) + len(label_t)
    layout = layout[:start] + "".join(widgets) + layout[end:]
    layout = layout.replace('<string version="1000" name="title" value="Dashboard"/>',
                            '<string version="1000" name="title" value="ForBessel lead"/>', 1)
    layout = layout.replace('<string version="1000" name="caption" value="Canvas1"/>',
                            '<string version="1000" name="caption" value="Imbalance vs trades"/>', 1)
    files = {
        "metadata.xml": src["metadata.xml"], "settings.xml": src["settings.xml"],
        "parameters.xml": src["parameters.xml"], "embedded_files.xml": src["embedded_files.xml"],
        "queries.xml": bfd.queries_xml(src["queries.xml"]),
        "results.xml": '<RESULTS version="1000">\n</RESULTS>\n', "layout.xml": layout,
    }
    with zipfile.ZipFile(OUT, "w", zipfile.ZIP_DEFLATED) as z:
        for name, text in files.items():
            z.writestr(name, text)
    print(f"wrote {OUT} ({os.path.getsize(OUT)} bytes)")


if __name__ == "__main__":
    main()
