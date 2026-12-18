#!/usr/bin/env python3
"""
Derive ForBessel_Lead.otq from ForBessel_Dash.otq: does the Bessel book imbalance precede trades?

[LeadSnapshot] = the BesselImbalance graph (same book, NORM, X, Bessel J) extended with
  IMB_J   = (ASK_J  - BID_J ) / (ASK_J  + BID_J ),  ASK_J / BID_J  = sum of J   per side
  IMB_J2  = (ASK_J2 - BID_J2) / (ASK_J2 + BID_J2),  ASK_J2 / BID_J2 = sum of J^2 per side
  FWD_AVG = average trade price in (T, T + $FWD_SEC], FWD_N = number of those trades
            (JOIN_WITH_AGGREGATED_WINDOW with PASS_SOURCE_DELAY_MSEC = $FWD_DELAY_MSEC = -1000*$FWD_SEC:
             each snapshot is joined with the trade window that ends $FWD_SEC after it)
  FWD_MOVE = FWD_AVG - MID   (where trades go next, relative to the mid at T)
  CORR_J / CORR_J2 = Pearson correlation (from running sums; CORR_N = snapshots used) of IMB_J / IMB_J2 with FWD_MOVE over the trailing
            $CORR_WINDOW seconds of snapshots. FWD_MOVE looks ahead, so the value at T uses trades
            up to T + $FWD_SEC: a research view, not a live trading signal.
  NXT_FLOW = (buy - sell) / known-aggressor volume of the trades in the next bucket (T, T + $BUCKET];
            CORR_FLOW_J / CORR_FLOW_J2 = rolling correlation of IMB_J / IMB_J2 with NXT_FLOW.
  Snapshots with no trade in the forward window are dropped.
[Trades] is copied unchanged. Every edit is an exact text replacement that must match exactly once.
"""
import re
import sys

SRC = r"<WORK_DIR>\ForBessel_Dash.otq"
DST = r"<WORK_DIR>\ForBessel_Lead.otq"
START, END = "20261009060540854", "20261016060540854"   # 7 days, New York time, same 30 s grid as before


def rep(text, old, new, count=1):
    found = text.count(old)
    if found != count:
        sys.exit(f"expected {count} x {old[:70]!r}, found {found}")
    return text.replace(old, new)


def section(text, name):
    m = re.search(rf"^\[{re.escape(name)}\]\n.*?(?=^\[)", text, re.S | re.M)
    if not m:
        sys.exit(f"section [{name}] not found")
    return m.group(0)


def main():
    src = open(SRC, encoding="utf-8").read()
    s = section(src, "BesselImbalance")
    s = rep(s, "[BesselImbalance]\n", "[LeadSnapshot]\n")
    s = re.sub(r"^COMMENT = .*$", "COMMENT = " + " ".join(__doc__.split("[LeadSnapshot] = ")[1].split("[Trades]")[0].split()),
               s, count=1, flags=re.M)
    # per-side sums of J and J^2
    s = rep(s, "double JB = 0;\\\n", "double JB = 0;\\\ndouble JA2 = 0;\\\ndouble JB2 = 0;\\\n")
    s = rep(s, "JA = BESSEL_J; ISA = 1;", "JA = BESSEL_J; JA2 = BESSEL_J * BESSEL_J; ISA = 1;")
    s = rep(s, "JB = BESSEL_J; ISB = 1;", "JB = BESSEL_J; JB2 = BESSEL_J * BESSEL_J; ISB = 1;")
    s = rep(s, "SUM(INPUT_FIELD_NAME='JA') ASK_J, SUM(INPUT_FIELD_NAME='JB') BID_J,",
            "SUM(INPUT_FIELD_NAME='JA') ASK_J, SUM(INPUT_FIELD_NAME='JB') BID_J, "
            "SUM(INPUT_FIELD_NAME='JA2') ASK_J2, SUM(INPUT_FIELD_NAME='JB2') BID_J2,")
    s = rep(s, "double IMBALANCE = NAN();\\\n", "double IMB_J = NAN();\\\ndouble IMB_J2 = NAN();\\\n")
    s = rep(s, "if (ASK_J + BID_J != 0) { IMBALANCE = (ASK_J - BID_J) / (ASK_J + BID_J); }\")",
            "if (ASK_J + BID_J != 0) { IMB_J = (ASK_J - BID_J) / (ASK_J + BID_J); }\\\n"
            "if (ASK_J2 + BID_J2 != 0) { IMB_J2 = (ASK_J2 - BID_J2) / (ASK_J2 + BID_J2); }\")")
    # the old output node becomes an internal node; forward-trade join and rolling correlation follow
    s = rep(s, 'ROOT = PASSTHROUGH(FIELDS="MID,IMBALANCE,ASK_J,BID_J,ASK_LEVELS,BID_LEVELS,NORM,ASK_PRICE1,BID_PRICE1")\n',
            'NODE_15 = PASSTHROUGH(FIELDS="MID,IMB_J,IMB_J2,ASK_J,BID_J,ASK_J2,BID_J2,ASK_LEVELS,BID_LEVELS,NORM")\n')
    s = rep(s, "ROOT_EP_PARAMETERS_FLAG = 0\nROOT_SOURCE =  NODE_11\nROOT_X = 600\nROOT_Y = 1500\n",
            "NODE_15_SOURCE =  NODE_11\nNODE_15_X = 600\nNODE_15_Y = 1500\n" + EXTRA_NODES)
    s = rep(s, "PARAMETER = WINDOW 86400\n",
            "PARAMETER = WINDOW 86400\nPARAMETER = FWD_SEC 600\nPARAMETER = FWD_DELAY_MSEC -600000\n"
            "PARAMETER = CORR_WINDOW 86400\nPARAMETER = NEXT_DELAY_MSEC -30000\n")
    trades = section(src, "Trades")
    meta = section(src + "\n[", "_meta")
    meta = re.sub(r"^start = \d+$", f"start = {START}", meta, count=1, flags=re.M)
    meta = re.sub(r"^end = \d+$", f"end = {END}", meta, count=1, flags=re.M)
    open(DST, "w", encoding="utf-8").write("\n" + s + trades + meta.rstrip("\n[") + "\n")
    print(f"wrote {DST}")


EXTRA_NODES = r"""NODE_20 = PASSTHROUGH(FIELDS="PRICE")
NODE_20_COMMENT = Raw trades: the forward window averages these.
NODE_20_NAME = TA
NODE_20_TICK_TYPE = TRD
NODE_20_X = 300
NODE_20_Y = 1500
NODE_21 = PASSTHROUGH
NODE_21_NAME = SP
NODE_21_SOURCE =  NODE_33
NODE_21_X = 600
NODE_21_Y = 1620
NODE_22 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="AVERAGE(INPUT_FIELD_NAME='PRICE') FWD_AVG, NUM_TICKS FWD_N",BUCKET_INTERVAL="$FWD_SEC",PASS_SOURCE_DELAY_MSEC="$FWD_DELAY_MSEC",AGGREGATION_SOURCE=TA,PASS_SOURCE=SP,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW)
NODE_22_COMMENT = Negative PASS_SOURCE_DELAY_MSEC: each snapshot at T is joined with the trades in (T, T + FWD_SEC]. Keep FWD_DELAY_MSEC = -1000 * FWD_SEC. The window does not reach across New York midnight, so the last FWD_SEC of each day get no trades and are dropped.
NODE_22_SOURCE =  NODE_20 NODE_21
NODE_22_X = 450
NODE_22_Y = 1740
NODE_23 = WHERE_CLAUSE(WHERE="FWD_N > 0 AND MID > 0")
NODE_23_SOURCE =  NODE_22
NODE_23_X = 450
NODE_23_Y = 1860
NODE_30 = PASSTHROUGH(FIELDS="SIZE,AGGRESSOR_SIDE")
NODE_30_COMMENT = Raw trades with aggressor side, for the next-bucket trade direction.
NODE_30_TICK_TYPE = TRD
NODE_30_X = 150
NODE_30_Y = 1860
NODE_31 = PER_TICK_SCRIPT(SCRIPT="double SV = 0;\
double KV = 0;\
if (AGGRESSOR_SIDE == 'B') { SV = SIZE; KV = SIZE; }\
if (AGGRESSOR_SIDE == 'S') { SV = -SIZE; KV = SIZE; }")
NODE_31_COMMENT = SV = signed size (+buyer-initiated, -seller-initiated), KV = size of trades with a known aggressor side.
NODE_31_NAME = TB
NODE_31_SOURCE =  NODE_30
NODE_31_X = 150
NODE_31_Y = 1980
NODE_32 = PASSTHROUGH
NODE_32_NAME = SQ
NODE_32_SOURCE =  NODE_15
NODE_32_X = 450
NODE_32_Y = 1980
NODE_33 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="SUM(INPUT_FIELD_NAME='SV') NXT_SV, SUM(INPUT_FIELD_NAME='KV') NXT_KV",BUCKET_INTERVAL="$BUCKET",PASS_SOURCE_DELAY_MSEC="$NEXT_DELAY_MSEC",AGGREGATION_SOURCE=TB,PASS_SOURCE=SQ,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW)
NODE_33_COMMENT = Each snapshot at T joined with the trades in the next bucket (T, T + BUCKET]. Keep NEXT_DELAY_MSEC = -1000 * BUCKET. Placed before the FWD_SEC join so its snapshots arrive in time order.
NODE_33_SOURCE =  NODE_31 NODE_32
NODE_33_X = 300
NODE_33_Y = 2100
NODE_24 = PER_TICK_SCRIPT(SCRIPT="double FWD_MOVE = FWD_AVG - MID;\
double NXT_FLOW = NAN();\
double C_ONE = 1;\
double C_Y = FWD_MOVE;\
double C_YY = FWD_MOVE * FWD_MOVE;\
double C_X1 = IMB_J;\
double C_X1X1 = IMB_J * IMB_J;\
double C_X1Y = IMB_J * FWD_MOVE;\
double C_X2 = IMB_J2;\
double C_X2X2 = IMB_J2 * IMB_J2;\
double C_X2Y = IMB_J2 * FWD_MOVE;\
double F_ONE = 0;\
double F_Y = 0;\
double F_YY = 0;\
double F_X1 = 0;\
double F_X1X1 = 0;\
double F_X1Y = 0;\
double F_X2 = 0;\
double F_X2X2 = 0;\
double F_X2Y = 0;\
if (NXT_KV > 0) {\
    NXT_FLOW = NXT_SV / NXT_KV;\
    F_ONE = 1;\
    F_Y = NXT_FLOW;\
    F_YY = NXT_FLOW * NXT_FLOW;\
    F_X1 = IMB_J;\
    F_X1X1 = IMB_J * IMB_J;\
    F_X1Y = IMB_J * NXT_FLOW;\
    F_X2 = IMB_J2;\
    F_X2X2 = IMB_J2 * IMB_J2;\
    F_X2Y = IMB_J2 * NXT_FLOW;\
}")
NODE_24_COMMENT = FWD_MOVE, NXT_FLOW = (buy - sell) / known-side volume in the next bucket, and the terms for Pearson's r from running sums (C_* vs FWD_MOVE, F_* vs NXT_FLOW; F_* are 0 when the next bucket has no known-side trade).
NODE_24_SOURCE =  NODE_23..IF
NODE_24_X = 450
NODE_24_Y = 2220
NODE_25 = PASSTHROUGH
NODE_25_NAME = CA
NODE_25_SOURCE =  NODE_24
NODE_25_X = 300
NODE_25_Y = 2340
NODE_26 = PASSTHROUGH
NODE_26_NAME = CP
NODE_26_SOURCE =  NODE_24
NODE_26_X = 600
NODE_26_Y = 2340
NODE_27 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="SUM(INPUT_FIELD_NAME='C_ONE') S_N, SUM(INPUT_FIELD_NAME='C_Y') S_Y, SUM(INPUT_FIELD_NAME='C_YY') S_YY, SUM(INPUT_FIELD_NAME='C_X1') S_X1, SUM(INPUT_FIELD_NAME='C_X1X1') S_X1X1, SUM(INPUT_FIELD_NAME='C_X1Y') S_X1Y, SUM(INPUT_FIELD_NAME='C_X2') S_X2, SUM(INPUT_FIELD_NAME='C_X2X2') S_X2X2, SUM(INPUT_FIELD_NAME='C_X2Y') S_X2Y, SUM(INPUT_FIELD_NAME='F_ONE') T_N, SUM(INPUT_FIELD_NAME='F_Y') T_Y, SUM(INPUT_FIELD_NAME='F_YY') T_YY, SUM(INPUT_FIELD_NAME='F_X1') T_X1, SUM(INPUT_FIELD_NAME='F_X1X1') T_X1X1, SUM(INPUT_FIELD_NAME='F_X1Y') T_X1Y, SUM(INPUT_FIELD_NAME='F_X2') T_X2, SUM(INPUT_FIELD_NAME='F_X2X2') T_X2X2, SUM(INPUT_FIELD_NAME='F_X2Y') T_X2Y",BUCKET_INTERVAL="$CORR_WINDOW",AGGREGATION_SOURCE=CA,PASS_SOURCE=CP,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW)
NODE_27_COMMENT = Running sums over the trailing CORR_WINDOW seconds of snapshots (incl. the current one).
NODE_27_SOURCE =  NODE_25 NODE_26
NODE_27_X = 450
NODE_27_Y = 2460
NODE_28 = PER_TICK_SCRIPT(SCRIPT="double CORR_J = NAN();\
double CORR_J2 = NAN();\
double CORR_N = S_N;\
double CORR_FLOW_J = NAN();\
double CORR_FLOW_J2 = NAN();\
double CORR_FLOW_N = T_N;\
double LOCAL::VY = 0;\
double LOCAL::V1 = 0;\
double LOCAL::V2 = 0;\
LOCAL::VY = S_N * S_YY - S_Y * S_Y;\
LOCAL::V1 = S_N * S_X1X1 - S_X1 * S_X1;\
LOCAL::V2 = S_N * S_X2X2 - S_X2 * S_X2;\
if (S_N > 2 && LOCAL::VY > 0 && LOCAL::V1 > 0) { CORR_J = (S_N * S_X1Y - S_X1 * S_Y) / SQRT(LOCAL::V1 * LOCAL::VY); }\
if (S_N > 2 && LOCAL::VY > 0 && LOCAL::V2 > 0) { CORR_J2 = (S_N * S_X2Y - S_X2 * S_Y) / SQRT(LOCAL::V2 * LOCAL::VY); }\
LOCAL::VY = T_N * T_YY - T_Y * T_Y;\
LOCAL::V1 = T_N * T_X1X1 - T_X1 * T_X1;\
LOCAL::V2 = T_N * T_X2X2 - T_X2 * T_X2;\
if (T_N > 2 && LOCAL::VY > 0 && LOCAL::V1 > 0) { CORR_FLOW_J = (T_N * T_X1Y - T_X1 * T_Y) / SQRT(LOCAL::V1 * LOCAL::VY); }\
if (T_N > 2 && LOCAL::VY > 0 && LOCAL::V2 > 0) { CORR_FLOW_J2 = (T_N * T_X2Y - T_X2 * T_Y) / SQRT(LOCAL::V2 * LOCAL::VY); }")
NODE_28_COMMENT = Pearson r = (n*Sxy - Sx*Sy) / sqrt((n*Sxx - Sx^2) * (n*Syy - Sy^2)).
NODE_28_SOURCE =  NODE_27
NODE_28_X = 450
NODE_28_Y = 2580
ROOT = PASSTHROUGH(FIELDS="MID,IMB_J,IMB_J2,ASK_J,BID_J,ASK_J2,BID_J2,ASK_LEVELS,BID_LEVELS,NORM,FWD_AVG,FWD_N,FWD_MOVE,NXT_FLOW,CORR_J,CORR_J2,CORR_N,CORR_FLOW_J,CORR_FLOW_J2,CORR_FLOW_N")
ROOT_SOURCE =  NODE_28
ROOT_X = 450
ROOT_Y = 2700
"""

if __name__ == "__main__":
    main()
