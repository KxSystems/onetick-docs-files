#!/usr/bin/env python3
"""
Write HUGE_TRADE_IMPACT_STUDY.otq for the January-October 2026 study (huge_impact/study/PROTOCOL.md).

  Events     the tested HUGE_TRADE_IMPACT.otq::Events graph (make_huge_impact_otq.py), study symbols
  SpyMid1s   SPY NBBO mid, last value per second (market adjustment)
  Mid5m      NBBO mid per 5 minutes for the study symbols and SPY (beta estimation)
  TrdDiag    per symbol and day: trade count, average size, volume, dollar volume, sweep (F) and exchange-D shares
  QteDiag    per symbol and day: time-weighted spread (bps) and NBBO depth (USD)
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # also works under python -I
import make_huge_impact_otq as base

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "HUGE_TRADE_IMPACT_STUDY.otq")
STUDY = ["TSM", "TCOM", "BABA", "ASML", "AAPL", "NVDA"]
SAMPLE_K = ("CASE(_SYMBOL_NAME, 'US_COMP::NVDA', 2500, 'US_COMP::AAPL', 900, 'US_COMP::TSM', 525, "
            "'US_COMP::ASML', 290, 'US_COMP::BABA', 190, 'US_COMP::TCOM', 80, 500)")   # about 600 control trades a day
VALID_NBBO = 'WHERE_CLAUSE(WHERE="BID_PRICE > 0 AND ASK_PRICE > 0 AND ASK_PRICE >= BID_PRICE")'


def graph(name, comment, nodes, symbols, params=()):
    return [f"[{name}]", f"COMMENT = {comment}", "CPU_NUMBER = 1", "NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE"] + \
        nodes + [f"PARAMETER = {p}" for p in params] + [f"SECURITY = US_COMP::{s} 0" for s in symbols] + ["TYPE = GRAPH", ""]


def mid_bars(bucket):
    return [f"NODE_1 = {VALID_NBBO}", "NODE_1_TICK_TYPE = NBBO",
            'NODE_2 = ADD_FIELDS(FIELDS="double MID=(BID_PRICE+ASK_PRICE)/2")', "NODE_2_SOURCE =  NODE_1..IF",
            f'ROOT = COMPUTE(COMPUTE="LAST(INPUT_FIELD_NAME=MID) MID",BUCKET_INTERVAL={bucket},APPEND_OUTPUT_FIELD_NAME=false)',
            "ROOT_SOURCE =  NODE_2"]


def main():
    base.SYMBOLS = STUDY
    nodes, last, _ = base.event_nodes()
    ev_fields = ["PRICE", "SIZE", "NOTIONAL", "AVG_SIZE", "SIZE_X_AVG", "EXCHANGE", "COND", "BID", "ASK", "MID0", "SIDE"]
    for h, _ in base.HORIZONS:
        ev_fields += [f"MID_{h}", f"RET_{h}", f"HIT_{h}"] + ([f"OK_{h}"] if h != "CLOSE" else [])
    lines = base.section("Events", "Huge-trade event study (huge_impact/study/PROTOCOL.md): SIZE >= $MULT x the day's average "
                         "trade size, auctions and QCT excluded via $EXCLUDE_COND, Lee-Ready SIDE from the prevailing NBBO, mid "
                         "returns in bps 1m / 5m / 30m / 60m / close. Looks ahead; one trading day per query.",
                         nodes + [f'ROOT = PASSTHROUGH(FIELDS="{",".join(ev_fields)}")', f"ROOT_SOURCE =  {last}"])
    # EventsV3 / ControlsV3 (reviewer comments 1-3): mids just after the print (MID_0S at the trade's own timestamp,
    # quotes with that timestamp included; MID_1S / MID_5S), the trade's timestamps (PARTICIPANT_TIME = execution
    # time reported by the venue or the off-exchange reporter, TRF_TIME = TRF receipt, TIMESTAMP = tape time), and
    # a matched-control sample of ordinary trades run through the same graph.
    base.HORIZONS = [("0S", 0), ("1S", 1_000), ("5S", 5_000)] + base.HORIZONS
    fields = ["PRICE", "SIZE", "NOTIONAL", "AVG_SIZE", "SIZE_X_AVG", "EXCHANGE", "COND", "BID", "ASK", "MID0", "SIDE",
              "PARTICIPANT_TIME", "TRF_TIME", "SEQ_NUM"]
    for h, _ in base.HORIZONS:
        fields += [f"MID_{h}", f"RET_{h}", f"HIT_{h}"] + ([f"OK_{h}"] if h != "CLOSE" else [])

    def v3_nodes(controls):
        nodes, last, _ = base.event_nodes()
        out = []
        for n in nodes:
            if n.startswith("NODE_") and "JOIN_WITH_AGGREGATED_WINDOW" in n and "MID_0S" in n:
                n = n.replace("PASS_SOURCE_DELAY_MSEC=-0,", "PASS_SOURCE_DELAY_MSEC=0,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW,")
            if controls:
                n = n.replace(" AND SIZE >= $MIN_SIZE\")", " AND MOD(SEQ_NUM, " + SAMPLE_K + ") = 0\")")
                n = n.replace('WHERE_CLAUSE(WHERE="SIZE >= $MULT * AVG_SIZE")', 'WHERE_CLAUSE(WHERE="SIZE <= $CTRL_MAX_X * AVG_SIZE")')
            out.append(n)
        joined = "\n".join(out)
        assert "PREV_WINDOW" in joined
        assert (not controls) or ("MOD(SEQ_NUM" in joined and "$CTRL_MAX_X" in joined)
        return out + [f'ROOT = PASSTHROUGH(FIELDS="{",".join(fields)}")', f"ROOT_SOURCE =  {last}"]

    lines += base.section("EventsV3", "Huge trades as in Events, plus MID_0S / MID_1S / MID_5S (mids at, 1 s and 5 s after "
                          "the print) and the trade's timestamps: TIMESTAMP = tape time, PARTICIPANT_TIME = execution time "
                          "reported by the venue or off-exchange reporter, TRF_TIME = TRF receipt (off-exchange only). "
                          "MID0 = last mid strictly before TIMESTAMP.", v3_nodes(False))
    lines += base.section("ControlsV3", "Matched-control sample for EventsV3: ordinary trades (SIZE <= $CTRL_MAX_X x the "
                          "day's average), a pseudo-random sample of every K-th trade by SEQ_NUM (K per symbol, about "
                          "600 a day), run through the same filters, side rule and forward mids as the huge trades.",
                          v3_nodes(True) + ["PARAMETER = CTRL_MAX_X 2"])
    # V4 (full referee review, huge_impact/study/DEVIATIONS.md): V3 plus EXCH_TIME, TICK_STATUS, CORR, NBBO sizes at
    # the trade (depth at event time), a past-only running average (live threshold), the day's trade count (for the
    # leave-one-out average), and a candidate pool of 40x the day's average so other thresholds can be applied later.
    fields4 = fields + ["EXCH_TIME", "TICK_STATUS", "CORR", "BID_SIZE0", "ASK_SIZE0", "AVG_SIZE_PAST", "N_PAST", "N_DAY"]

    def v4_nodes(controls):
        nodes = v3_nodes(controls)[:-2]
        last = v3_nodes(controls)[-1].split("=")[-1].strip()
        la = next(i for i, n in enumerate(nodes) if "PASS_SOURCE_DELAY_MSEC=-86400000" in n and "AGGREGATION_SOURCE=DAY" in n)
        la_id = nodes[la].split(" =")[0]
        src_i = next(i for i, n in enumerate(nodes) if n.startswith(f"{la_id}_SOURCE ="))
        ret_node, day_src = nodes[src_i].split("=", 1)[1].split()
        out = []
        for i, n in enumerate(nodes):
            if "MID0\",BUCKET_INTERVAL=0" in n:
                n = n.replace("LAST(INPUT_FIELD_NAME='MID') MID0\"", "LAST(INPUT_FIELD_NAME='MID') MID0,"
                              "LAST(INPUT_FIELD_NAME='BID_SIZE') BID_SIZE0,LAST(INPUT_FIELD_NAME='ASK_SIZE') ASK_SIZE0\"")
            if i == la:
                out += ["NODE_90 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION=\"AVERAGE(INPUT_FIELD_NAME='SIZE') AVG_SIZE_PAST,"
                        "NUM_TICKS() N_PAST\",BUCKET_INTERVAL=0,AGGREGATION_SOURCE=DAY,PASS_SOURCE=EVR,"
                        "BOUNDARY_AGGR_TICK_BEHAVIOR=NEXT_WINDOW,APPEND_OUTPUT_FIELD_NAME=false)",
                        "NODE_90_COMMENT = Past-only average trade size and count (the live threshold): trades from the "
                        "start up to, not including, this one. Causal, so it may sit before the look-ahead join.",
                        "NODE_90_NAME = EVP", f"NODE_90_SOURCE =  {ret_node} {day_src}"]
                n = n.replace("AVERAGE(INPUT_FIELD_NAME='SIZE') AVG_SIZE\"", "AVERAGE(INPUT_FIELD_NAME='SIZE') AVG_SIZE,NUM_TICKS() N_DAY\"")
                n = n.replace("PASS_SOURCE=EVR,", "PASS_SOURCE=EVP,")
            if i == src_i:
                n = f"{la_id}_SOURCE =  NODE_90 {day_src}"
            out.append(n)
        joined = "\n".join(out)
        assert "BID_SIZE0" in joined and "N_DAY" in joined and "PASS_SOURCE=EVP" in joined and "NODE_90_NAME = EVP" in joined
        return out + [f'ROOT = PASSTHROUGH(FIELDS="{",".join(fields4)}")', f"ROOT_SOURCE =  {last}"]

    def v4_section(name, comment, body, mult):
        sec = base.section(name, comment, body)
        return [("PARAMETER = MULT " + str(mult)) if l == "PARAMETER = MULT 100" else
                ("PARAMETER = MIN_SIZE 200" if l == "PARAMETER = MIN_SIZE 500" else l) for l in sec]

    lines += v4_section("EventsV4", "Candidate pool for the revised study: trades >= $MULT (40) x the day's average size, "
                        "with everything in EventsV3 plus EXCH_TIME, TICK_STATUS, CORR, NBBO sizes at the trade "
                        "(BID_SIZE0 / ASK_SIZE0), the past-only average AVG_SIZE_PAST / N_PAST and the day's count N_DAY. "
                        "Huge-trade definitions (100x full-day, leave-one-out, past-only, previous-day, median, 50/200x) "
                        "are applied in the analysis.", v4_nodes(False), 40)
    lines += v4_section("ControlsV4", "Matched-control sample for EventsV4: ordinary trades (SIZE <= $CTRL_MAX_X x the "
                        "day's average), every K-th trade by SEQ_NUM, same fields and graph as EventsV4.",
                        v4_nodes(True) + ["PARAMETER = CTRL_MAX_X 2"], 100)
    lines += graph("EtfMid1s", "Sector ETF NBBO mid per second (SMH semiconductors, KWEB China internet) for the "
                   "alternative market adjustment.", mid_bars(1), ["SMH", "KWEB"])
    lines += graph("SpyMid1s", "SPY NBBO mid, last value in each second (empty seconds: carry the previous value forward).",
                   mid_bars(1), ["SPY"])
    lines += graph("Mid5m", "NBBO mid at the end of each 5-minute bar, for beta estimation against SPY.",
                   mid_bars(300), STUDY + ["SPY"])
    lines += graph("TrdDiag", "Per symbol and day, trades without the $EXCLUDE_COND conditions: count, average size, volume, "
                   "dollar volume, share of intermarket sweeps (F) and of exchange D (off-exchange / TRF) prints.",
                   ["NODE_1 = WHERE_CLAUSE(WHERE=\"SIZE > 0 AND NOT REGEX_MATCH(COND, '.*[$EXCLUDE_COND].*')\")",
                    "NODE_1_TICK_TYPE = TRD",
                    "NODE_2 = ADD_FIELDS(FIELDS=\"double NOTIONAL=PRICE*SIZE,double IS_F=CASE(REGEX_MATCH(COND, '.*F.*'), true, 1.0, 0.0),"
                    "double IS_D=CASE(EXCHANGE = 'D', true, 1.0, 0.0)\")",
                    "NODE_2_SOURCE =  NODE_1..IF",
                    'ROOT = COMPUTE(COMPUTE="NUM_TICKS() N_TRADES,AVERAGE(INPUT_FIELD_NAME=SIZE) AVG_SIZE,SUM(INPUT_FIELD_NAME=SIZE) VOLUME,'
                    'SUM(INPUT_FIELD_NAME=NOTIONAL) DOLLAR_VOLUME,AVERAGE(INPUT_FIELD_NAME=IS_F) SHARE_F,AVERAGE(INPUT_FIELD_NAME=IS_D) SHARE_D,'
                    'MEDIAN(INPUT_FIELD_NAME=SIZE) MEDIAN_SIZE",'
                    'BUCKET_INTERVAL=0,APPEND_OUTPUT_FIELD_NAME=false)',
                    "ROOT_SOURCE =  NODE_2"],
                   STUDY, ["EXCLUDE_COND OQ6M597"])
    lines += graph("QteDiag", "Per symbol and day: time-weighted NBBO spread in bps and NBBO depth in USD (bid and ask side, averaged).",
                   [f"NODE_1 = {VALID_NBBO}", "NODE_1_TICK_TYPE = NBBO",
                    'NODE_2 = ADD_FIELDS(FIELDS="double SPREAD_BPS=20000.0*(ASK_PRICE-BID_PRICE)/(ASK_PRICE+BID_PRICE),'
                    'double DEPTH_USD=(BID_SIZE*BID_PRICE+ASK_SIZE*ASK_PRICE)/2")',
                    "NODE_2_SOURCE =  NODE_1..IF",
                    'ROOT = COMPUTE(COMPUTE="TW_AVERAGE(INPUT_FIELD_NAME=SPREAD_BPS) SPREAD_BPS,TW_AVERAGE(INPUT_FIELD_NAME=DEPTH_USD) DEPTH_USD",'
                    'BUCKET_INTERVAL=0,APPEND_OUTPUT_FIELD_NAME=false)',
                    "ROOT_SOURCE =  NODE_2"],
                   STUDY)
    lines += ["[_meta]", "ApplyTimesDaily = 0", "start = 20260415093000000", "end = 20260415160000000",
              "execute_based_on_query_structure = 1", "file_version = 1.0", "RunningQuery = 0", "SYMBOL_DATE = ",
              "TZ = EST5EDT", "USER_NAME = Claude", ""]
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))
    print(f"wrote {os.path.abspath(OUT)}")


if __name__ == "__main__":
    main()
