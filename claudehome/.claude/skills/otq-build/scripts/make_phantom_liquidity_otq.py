"""Generate spoof/PHANTOM_LIQUIDITY.otq: phantom (non-bona-fide) displayed liquidity screen on NASDAQ::PRL_FULL.

Layout follows the user's QueryDesigner edit of v1 (2026-11-04): main chain in one column at X=1057,
~250 px apart, book branch to the right (X=1557), trade branches to the left (X=557). Every side input sits
one row above the node it joins, so no connector runs the length of the graph (the look-ahead window
gets its own TRD source next to it).

Graphs: Episodes (history, with 5 s look-ahead), Summary (per side / MPID totals), Warnings (real-time rule,
no look-ahead, output at the cancel), WarningsConfirmed (Warnings + the 5 s look-ahead confirmation, i.e. 5 s late).

Learned on CLOUDDEV, 2026-11-04:
  - FIRST/LAST of an nsectime field (EXCH_TIME) inside COMPUTE needs EXPECT_LARGE_INTS=true (ERR_00188864TEWHW).
  - NASDAQ::TRD AGGRESSOR_SIDE is B / S, empty for hidden executions (TRADE_TYPE=H).
  - JOIN_BY_TIME drops the fields of a source whose first tick comes after the leader's; running trade volume
    therefore comes in through JOIN_WITH_AGGREGATED_WINDOW(BUCKET_INTERVAL=0).
  - JOIN_WITH_AGGREGATED_WINDOW with BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW failed with "map::at" (ERR_00000707AAAAA).
  - NESTED_OTQ(THIS::Episodes) returned nothing, so Summary / Warnings repeat the core nodes instead.
"""
import os

OUT = os.path.join(os.path.dirname(__file__), "..", "spoof", "PHANTOM_LIQUIDITY.otq")

MAIN_X, RIGHT_X, LEFT_X = 1057, 1557, 557
Y0, DY = 116, 250

PARAMS = [
    ("MIN_SIZE", "1000"),          # displayed shares that count as "large"
    ("MAX_EXEC_RATIO", "0.05"),    # at most this share of the peak size executed
    ("NEAR_BPS", "5"),             # cancelled within this many bps of the opposite best = "near the touch"
    ("DEPTH_LEVELS", "5"),         # book depth (levels per side) for DEPTH_SHARE
    ("AFTER_SEC", "5"),            # look-ahead window for "did the market trade through the cancelled price"
    ("MIN_DEPTH_SHARE", "0.5"),    # warning: the order was at least this share of its side's displayed depth
    ("MAX_LIFE_SEC", "2"),         # warning: displayed at most this long
    ("REPEAT_WINDOW_SEC", "600"),  # warning: look-back window for repetition on the same side
    ("ESCALATE_COUNT", "3"),       # warning: this many warnings on one side within the window -> ESCALATE
]
SYMBOLS = ["NASDAQ::MU", "NASDAQ::ASML"]

HELPERS = ("int CXL_SIZE=CASE(UPDATE_TYPE,'D',OLD_SIZE,0),"
           "int CXL_LEVEL=CASE(UPDATE_TYPE,'D',OLD_PRICE_LEVEL,0),"
           "int MOVE_AWAY=CASE(UPDATE_TYPE='M' AND ((BUY_SELL_FLAG=0 AND PRICE<OLD_PRICE) OR (BUY_SELL_FLAG=1 AND PRICE>OLD_PRICE)),true,1,0),"
           "int SIZE_CUT=CASE(UPDATE_TYPE='M' AND SIZE<OLD_SIZE,true,OLD_SIZE-SIZE,0),"
           "int LVL=CASE(PRICE_LEVEL>0,true,PRICE_LEVEL,999999),"
           "double EV_PRICE=CASE(UPDATE_TYPE,'D',OLD_PRICE,PRICE),"
           "int EV_SIZE=CASE(UPDATE_TYPE,'D',OLD_SIZE,SIZE),"
           "int EV_LEVEL=CASE(UPDATE_TYPE,'D',OLD_PRICE_LEVEL,PRICE_LEVEL)")

MID = "((BEST_BID_PRICE+BEST_ASK_PRICE)/2)"
CONTEXT = (f"double MID={MID},"
           f"double DIST_BPS=CASE(BUY_SELL_FLAG,0,BEST_ASK_PRICE-EV_PRICE,EV_PRICE-BEST_BID_PRICE)/{MID}*10000,"
           "double DEPTH_SHARE=CASE(EV_LEVEL>0 AND EV_LEVEL<=$DEPTH_LEVELS,true,"
           "CASE(BUY_SELL_FLAG,0,1.0*EV_SIZE/(BID_SIZE+CASE(UPDATE_TYPE,'D',EV_SIZE,0)),"
           "1.0*EV_SIZE/(ASK_SIZE+CASE(UPDATE_TYPE,'D',EV_SIZE,0))),0.0)")

LIFECYCLE = ",".join([
    "FIRST(INPUT_FIELD_NAME=BUY_SELL_FLAG) SIDE_FLAG",
    "FIRST(INPUT_FIELD_NAME=PART_ID) PART_ID",
    "FIRST(INPUT_FIELD_NAME=EXCH_TIME,EXPECT_LARGE_INTS=true) T_FIRST",
    "LAST(INPUT_FIELD_NAME=EXCH_TIME,EXPECT_LARGE_INTS=true) T_LAST",
    "FIRST(INPUT_FIELD_NAME=PRICE) FIRST_PRICE",
    "LAST(INPUT_FIELD_NAME=EV_PRICE) CXL_PRICE",
    "HIGH(INPUT_FIELD_NAME=SIZE) MAX_SIZE",
    "SUM(INPUT_FIELD_NAME=FILL_SIZE) FILLED",
    "SUM(INPUT_FIELD_NAME=CXL_SIZE) CANCELLED",
    "SUM(INPUT_FIELD_NAME=SIZE_CUT) SIZE_CUT",
    "SUM(INPUT_FIELD_NAME=MOVE_AWAY) N_MOVE_AWAY",
    "LOW(INPUT_FIELD_NAME=LVL) BEST_LEVEL",
    "LAST(INPUT_FIELD_NAME=CXL_LEVEL) CXL_LEVEL",
    "LOW(INPUT_FIELD_NAME=DIST_BPS) MIN_DIST_BPS",
    "LAST(INPUT_FIELD_NAME=DIST_BPS) CXL_DIST_BPS",
    "HIGH(INPUT_FIELD_NAME=DEPTH_SHARE) MAX_DEPTH_SHARE",
    "LAST(INPUT_FIELD_NAME=MID) CXL_MID",
    "FIRST(INPUT_FIELD_NAME=CUM_VOL) VOL0",
    "LAST(INPUT_FIELD_NAME=CUM_VOL) VOL1",
    "FIRST(INPUT_FIELD_NAME=CUM_BUY_VOL) BUY0",
    "LAST(INPUT_FIELD_NAME=CUM_BUY_VOL) BUY1",
    "FIRST(INPUT_FIELD_NAME=CUM_SELL_VOL) SELL0",
    "LAST(INPUT_FIELD_NAME=CUM_SELL_VOL) SELL1",
    "LAST(INPUT_FIELD_NAME=UPDATE_TYPE) END_TYPE",
    "NUM_TICKS() N_EVENTS",
])

DERIVED = ("string[3] SIDE=CASE(SIDE_FLAG,0,'BID','ASK'),"
           "double EXEC_RATIO=1.0*FILLED/MAX_SIZE,"
           "double LIFE_SEC=DATEDIFF('millisecond',T_FIRST,T_LAST)/1000.0,"
           "double NOTIONAL=MAX_SIZE*FIRST_PRICE,"
           "int NEAR_TOUCH=CASE(CXL_DIST_BPS<=$NEAR_BPS,true,1,0),"
           "double MKT_VOL_LIFE=VOL1-VOL0,"
           "double OPP_AGGR_VOL_LIFE=CASE(SIDE_FLAG,0,BUY1-BUY0,SELL1-SELL0),"
           "double SAME_AGGR_VOL_LIFE=CASE(SIDE_FLAG,0,SELL1-SELL0,BUY1-BUY0),"
           "double DISPLAY_X_TRADED=CASE(VOL1-VOL0>0,true,MAX_SIZE/(VOL1-VOL0),NAN())")

AFTER = ("int TRADED_THROUGH_AFTER=CASE(SIDE_FLAG,0,CASE(LO_AFTER<=CXL_PRICE,true,1,0),CASE(HI_AFTER>=CXL_PRICE,true,1,0)),"
         "double MOVE_AFTER_BPS=CASE(SIDE_FLAG,0,CXL_MID-LO_AFTER,HI_AFTER-CXL_MID)/CXL_MID*10000")

EPISODE_FIELDS = ("ORIGINAL_ORDER_ID,SIDE,PART_ID,T_FIRST,T_LAST,LIFE_SEC,FIRST_PRICE,CXL_PRICE,MAX_SIZE,NOTIONAL,"
                  "FILLED,CANCELLED,EXEC_RATIO,SIZE_CUT,N_MOVE_AWAY,MIN_DIST_BPS,CXL_DIST_BPS,NEAR_TOUCH,MAX_DEPTH_SHARE,"
                  "BEST_LEVEL,CXL_LEVEL,MKT_VOL_LIFE,OPP_AGGR_VOL_LIFE,SAME_AGGR_VOL_LIFE,DISPLAY_X_TRADED,"
                  "LO_AFTER,HI_AFTER,VOL_AFTER,TRADED_THROUGH_AFTER,MOVE_AFTER_BPS,N_EVENTS")

SUMMARY = ",".join([
    "NUM_TICKS() N_EPISODES",
    "SUM(INPUT_FIELD_NAME=NEAR_TOUCH) N_NEAR_TOUCH",
    "SUM(INPUT_FIELD_NAME=TRADED_THROUGH_AFTER) N_TRADED_THROUGH",
    "SUM(INPUT_FIELD_NAME=MAX_SIZE) PHANTOM_SHARES",
    "SUM(INPUT_FIELD_NAME=NOTIONAL) PHANTOM_NOTIONAL",
    "HIGH(INPUT_FIELD_NAME=MAX_SIZE) MAX_SIZE",
    "SUM(INPUT_FIELD_NAME=FILLED) FILLED",
    "SUM(INPUT_FIELD_NAME=OPP_AGGR_VOL_LIFE) OPP_AGGR_VOL",
    "SUM(INPUT_FIELD_NAME=MKT_VOL_LIFE) MKT_VOL",
    "AVERAGE(INPUT_FIELD_NAME=LIFE_SEC) AVG_LIFE_SEC",
    "AVERAGE(INPUT_FIELD_NAME=CXL_DIST_BPS) AVG_CXL_DIST_BPS",
    "SUM(INPUT_FIELD_NAME=N_MOVE_AWAY) N_MOVE_AWAY",
])

# Warning rule, applied on top of the episode filter (large, <= MAX_EXEC_RATIO executed, cancelled).
WARN_RULE = "NEAR_TOUCH = 1 AND MAX_DEPTH_SHARE >= $MIN_DEPTH_SHARE AND LIFE_SEC <= $MAX_LIFE_SEC"
SIDE_COUNT = "(CASE(SIDE,'BID',N_BID_WARN,N_ASK_WARN)+1)"  # the window excludes the current warning
ALERT = (f"int N_SIDE_WARN_WINDOW={SIDE_COUNT},"
         f"string[8] ALERT_LEVEL=CASE({SIDE_COUNT}>=$ESCALATE_COUNT,true,'ESCALATE',"
         "CASE(OPP_AGGR_VOL_LIFE>0,true,'WARN_OPP','WARN'))")
WARN_FIELDS = ("ALERT_LEVEL,SIDE,PART_ID,ORIGINAL_ORDER_ID,T_FIRST,T_LAST,LIFE_SEC,CXL_PRICE,MAX_SIZE,NOTIONAL,FILLED,"
               "EXEC_RATIO,CXL_DIST_BPS,MAX_DEPTH_SHARE,MKT_VOL_LIFE,OPP_AGGR_VOL_LIFE,N_SIDE_WARN_WINDOW,N_MOVE_AWAY")


def node(key, ep, x, y, comment="", source=None, name=None, tick_type=None, nested_out=False):
    out = [f"{key} = {ep}"]
    if comment:
        out.append(f"{key}_COMMENT = {comment}")
    out.append(f"{key}_EP_PARAMETERS_FLAG = 0")
    if name:
        out.append(f"{key}_NAME = {name}")
    if nested_out:
        out.append(f"{key}_NESTED_OUTPUT =  OUT")
    if source:
        out.append(f"{key}_SOURCE =  {source}")
    if tick_type:
        out.append(f"{key}_TICK_TYPE = {tick_type}")
    out += [f"{key}_X = {x}", f"{key}_Y = {y}"]
    return out


def graph(name, comment, nodes):
    lines = [f"[{name}]", f"COMMENT = {comment}", "CPU_NUMBER = 1", "DB_HINT_FOR_PROCESSING_HOST = ",
             "NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE", "one_to_many_symbol_mapping = 0"]
    for n in nodes:
        lines += n
    lines += [f"PARAMETER = {k} {v}" for k, v in PARAMS]
    lines += [f"SECURITY = {s} 0" for s in SYMBOLS]
    lines += ["SHOW_TEMPLATE = ", "TYPE = GRAPH", ""]
    return "\n".join(lines)


def y(i):
    return Y0 + i * DY


# ---- shared core, rows 0..7: order events -> one tick per episode at the cancel (no look-ahead) ----
CORE = [
    node("NODE_1", f'ADD_FIELDS(FIELDS="{HELPERS}")', MAIN_X, y(0),
         "Order events with helper fields. BUY_SELL_FLAG 0 = bid, 1 = ask. UPDATE_TYPE A add, M replace, P partial fill, F fill, D cancel. EV_PRICE / EV_SIZE / EV_LEVEL = the order's price / size / level (for D the values before the cancel).",
         name="EVENTS", tick_type="PRL_FULL"),
    node("NODE_2", "OB_SUMMARY(MAX_LEVELS=$DEPTH_LEVELS,IS_RUNNING_AGGR=true,BUCKET_INTERVAL=0)", RIGHT_X, y(1),
         "Running Nasdaq book after every event: BEST_BID_PRICE, BEST_ASK_PRICE, BID_SIZE / ASK_SIZE over the top $DEPTH_LEVELS levels.",
         source="NODE_1", name="BOOK"),
    node("NODE_3", 'WHERE_CLAUSE(WHERE="SIZE > 0")', LEFT_X, y(1),
         "Nasdaq trades for the running volumes.", name="TRD", tick_type="TRD"),
    node("NODE_4", "ADD_FIELDS(FIELDS=\"int BUY_AGGR_VOL=CASE(AGGRESSOR_SIDE,'B',SIZE,0),int SELL_AGGR_VOL=CASE(AGGRESSOR_SIDE,'S',SIZE,0)\")",
         LEFT_X, y(2), "Split by aggressor (empty for hidden executions).", source="NODE_3..IF", name="TRD_SPLIT"),
    node("NODE_5", "JOIN_BY_TIME(LEADING_SOURCES=EVENTS,SAME_TIMESTAMP_JOIN_POLICY=EACH_FOR_LEADER_WITH_LATEST,ADD_SOURCE_PREFIX=false)",
         MAIN_X, y(2), "Each order event + Nasdaq book right after it.", source="NODE_1 NODE_2", name="EVB"),
    node("NODE_6", 'JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="SUM(INPUT_FIELD_NAME=SIZE) CUM_VOL,SUM(INPUT_FIELD_NAME=BUY_AGGR_VOL) CUM_BUY_VOL,SUM(INPUT_FIELD_NAME=SELL_AGGR_VOL) CUM_SELL_VOL",BUCKET_INTERVAL=0,AGGREGATION_SOURCE=TRD_SPLIT,PASS_SOURCE=EVB,APPEND_OUTPUT_FIELD_NAME=false)',
         MAIN_X, y(3), "Cumulative Nasdaq volume since the start at each event (no look-ahead); differences give the volume traded during an order's life.",
         source="NODE_4 NODE_5"),
    node("NODE_7", f'ADD_FIELDS(FIELDS="{CONTEXT}")', MAIN_X, y(4),
         "DIST_BPS = distance of the order's price from the opposite best (0 = would trade). DEPTH_SHARE = order size / its side's top-$DEPTH_LEVELS depth (0 when the order sits deeper; the book is taken after the event, so a cancelled order's size is added back).",
         source="NODE_6"),
    node("NODE_8", f"COMPUTE(COMPUTE=\"{LIFECYCLE}\",IS_RUNNING_AGGR=true,BUCKET_INTERVAL=0,GROUP_BY=\"ORIGINAL_ORDER_ID\",GROUP_END_CRITERIA=\"UPDATE_TYPE='D' OR UPDATE_TYPE='F'\",APPEND_OUTPUT_FIELD_NAME=false)",
         MAIN_X, y(5), "Running lifecycle per order chain; one output per event, so the tick at the cancel holds the whole history.",
         source="NODE_7"),
    node("NODE_9", "WHERE_CLAUSE(WHERE=\"END_TYPE = 'D' AND MAX_SIZE >= $MIN_SIZE AND FILLED <= $MAX_EXEC_RATIO * MAX_SIZE\")",
         MAIN_X, y(6), "At the cancel: large and mostly unexecuted.", source="NODE_8"),
    node("NODE_10", f'ADD_FIELDS(FIELDS="{DERIVED}")', MAIN_X, y(7),
         "Episode measures (see the graph comment).", source="NODE_9..IF", name="EPIS"),
]

# ---- warning rule, rows 8..11 (real time, nothing looks ahead) ----
WARN = [
    node("NODE_11", f'WHERE_CLAUSE(WHERE="{WARN_RULE}")', MAIN_X, y(8),
         "WARNING RULE (on top of NODE_9: >= $MIN_SIZE shares, <= $MAX_EXEC_RATIO executed, cancelled): pulled within $NEAR_BPS bps of the opposite best, was >= $MIN_DEPTH_SHARE of its side's displayed depth, lived <= $MAX_LIFE_SEC s.",
         source="NODE_10", name="WARN"),
    node("NODE_12", "ADD_FIELDS(FIELDS=\"int IS_BID=CASE(SIDE,'BID',1,0),int IS_ASK=CASE(SIDE,'ASK',1,0)\")", RIGHT_X, y(9),
         "Copy of the warnings for the repetition count.", source="NODE_11..IF", name="WARN_CNT"),
    node("NODE_13", 'JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="SUM(INPUT_FIELD_NAME=IS_BID) N_BID_WARN,SUM(INPUT_FIELD_NAME=IS_ASK) N_ASK_WARN",BUCKET_INTERVAL=$REPEAT_WINDOW_SEC,AGGREGATION_SOURCE=WARN_CNT,PASS_SOURCE=WARN,APPEND_OUTPUT_FIELD_NAME=false)',
         MAIN_X, y(10), "Earlier warnings per side in the last $REPEAT_WINDOW_SEC s (the current one is not counted; NODE_14 adds it). No look-ahead. BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW fails here with ERR_00000707AAAAA map::at.",
         source="NODE_11..IF NODE_12"),
    node("NODE_14", f'ADD_FIELDS(FIELDS="{ALERT}")', MAIN_X, y(11),
         "ALERT_LEVEL: ESCALATE = >= $ESCALATE_COUNT warnings on this side within $REPEAT_WINDOW_SEC s; WARN_OPP = opposite-side executions while the order showed; else WARN.",
         source="NODE_13", name="ALERT"),
]


def lookahead(first, src, row, pass_name):
    """$AFTER_SEC look-ahead on Nasdaq trades after each tick of `src`, with its own TRD source one row above on the
    left. Uses NODE_<first>..NODE_<first+2>; returns (nodes, key of the last node). Must stay last (look-ahead rule)."""
    k1, k2, k3 = (f"NODE_{first + i}" for i in range(3))
    return [
        node(k1, 'WHERE_CLAUSE(WHERE="SIZE > 0")', LEFT_X, y(row - 1),
             "Nasdaq trades for the look-ahead window.", name="TRD_AFTER", tick_type="TRD"),
        node(k2, f"JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION=\"LOW(INPUT_FIELD_NAME=PRICE) LO_AFTER,HIGH(INPUT_FIELD_NAME=PRICE) HI_AFTER,SUM(INPUT_FIELD_NAME=SIZE) VOL_AFTER\",BUCKET_INTERVAL=$AFTER_SEC,AGGREGATION_SOURCE=TRD_AFTER,PASS_SOURCE={pass_name},PASS_SOURCE_DELAY_MSEC=-${{AFTER_SEC}}000,APPEND_OUTPUT_FIELD_NAME=false)",
             MAIN_X, y(row), "LOOK-AHEAD, keep last: Nasdaq trades in the $AFTER_SEC s after the cancel (live, the row comes out $AFTER_SEC s late).",
             source=f"{k1}..IF {src}"),
        node(k3, f'ADD_FIELDS(FIELDS="{AFTER}")', MAIN_X, y(row + 1), "Did the market reach the cancelled price?", source=k2),
    ], k3


EPISODES_COMMENT = (
    "Phantom (non-bona-fide) displayed liquidity on the NASDAQ order-level book (PRL_FULL), MU and ASML. One row per "
    "order chain (ORIGINAL_ORDER_ID, follows replaces) that displayed at least $MIN_SIZE shares, ended in a cancel and "
    "had at most $MAX_EXEC_RATIO of its peak size executed; the row is stamped at the cancel. Book context (OB_SUMMARY, "
    "top $DEPTH_LEVELS levels): CXL_DIST_BPS / MIN_DIST_BPS = distance from the opposite best price at the cancel / "
    "closest during the order's life (0 = at the touch), NEAR_TOUCH = 1 when cancelled within $NEAR_BPS bps, "
    "MAX_DEPTH_SHARE = largest share of the displayed side depth. Trade comparison (NASDAQ TRD): MKT_VOL_LIFE = shares "
    "traded on Nasdaq while the order was displayed, OPP_AGGR_VOL_LIFE = of those, aggressor on the order's own side "
    "(buyers lifting the ask while a phantom bid shows = sells executing on the other side), DISPLAY_X_TRADED = peak "
    "size / MKT_VOL_LIFE. Look-ahead (last nodes): LO_AFTER / HI_AFTER / VOL_AFTER = Nasdaq trades in the $AFTER_SEC s "
    "after the cancel, TRADED_THROUGH_AFTER = 1 if they reached the cancelled price (the order was pulled just before it "
    "would have filled), MOVE_AFTER_BPS = move from the mid at cancel against the side the order showed "
    "(bid: how far the price fell). Cancellation alone does not prove spoofing; see Summary and Warnings.")

WARN_COMMENT = (
    "REAL-TIME WARNING for phantom liquidity on NASDAQ (PRL_FULL), MU and ASML. Nothing looks ahead: each row comes out "
    "the moment a large order is cancelled. Rule: displayed >= $MIN_SIZE shares, <= $MAX_EXEC_RATIO of it executed, "
    "cancelled within $NEAR_BPS bps of the opposite best price, it was >= $MIN_DEPTH_SHARE of its side's top-"
    "$DEPTH_LEVELS depth, and it lived <= $MAX_LIFE_SEC s. ALERT_LEVEL: WARN; WARN_OPP when trades with the aggressor on "
    "the order's side happened while it showed (e.g. buyers lifting the ask under a phantom bid = sells executing); "
    "ESCALATE when this is at least the $ESCALATE_COUNT-th warning on the same side within $REPEAT_WINDOW_SEC s "
    "(N_SIDE_WARN_WINDOW = that count). A warning is a lead to review, not proof of spoofing.")

la, la_last = lookahead(11, "NODE_10", 9, "EPIS")
episodes = graph("Episodes", EPISODES_COMMENT, CORE + la + [
    node("ROOT", f'PASSTHROUGH(FIELDS="{EPISODE_FIELDS}")', MAIN_X, y(11), source=la_last, nested_out=True),
])

summary = graph(
    "Summary",
    "Repetition check over the whole interval: the same nodes as Episodes (same parameters), then one row per symbol, "
    "side and PART_ID (empty = unattributed): number of episodes, how many were pulled near the touch, how many saw the "
    "market trade through the cancelled price within $AFTER_SEC s, phantom shares and notional, Nasdaq volume and "
    "opposite-aggressor volume while they were displayed. History only (it totals at the end); use Warnings live.",
    CORE + la + [
        node("NODE_14", f'COMPUTE(COMPUTE="{SUMMARY}",BUCKET_INTERVAL=0,GROUP_BY="SIDE,PART_ID",APPEND_OUTPUT_FIELD_NAME=false)',
             MAIN_X, y(11), "Totals per side and participant.", source=la_last),
        node("ROOT", 'PASSTHROUGH(FIELDS="SIDE,PART_ID,N_EPISODES,N_NEAR_TOUCH,N_TRADED_THROUGH,PHANTOM_SHARES,PHANTOM_NOTIONAL,MAX_SIZE,FILLED,MKT_VOL,OPP_AGGR_VOL,AVG_LIFE_SEC,AVG_CXL_DIST_BPS,N_MOVE_AWAY")',
             MAIN_X, y(12), source="NODE_14", nested_out=True),
    ])

warnings = graph("Warnings", WARN_COMMENT, CORE + WARN + [
    node("ROOT", f'PASSTHROUGH(FIELDS="{WARN_FIELDS}")', MAIN_X, y(12), source="NODE_14", nested_out=True),
])

la2, la2_last = lookahead(15, "NODE_14", 13, "ALERT")
warnings_confirmed = graph(
    "WarningsConfirmed",
    WARN_COMMENT + " CONFIRMATION (look-ahead, last nodes, so each row comes out $AFTER_SEC s after the cancel): "
    "TRADED_THROUGH_AFTER = 1 if Nasdaq trades reached the cancelled price within $AFTER_SEC s, MOVE_AFTER_BPS = move "
    "against the side the order showed.",
    CORE + WARN + la2 + [
        node("ROOT", f'PASSTHROUGH(FIELDS="{WARN_FIELDS},LO_AFTER,HI_AFTER,VOL_AFTER,TRADED_THROUGH_AFTER,MOVE_AFTER_BPS")',
             MAIN_X, y(15), source=la2_last, nested_out=True),
    ])

META = """[_meta]
ApplyTimesDaily = 0
end = 20261103160000000
execute_based_on_query_structure = 1
file_version = 1.0
RunningQuery = 0
start = 20261103093000000
SYMBOL_DATE =
TZ = America/New_York
USER_NAME = 
"""

if __name__ == "__main__":
    with open(OUT, "w", newline="\n") as f:
        f.write("\n".join([episodes, summary, warnings, warnings_confirmed, META]))
    print("wrote", os.path.abspath(OUT))
