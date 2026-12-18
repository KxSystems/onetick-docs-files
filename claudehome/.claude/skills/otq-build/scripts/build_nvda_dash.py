#!/usr/bin/env python3
"""
Build NVDA_Direction.dash: next-bar price direction prediction for US_COMP::NVDA (NVDA_DIRECTION.otq).

Canvas layout (top to bottom):
  Label1  what the signals are and how to read the dashboard
  Grid1   Summary: correlations of each signal with the next-bar mid change, HIT_RATE vs BASE_UP_RATE
  Chart1  MID price
  Chart2  SCORE (-3..+3 vote of IMB, OFI, 5-bar momentum) and IMB
  Chart3  OFI per bar
  Grid2   every Signals field (last row = forecast for the bar that has not happened yet)
Widget code is reused from build_forbessel_dash.py. Run with:
  OneTickDashboard.exe -context CLOUDDEV -f NVDA_Direction.dash
"""
import html
import os
import re
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # also works under python -I
import build_forbessel_dash as bfd

OUT = r"<WORK_DIR>\NVDA_Direction.dash"
SIG, SUM = "Signals", "Summary"
bfd.OTQ = r"<WORK_DIR>\NVDA_DIRECTION.otq"
bfd.QUERIES = {SIG: {"SYMBOL": "US_COMP::NVDA", "BUCKET": "60"}, SUM: {"SYMBOL": "US_COMP::NVDA", "BUCKET": "60"}}
bfd.START_MS, bfd.END_MS = 1792503000000, 1792526400000   # 2026-10-20 09:30 .. 16:00, New York
RED = bfd.TRADE_COLOR_INDEX
SIG_COLUMNS = ["Timestamp", "MID", "BID", "ASK", "IMB", "MICRO_DEV", "OFI", "MOM_5", "SCORE", "PRED_DIR",
               "PREDICTION", "NEXT_RET", "HIT"]
SUM_COLUMNS = ["Timestamp", "HIT_RATE", "BASE_UP_RATE", "N_SIGNALLED", "N_HIT", "CORR_SCORE", "CORR_IMB",
               "CORR_OFI", "CORR_MOM_5", "N_UP", "N_MOVED"]

LABEL = (
    '<HTML><BODY><DIV STYLE="text-align:Left;font-family:Roboto;font-size:11;color:#D4DDE8;">'
    '<P><SPAN STYLE="font-size:16;font-weight:bold;">NVDA price direction prediction '
    '(US_COMP::NVDA NBBO, 1-minute bars, CLOUDDEV)</SPAN></P>'
    '<P><SPAN STYLE="font-size:12;">Each bar predicts the direction of the NEXT bar\'s mid: SCORE = SIGN(IMB) + SIGN(OFI) + SIGN(MOM_5), '
    'PREDICTION = UP / DOWN / FLAT from SIGN(SCORE). IMB = average top-of-book size imbalance, OFI = order flow imbalance '
    '(Cont, Kukanov &amp; Stoikov), MOM_5 = mid change over 5 bars. The last row of the Signals grid is the live forecast. '
    'NEXT_RET and HIT look one bar ahead and are for evaluation only.</SPAN></P>'
    '<P><SPAN STYLE="font-size:12;"><B>Read the Summary first:</B> HIT_RATE must beat 0.5 and BASE_UP_RATE to mean anything. '
    'On 2026-10-20 it was 0.484 (183/378), CORR_SCORE 0.029, so there was no usable edge on that day.</SPAN></P></DIV></BODY></HTML>')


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
        make_label(label_t, (200, 150, 9600, 1000)),
        bfd.make_grid(grid_t, "Grid1", (200, 1200, 9600, 600), SUM, SUM_COLUMNS),
        bfd.make_chart(chart_t, "Chart1", (200, 1900, 9600, 2000),
                       [(SIG, "MID", "Mid price", "Linear", "Left")]),
        bfd.make_chart(chart_t, "Chart2", (200, 4000, 9600, 1700),
                       [(SIG, "SCORE", "SCORE (-3..+3), >0 predicts UP", "Linear", "Left"),
                        (SIG, "IMB", "Top-of-book imbalance", "Linear", "Left", RED)]),
        bfd.make_chart(chart_t, "Chart3", (200, 5800, 9600, 1400),
                       [(SIG, "OFI", "Order flow imbalance per bar", "Linear", "Left")]),
        bfd.make_grid(grid_t, "Grid2", (200, 7300, 9600, 2500), SIG, SIG_COLUMNS),
    ]
    start, end = layout.index(grid_t), layout.index(label_t) + len(label_t)
    layout = layout[:start] + "".join(widgets) + layout[end:]
    layout = layout.replace('<string version="1000" name="title" value="Dashboard"/>',
                            '<string version="1000" name="title" value="NVDA direction"/>', 1)
    layout = layout.replace('<string version="1000" name="caption" value="Canvas1"/>',
                            '<string version="1000" name="caption" value="Next-bar prediction"/>', 1)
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
