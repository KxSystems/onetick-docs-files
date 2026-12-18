#!/usr/bin/env python3
"""
Generate CancelImpact.otq: trades before / during / after the life of every cancelled order.

For each cancelled order (PRL_FULL UPDATE_TYPE='D') of $SYMBOL:
  before = trades in [add - $WIN_SEC, add)           (trailing JOIN_WITH_AGGREGATED_WINDOW on the add tick)
  during = trades in (add, cancel]                    (cumulative trade counters stored at add, read back at cancel)
  after  = trades in (cancel, cancel + $WIN_SEC]      (forward JOIN_WITH_AGGREGATED_WINDOW on the cancel tick)
The order is followed by ORIGINAL_ORDER_ID (stable across modifies) in a tick set inside PER_TICK_SCRIPT: inserted
on its add, removed on its full fill (F) or cancel (D). Orders added before the query start are skipped.

Queries:
  CancelEvents   one row per cancelled order with all three windows
  CancelSummary  averages per SIDE and order-lifetime bucket (rows that have trades in all three windows)
"""
OUT = r"<WORK_DIR>\CancelImpact.otq"
WINS = ("B", "D", "AF")          # before, during, after
AGG = ("N", "V", "PV", "BV", "SV")


def script(lines):
    return "\\\n".join(l.replace('"', '\\"') for l in lines)


def jwaw_aggr(prefix):
    return ", ".join(f"SUM(INPUT_FIELD_NAME='T{a}') {prefix}_{a}" for a in AGG)


UNIFIED = ("UPDATE_TYPE string[1],ORIGINAL_ORDER_ID string[20],BUY_SELL_FLAG int,PRICE double,SIZE int,OLD_SIZE int,"
           "OLD_PRICE_LEVEL int,PRICE_LEVEL int,AGGRESSOR_SIDE string[1],"
           + ",".join(f"B_{a} double" for a in AGG))

TRACK = script([
    "static double LOCAL::CN = 0;", "static double LOCAL::CV = 0;", "static double LOCAL::CPV = 0;",
    "static double LOCAL::CBV = 0;", "static double LOCAL::CSV = 0;", "static double LOCAL::LTP = NAN();",
    'static TICK_SET_UNORDERED LOCAL::ORD("LATEST_TICK", 500000, "ORIGINAL_ORDER_ID");',
    "static TICK_SET_TICK LOCAL::T;",
    "static long LOCAL::MS_T = 0;",
] + [f"static double LOCAL::M{a} = 0;" for a in AGG] + [f"double X_{a} = 0;" for a in AGG] + [
    "double S_CN = 0;", "double S_CV = 0;", "double S_CPV = 0;", "double S_CBV = 0;", "double S_CSV = 0;",
    "double S_LTP = NAN();", "long S_T = 0;",
    "long FOUND = 0;", "double LIFE_MS = NAN();", "double LTP_ADD = NAN();", "double LTP_CXL = NAN();",
] + [f"double D_{a} = 0;" for a in AGG] + [
    'if (UPDATE_TYPE == "T") {',
    "    LOCAL::CN = LOCAL::CN + 1;", "    LOCAL::CV = LOCAL::CV + SIZE;", "    LOCAL::CPV = LOCAL::CPV + PRICE * SIZE;",
    '    if (AGGRESSOR_SIDE == "B") { LOCAL::CBV = LOCAL::CBV + SIZE; }',
    '    if (AGGRESSOR_SIDE == "S") { LOCAL::CSV = LOCAL::CSV + SIZE; }',
    "    LOCAL::LTP = PRICE;",
    # trades of the current millisecond so far: JWAW windows are anchored at millisecond resolution
    "    if (TIMESTAMP != LOCAL::MS_T) { LOCAL::MS_T = TIMESTAMP; LOCAL::MN = 0; LOCAL::MV = 0; LOCAL::MPV = 0; LOCAL::MBV = 0; LOCAL::MSV = 0; }",
    "    LOCAL::MN = LOCAL::MN + 1;", "    LOCAL::MV = LOCAL::MV + SIZE;", "    LOCAL::MPV = LOCAL::MPV + PRICE * SIZE;",
    '    if (AGGRESSOR_SIDE == "B") { LOCAL::MBV = LOCAL::MBV + SIZE; }',
    '    if (AGGRESSOR_SIDE == "S") { LOCAL::MSV = LOCAL::MSV + SIZE; }',
    "}",
    'if (UPDATE_TYPE != "T" && TIMESTAMP == LOCAL::MS_T) {',
] + [f"    X_{a} = LOCAL::M{a};" for a in AGG] + [
    "}",
    'if (UPDATE_TYPE == "A") {',
    # BEFORE from JWAW is [add_ms - WIN, add_ms): add the trades of the add's own millisecond that came before it
] + [f"    if (!(B_{a} >= 0)) {{ B_{a} = 0; }}" for a in AGG] + [f"    B_{a} = B_{a} + X_{a};" for a in AGG] + [
    "    S_CN = LOCAL::CN;", "    S_CV = LOCAL::CV;", "    S_CPV = LOCAL::CPV;", "    S_CBV = LOCAL::CBV;", "    S_CSV = LOCAL::CSV;",
    "    S_LTP = LOCAL::LTP;", "    S_T = TIMESTAMP;",
    "    LOCAL::ORD.INSERT(LOCAL::OUTPUT_TICK);",
    "}",
    'if (UPDATE_TYPE == "F") { ERASE_FROM_TICK_SET(LOCAL::ORD, ORIGINAL_ORDER_ID); }',
    'if (UPDATE_TYPE == "D") {',
    "    if (FIND(LOCAL::ORD, LOCAL::T, ORIGINAL_ORDER_ID)) {",
    "        FOUND = 1;",
    '        LIFE_MS = TIMESTAMP - LOCAL::T.GET_LONG_VALUE("S_T");',
    '        LTP_ADD = LOCAL::T.GET_DOUBLE_VALUE("S_LTP");',
    "        LTP_CXL = LOCAL::LTP;",
] + [f'        B_{a} = LOCAL::T.GET_DOUBLE_VALUE("B_{a}");' for a in AGG] + [
    f'        D_{a} = LOCAL::C{a} - LOCAL::T.GET_DOUBLE_VALUE("S_C{a}");' for a in AGG] + [
    "        ERASE_FROM_TICK_SET(LOCAL::ORD, ORIGINAL_ORDER_ID);",
    "    }",
    "}",
])

EVENT_FIELDS = (["ORIGINAL_ORDER_ID", "BUY_SELL_FLAG", "PRICE", "OLD_SIZE", "OLD_PRICE_LEVEL", "LIFE_MS",
                 "LTP_ADD", "LTP_CXL"] + [f"{w}_{a}" for w in WINS + ("X",) for a in AGG])
TABLE2 = ",".join(f"{f} {'string[20]' if f == 'ORIGINAL_ORDER_ID' else 'int' if f in ('BUY_SELL_FLAG', 'OLD_SIZE', 'OLD_PRICE_LEVEL') else 'double'}"
                  for f in EVENT_FIELDS)

METRICS = script([
    'string SIDE = "ASK";', "double SGN = -1;", 'string LIFE_BUCKET = "4: >10s";', "double REF = LTP_ADD;",
    "double ORDER_DIST_BP = NAN();", "long ALL3 = 0;",
] + [f"double {w}_{m} = NAN();" for w in WINS for m in ("VWAP", "AVG_SIZE", "MOVE_BP", "FLOW", "VOL_PER_S")] + [
    'if (BUY_SELL_FLAG == 0) { SIDE = "BID"; SGN = 1; }',
    # AFTER from JWAW is (cancel_ms, cancel_ms + WIN]: drop the trades of the cancel's millisecond up to the cancel
] + [f"if (!(AF_{a} >= 0)) {{ AF_{a} = 0; }}" for a in AGG] + [f"AF_{a} = AF_{a} - X_{a};" for a in AGG] + [
    'if (LIFE_MS <= 10000) { LIFE_BUCKET = "3: 1-10s"; }',
    'if (LIFE_MS <= 1000) { LIFE_BUCKET = "2: 100ms-1s"; }',
    'if (LIFE_MS <= 100) { LIFE_BUCKET = "1: <=100ms"; }',
] + [l for w in WINS for l in (
    f"if ({w}_V > 0) {{ {w}_VWAP = {w}_PV / {w}_V; {w}_AVG_SIZE = {w}_V / {w}_N; }}",
    f"if ({w}_V > 0 && REF > 0) {{ {w}_MOVE_BP = SGN * ({w}_VWAP - REF) / REF * 10000; }}",
    f"if ({w}_BV + {w}_SV > 0) {{ {w}_FLOW = SGN * ({w}_BV - {w}_SV) / ({w}_BV + {w}_SV); }}",
)] + [
    "B_VOL_PER_S = B_V / $WIN_SEC;", "AF_VOL_PER_S = AF_V / $WIN_SEC;",
    "if (LIFE_MS > 0) { D_VOL_PER_S = D_V / (LIFE_MS / 1000); }",
    "if (REF > 0) { ORDER_DIST_BP = SGN * (REF - PRICE) / REF * 10000; }",
    "if (B_N > 0 && D_N > 0 && AF_N > 0) { ALL3 = 1; }",
])

OUT_FIELDS = (["SIDE", "ORIGINAL_ORDER_ID", "PRICE", "OLD_SIZE", "OLD_PRICE_LEVEL", "LIFE_MS", "LIFE_BUCKET",
               "LTP_ADD", "LTP_CXL", "ORDER_DIST_BP"]
              + [f"{w}_{m}" for w in WINS for m in ("N", "V", "VWAP", "AVG_SIZE", "VOL_PER_S", "MOVE_BP", "FLOW")]
              + ["ALL3"])

SUMMARY = ", ".join(["NUM_TICKS CANCELS", "AVERAGE(INPUT_FIELD_NAME='OLD_SIZE') AVG_CXL_SIZE",
                     "AVERAGE(INPUT_FIELD_NAME='LIFE_MS') AVG_LIFE_MS",
                     "AVERAGE(INPUT_FIELD_NAME='ORDER_DIST_BP') AVG_ORDER_DIST_BP"]
                    + [f"AVERAGE(INPUT_FIELD_NAME='{w}_{m}') {w}_{m}" for m in ("MOVE_BP", "FLOW", "AVG_SIZE", "VOL_PER_S")
                       for w in WINS])


def graph(name, comment, summary):
    n = [
        ('NODE_1 = PASSTHROUGH(FIELDS="PRICE,SIZE,AGGRESSOR_SIDE")', "NODE_1_TICK_TYPE = TRD", "NODE_1_X = 100", "NODE_1_Y = 60",
         "NODE_1_COMMENT = Trades."),
        ("NODE_2 = PER_TICK_SCRIPT(SCRIPT=\"" + script([
            "double TN = 1;", "double TV = SIZE;", "double TPV = PRICE * SIZE;", "double TBV = 0;", "double TSV = 0;",
            'if (AGGRESSOR_SIDE == "B") { TBV = SIZE; }', 'if (AGGRESSOR_SIDE == "S") { TSV = SIZE; }']) + "\")",
         "NODE_2_SOURCE =  NODE_1", "NODE_2_NAME = TA", "NODE_2_X = 100", "NODE_2_Y = 200",
         "NODE_2_COMMENT = Per trade: count, volume, notional, buyer- and seller-initiated volume (aggregation input of the windows)."),
        ("NODE_3 = WHERE_CLAUSE(WHERE=\"UPDATE_TYPE = 'A' OR UPDATE_TYPE = 'D' OR UPDATE_TYPE = 'F'\")",
         "NODE_3_TICK_TYPE = PRL_FULL", "NODE_3_X = 700", "NODE_3_Y = 60",
         "NODE_3_COMMENT = Order events: add, cancel, full fill."),
        ("NODE_4 = WHERE_CLAUSE(WHERE=\"UPDATE_TYPE = 'A'\")", "NODE_4_SOURCE =  NODE_3..IF", "NODE_4_X = 700", "NODE_4_Y = 200"),
        ("NODE_4P = PASSTHROUGH", "NODE_4P_SOURCE =  NODE_4..IF", "NODE_4P_NAME = PA", "NODE_4P_X = 500", "NODE_4P_Y = 300"),
        (f'NODE_5 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="{jwaw_aggr("B")}",BUCKET_INTERVAL="$WIN_SEC",'
         "AGGREGATION_SOURCE=TA,PASS_SOURCE=PA,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=NEXT_WINDOW)",
         "NODE_5_SOURCE =  NODE_2 NODE_4P", "NODE_5_X = 400", "NODE_5_Y = 420",
         "NODE_5_COMMENT = BEFORE window: trades in [add - WIN_SEC, add), joined to every add."),
        (f'NODE_6 = TABLE(FIELDS="{UNIFIED}")', "NODE_6_SOURCE =  NODE_5", "NODE_6_X = 400", "NODE_6_Y = 540"),
        (f'NODE_7 = TABLE(FIELDS="{UNIFIED}")', "NODE_7_SOURCE =  NODE_4..ELSE", "NODE_7_X = 800", "NODE_7_Y = 540"),
        ("NODE_8 = ADD_FIELDS(FIELDS=\"string[1] UPDATE_TYPE = 'T'\")", "NODE_8_SOURCE =  NODE_1", "NODE_8_X = 100", "NODE_8_Y = 420"),
        (f'NODE_9 = TABLE(FIELDS="{UNIFIED}")', "NODE_9_SOURCE =  NODE_8", "NODE_9_X = 100", "NODE_9_Y = 540"),
        ("NODE_10 = MERGE", "NODE_10_SOURCE =  NODE_9 NODE_6 NODE_7", "NODE_10_X = 400", "NODE_10_Y = 660",
         "NODE_10_COMMENT = Trades, adds (with BEFORE stats), cancels and fills in time order."),
        (f'NODE_11 = PER_TICK_SCRIPT(SCRIPT="{TRACK}")', "NODE_11_SOURCE =  NODE_10", "NODE_11_X = 400", "NODE_11_Y = 780",
         "NODE_11_COMMENT = Running trade totals. On add: store the order with the totals at that moment. On cancel: "
         "DURING = totals now - totals at add, lifetime, BEFORE stats carried from the add."),
        ("NODE_12 = WHERE_CLAUSE(WHERE=\"UPDATE_TYPE = 'D' AND FOUND = 1 AND OLD_SIZE >= $MIN_SIZE AND "
         "OLD_PRICE_LEVEL <= $MAX_LEVEL AND LIFE_MS >= $MIN_LIFE_MS AND LIFE_MS <= $MAX_LIFE_MS\")",
         "NODE_12_SOURCE =  NODE_11", "NODE_12_X = 400", "NODE_12_Y = 900",
         "NODE_12_COMMENT = Cancels of orders seen being added, filtered by size, book level before the cancel, lifetime."),
        ("NODE_12P = PASSTHROUGH", "NODE_12P_SOURCE =  NODE_12..IF", "NODE_12P_NAME = PD", "NODE_12P_X = 400", "NODE_12P_Y = 1000"),
        (f'NODE_13 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="{jwaw_aggr("AF")}",BUCKET_INTERVAL="$WIN_SEC",'
         'AGGREGATION_SOURCE=TA,PASS_SOURCE=PD,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW,'
         'PASS_SOURCE_DELAY_MSEC="$AFTER_DELAY_MSEC")',
         "NODE_13_SOURCE =  NODE_2 NODE_12P", "NODE_13_X = 400", "NODE_13_Y = 1120",
         "NODE_13_COMMENT = AFTER window: trades in (cancel, cancel + WIN_SEC]. AFTER_DELAY_MSEC must be -1000 * WIN_SEC."),
        (f'NODE_14 = TABLE(FIELDS="{TABLE2}")', "NODE_14_SOURCE =  NODE_13", "NODE_14_X = 400", "NODE_14_Y = 1240",
         "NODE_14_COMMENT = Fixed schema (also guards against the JWAW empty-input crash)."),
        (f'NODE_15 = PER_TICK_SCRIPT(SCRIPT="{METRICS}")', "NODE_15_SOURCE =  NODE_14", "NODE_15_X = 400", "NODE_15_Y = 1360",
         "NODE_15_COMMENT = Per window: VWAP, average trade size, volume per second, price move vs last trade before "
         "the add (bp, + = in the direction the order leans: up for bids, down for asks), aggressor flow signed the same way."),
    ]
    if summary:
        n.append(('NODE_16 = WHERE_CLAUSE(WHERE="ALL3 = 1")', "NODE_16_SOURCE =  NODE_15", "NODE_16_X = 400", "NODE_16_Y = 1480"))
        n.append((f'NODE_17 = COMPUTE(COMPUTE="{SUMMARY}",BUCKET_INTERVAL=0,GROUP_BY="SIDE,LIFE_BUCKET",APPEND_OUTPUT_FIELD_NAME=false)',
                  "NODE_17_SOURCE =  NODE_16..IF", "NODE_17_X = 400", "NODE_17_Y = 1600"))
        root = "ROOT = PASSTHROUGH\nROOT_SOURCE =  NODE_17"
    else:
        root = f'ROOT = PASSTHROUGH(FIELDS="{",".join(OUT_FIELDS)}")\nROOT_SOURCE =  NODE_15'
    params = ["SYMBOL NASDAQ::TSM", "WIN_SEC 10", "AFTER_DELAY_MSEC -10000", "MIN_SIZE 1", "MAX_LEVEL 1000000",
              "MIN_LIFE_MS 0", "MAX_LIFE_MS 1000000000"]
    return (f"[{name}]\nCOMMENT = {comment}\nCPU_NUMBER = 1\nNESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE\n"
            "one_to_many_symbol_mapping = 0\n" + "".join(f"PARAMETER = {p}\n" for p in params)
            + "\n".join(l for node in n for l in node) + f"\n{root}\nROOT_X = 400\nROOT_Y = 1720\n"
            "SECURITY = $SYMBOL 0\nSHOW_TEMPLATE =\nTYPE = GRAPH\n\n")


def main():
    doc = " ".join(__doc__.split("Queries:")[0].split("For each")[1].split())
    otq = ("\n" + graph("CancelEvents", "One row per cancelled order. For each" + doc, False)
           + graph("CancelSummary", "Averages per SIDE and lifetime bucket over cancels with trades in all three windows. For each" + doc, True)
           + "[_meta]\nApplyTimesDaily = 0\nstart = 20261015093000000\nend = 20261015103000000\n"
             "execute_based_on_query_structure = 1\nfile_version = 1.0\nRunningQuery = 0\nSYMBOL_DATE =\n"
             "TZ = America/New_York\nUSER_NAME = \n")
    open(OUT, "w", encoding="utf-8").write(otq)
    print(f"wrote {OUT}")


if __name__ == "__main__":
    main()
