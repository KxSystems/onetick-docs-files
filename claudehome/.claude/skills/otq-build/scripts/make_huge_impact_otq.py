#!/usr/bin/env python3
"""
Write HUGE_TRADE_IMPACT.otq: event study of huge trades (SIZE >= $MULT x the interval's average trade size).

  Events  one row per huge trade: Lee-Ready SIDE from the prevailing NBBO, mid at the trade and
          1m / 5m / 30m / 60m / close later, returns in bps, HIT per horizon
  Impact  per SIDE (-1 sell, 0 at mid, +1 buy): event count, average return and hit rate per horizon

Same huge-trade logic as HUGE_TRADES_US_COMP.otq; forward mids use JOIN_WITH_AGGREGATED_WINDOW with a
negative PASS_SOURCE_DELAY_MSEC as in ForBessel_Lead.otq. Run one trading day per query.
"""
import os

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "HUGE_TRADE_IMPACT.otq")
HORIZONS = [("1M", 60_000), ("5M", 300_000), ("30M", 1_800_000), ("60M", 3_600_000), ("CLOSE", 86_400_000)]
SYMBOLS = ["TSM", "QCOM", "MU", "NVDA", "PLTR", "ASML", "AMZN"]
TRD_FILTER = "SIZE > 0 AND NOT REGEX_MATCH(COND, '.*[$EXCLUDE_COND].*')"


def event_nodes():
    """Nodes shared by both queries; returns (lines, last node, next free node number).

    Order matters: the NBBO joins (prevailing quote, forward mids) run first, on trades in their own time.
    The day-average join delays its PASS input by 24h, so anything joined to quotes after it would read the
    quote stream at the wrong moment; it therefore comes last, followed only by plain filters.
    """
    n = [
        f'NODE_1 = WHERE_CLAUSE(WHERE="{TRD_FILTER} AND SIZE >= $MIN_SIZE")',
        "NODE_1_COMMENT = Candidate trades: no sale condition from [$EXCLUDE_COND] (default OQ6M597: opening/closing prints, "
        "official open/close, reopening, corrected close, QCT) and SIZE >= $MIN_SIZE (a speed-up; keep it below "
        "$MULT x the smallest average trade size).",
        "NODE_1_NAME = EV0", "NODE_1_TICK_TYPE = TRD",
        'NODE_2 = WHERE_CLAUSE(WHERE="BID_PRICE > 0 AND ASK_PRICE > 0 AND ASK_PRICE >= BID_PRICE")',
        "NODE_2_COMMENT = Valid NBBO.", "NODE_2_TICK_TYPE = NBBO",
        'NODE_3 = ADD_FIELDS(FIELDS="double MID=(BID_PRICE+ASK_PRICE)/2")',
        "NODE_3_NAME = NBBO", "NODE_3_SOURCE =  NODE_2..IF",
        "NODE_4 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION=\"LAST(INPUT_FIELD_NAME='BID_PRICE') BID,"
        "LAST(INPUT_FIELD_NAME='ASK_PRICE') ASK,LAST(INPUT_FIELD_NAME='MID') MID0\",BUCKET_INTERVAL=0,"
        "AGGREGATION_SOURCE=NBBO,PASS_SOURCE=EV0,BOUNDARY_AGGR_TICK_BEHAVIOR=NEXT_WINDOW,APPEND_OUTPUT_FIELD_NAME=false)",
        "NODE_4_COMMENT = Prevailing NBBO just before the trade (NEXT_WINDOW: quotes with the trade's own timestamp, "
        "often caused by the trade, are not used).",
        "NODE_4_SOURCE =  NODE_1..IF NODE_3",
        'NODE_5 = ADD_FIELDS(FIELDS="int SIDE=CASE(PRICE >= ASK, true, 1, CASE(PRICE <= BID, true, -1, SIGN(PRICE - MID0)))")',
        "NODE_5_COMMENT = Lee-Ready side: at/above ask = buyer-initiated (+1), at/below bid = seller-initiated (-1), "
        "inside the spread by the side of the mid, exactly at the mid = 0 (unknown).",
        "NODE_5_NAME = EV1", "NODE_5_SOURCE =  NODE_4",
    ]
    prev, prev_node, k = "EV1", "NODE_5", 6
    for h, ms in HORIZONS:
        name = f"EV_{h}"
        n += [
            f"NODE_{k} = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION=\"LAST(INPUT_FIELD_NAME='MID') MID_{h}\","
            f"BUCKET_INTERVAL=0,AGGREGATION_SOURCE=NBBO,PASS_SOURCE={prev},PASS_SOURCE_DELAY_MSEC=-{ms},"
            "APPEND_OUTPUT_FIELD_NAME=false)",
            f"NODE_{k}_COMMENT = Mid {ms // 1000} s after the trade (evaluation only, looks ahead). "
            "Capped at the last quote of the interval.",
            f"NODE_{k}_NAME = {name}", f"NODE_{k}_SOURCE =  {prev_node} NODE_3",
        ]
        prev, prev_node, k = name, f"NODE_{k}", k + 1
    rets = ",".join(f"double RET_{h}=10000.0*(MID_{h}-MID0)/MID0" for h, _ in HORIZONS)
    n += [f'NODE_{k} = ADD_FIELDS(FIELDS="{rets}")',
          f"NODE_{k}_COMMENT = Mid return after the trade in basis points, per horizon.",
          f"NODE_{k}_NAME = EVR", f"NODE_{k}_SOURCE =  {prev_node}"]
    ret_node, k = f"NODE_{k}", k + 1
    n += [f'NODE_{k} = WHERE_CLAUSE(WHERE="{TRD_FILTER}")',
          f"NODE_{k}_COMMENT = All trades (same condition filter) for the interval average.",
          f"NODE_{k}_NAME = DAY", f"NODE_{k}_TICK_TYPE = TRD"]
    day_node, k = f"NODE_{k}", k + 1
    n += [f"NODE_{k} = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION=\"AVERAGE(INPUT_FIELD_NAME='SIZE') AVG_SIZE\","
          "BUCKET_INTERVAL=0,AGGREGATION_SOURCE=DAY,PASS_SOURCE=EVR,PASS_SOURCE_DELAY_MSEC=-86400000,"
          "APPEND_OUTPUT_FIELD_NAME=false)",
          f"NODE_{k}_COMMENT = Average trade size over the whole interval (each candidate sees all trades up to 24h later). "
          "Must stay after every NBBO join, see the generator docstring.",
          f"NODE_{k}_SOURCE =  {ret_node} {day_node}..IF"]
    k += 1
    n += [f'NODE_{k} = WHERE_CLAUSE(WHERE="SIZE >= $MULT * AVG_SIZE")', f"NODE_{k}_COMMENT = Huge trades only.",
          f"NODE_{k}_SOURCE =  NODE_{k - 1}"]
    k += 1
    flags = ",".join(
        f"int OK_{h}=CASE(_END_TIME - TIMESTAMP >= {ms}, true, 1, 0),"
        f"int HIT_{h}=CASE(SIDE != 0 AND RET_{h} != 0, true, CASE(SIGN(RET_{h}) = SIDE, true, 1, 0), -1)"
        for h, ms in HORIZONS if h != "CLOSE") +         ",int HIT_CLOSE=CASE(SIDE != 0 AND RET_CLOSE != 0, true, CASE(SIGN(RET_CLOSE) = SIDE, true, 1, 0), -1)" +         ",double SIZE_X_AVG=1.0*SIZE/AVG_SIZE,double NOTIONAL=PRICE*SIZE"
    n += [f'NODE_{k} = ADD_FIELDS(FIELDS="{flags}")',
          f"NODE_{k}_COMMENT = OK_h = 1 when the full horizon fits before the end of the interval. "
          "HIT_h = 1 price moved in the SIDE direction, 0 against, -1 side unknown or no move.",
          f"NODE_{k}_SOURCE =  NODE_{k - 1}..IF"]
    return n, f"NODE_{k}", k + 1


def section(name, comment, body):
    return [f"[{name}]", f"COMMENT = {comment}", "CPU_NUMBER = 1", "NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE"] + body + [
        "PARAMETER = MULT 100", "PARAMETER = EXCLUDE_COND OQ6M597", "PARAMETER = MIN_SIZE 500"] + [f"SECURITY = US_COMP::{s} 0" for s in SYMBOLS] + [
        "TYPE = GRAPH", ""]


def main():
    nodes, last, k = event_nodes()
    ev_fields = ["PRICE", "SIZE", "NOTIONAL", "AVG_SIZE", "SIZE_X_AVG", "EXCHANGE", "COND", "BID", "ASK", "MID0", "SIDE"]
    for h, _ in HORIZONS:
        ev_fields += [f"MID_{h}", f"RET_{h}", f"HIT_{h}"] + ([f"OK_{h}"] if h != "CLOSE" else [])
    events = nodes + [f'ROOT = PASSTHROUGH(FIELDS="{",".join(ev_fields)}")', f"ROOT_SOURCE =  {last}"]

    # Impact: indicators per horizon, then one COMPUTE grouped by SIDE
    ind, aggs, ratios = [], ["NUM_TICKS() N_EVENTS", "AVERAGE(INPUT_FIELD_NAME=SIZE_X_AVG) AVG_X_AVG"], []
    for h, _ in HORIZONS:
        ok = "1" if h == "CLOSE" else f"OK_{h}"
        ind += [f"double R_{h}=CASE({ok} = 1, true, RET_{h}, 0.0)", f"int N_{h}=CASE({ok} = 1, true, 1, 0)",
                f"int H_{h}=CASE({ok} = 1 AND HIT_{h} = 1, true, 1, 0)", f"int M_{h}=CASE({ok} = 1 AND HIT_{h} >= 0, true, 1, 0)"]
        aggs += [f"SUM(INPUT_FIELD_NAME={x}_{h}) S{x}_{h}" for x in ("R", "N", "H", "M")]
        ratios += [f"double AVG_RET_{h}=CASE(SN_{h} > 0, true, SR_{h}/SN_{h}, NAN())",
                   f"double HIT_RATE_{h}=CASE(SM_{h} > 0, true, 1.0*SH_{h}/SM_{h}, NAN())"]
    impact = nodes + [
        f'NODE_{k} = ADD_FIELDS(FIELDS="{",".join(ind)}")',
        f"NODE_{k}_COMMENT = Per-horizon indicators; events whose horizon runs past the interval end are left out.",
        f"NODE_{k}_SOURCE =  {last}",
        f'NODE_{k + 1} = COMPUTE(COMPUTE="{",".join(aggs)}",BUCKET_INTERVAL=0,GROUP_BY=SIDE,APPEND_OUTPUT_FIELD_NAME=false)',
        f"NODE_{k + 1}_COMMENT = Totals per SIDE over the interval.",
        f"NODE_{k + 1}_SOURCE =  NODE_{k}",
        f'NODE_{k + 2} = ADD_FIELDS(FIELDS="{",".join(ratios)}")',
        f"NODE_{k + 2}_SOURCE =  NODE_{k + 1}",
        'ROOT = PASSTHROUGH(FIELDS="SIDE,N_EVENTS,AVG_X_AVG,' +
        ",".join(f"AVG_RET_{h},HIT_RATE_{h},SN_{h}" for h, _ in HORIZONS) + '")',
        f"ROOT_SOURCE =  NODE_{k + 2}",
    ]
    lines = section("Events", "Event study of huge trades (SIZE >= $MULT x the interval's average trade size, auctions and QCT "
                    "excluded via $EXCLUDE_COND): Lee-Ready SIDE (+1 buy, -1 sell, 0 at mid) from the prevailing NBBO, and the mid "
                    "return in bps 1m, 5m, 30m, 60m and at the close. MID_h / RET_h / HIT_h look ahead and are for evaluation only. "
                    "Run one trading day per query.", events)
    lines += section("Impact", "Per symbol and SIDE: number of huge trades, and per horizon the average mid return in bps (AVG_RET_h, "
                     "raw, so continuation = positive for buys and negative for sells), HIT_RATE_h (share of moves in the SIDE "
                     "direction, 0.5 = no skill) and SN_h (events counted). Pool several days before trusting it.", impact)
    lines += ["[_meta]", "ApplyTimesDaily = 0", "start = 20261020093000000", "end = 20261020160000000",
              "execute_based_on_query_structure = 1", "file_version = 1.0", "RunningQuery = 0", "SYMBOL_DATE = ",
              "TZ = EST5EDT", "USER_NAME = Claude", ""]
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))
    print(f"wrote {os.path.abspath(OUT)}")


if __name__ == "__main__":
    main()
