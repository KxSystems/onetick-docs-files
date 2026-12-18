#!/usr/bin/env python3
"""
Generate ForBessel_TradeNorm.otq.

Per $BUCKET-second snapshot of the top $LEVELS (5) book levels of $SYMBOL (OB_SNAPSHOT_FLAT, one tick per
snapshot with ASK_PRICE1..5, ASK_SIZE1..5, BID_PRICE1..5, BID_SIZE1..5):
  TRADE_PRICE / TRADE_SIZE = average PRICE / SIZE of the trades in the same bucket (T - $BUCKET, T]
                             (JOIN_WITH_AGGREGATED_WINDOW); carried forward when a bucket has no trades
  X_<side>i  = <side>_PRICEi * <side>_SIZEi / (TRADE_PRICE * TRADE_SIZE)
  ORD_<side>i = rank of X within that side: highest X -> 0, next -> 1, ... lowest -> 4
                (ties: the level nearer the top of the book first; empty levels get no rank)
  J_<side>i  = BesselJ_(ORD)(X), Bessel's integral 1/pi * int_0^pi cos(n*t - x*sin t) dt, trapezoid rule
               with 64 + 2*(n + floor(x)) intervals; 0 for empty levels
  ASK_J / BID_J = sum of J over the side, ASK_J2 / BID_J2 = sum of J^2
  IMB_J2 = (BID_J2 - ASK_J2) / (BID_J2 + ASK_J2),  IMB_J = (BID_J - ASK_J) / (BID_J + ASK_J)
Ranking and Bessel run inside one PER_TICK_SCRIPT; the script language has no arrays, so the per-level
code is written out by this generator.
"""
import os

OUT = r"<WORK_DIR>\ForBessel_TradeNorm.otq"
N = 5
SIDES = ("ASK", "BID")


def script():
    L = []
    # ---- declarations (must precede statements)
    for s in SIDES:
        for i in range(1, N + 1):
            L += [f"double X_{s}{i} = NAN();", f"long ORD_{s}{i} = -1;", f"double J_{s}{i} = 0;"]
    L += ["double ASK_J = 0;", "double BID_J = 0;", "double ASK_J2 = 0;", "double BID_J2 = 0;",
          "double IMB_J = NAN();", "double IMB_J2 = NAN();", "double MID = NAN();",
          "double TRADE_PRICE = NAN();", "double TRADE_SIZE = NAN();",
          "static double LOCAL::LAST_TP = NAN();", "static double LOCAL::LAST_TS = NAN();",
          "double LOCAL::DEN = 0;", "long LOCAL::M = 64;", "long LOCAL::K = 0;", "double LOCAL::T = 0;",
          "double LOCAL::W = 0;", "double LOCAL::ACC = 0;"]
    # ---- trade averages, carried forward
    L += ["if (TN > 0) { LOCAL::LAST_TP = TP; LOCAL::LAST_TS = TSZ; }",
          "TRADE_PRICE = LOCAL::LAST_TP;", "TRADE_SIZE = LOCAL::LAST_TS;",
          "LOCAL::DEN = TRADE_PRICE * TRADE_SIZE;",
          "if (ASK_SIZE1 > 0 && BID_SIZE1 > 0) { MID = (ASK_PRICE1 + BID_PRICE1) / 2; }"]
    # ---- X per level (only when a trade average exists and the level is present)
    for s in SIDES:
        for i in range(1, N + 1):
            L.append(f"if (LOCAL::DEN > 0 && {s}_SIZE{i} > 0) {{ X_{s}{i} = {s}_PRICE{i} * {s}_SIZE{i} / LOCAL::DEN; }}")
    # ---- rank inside each side: count valid levels with higher X (ties: smaller level index first)
    for s in SIDES:
        for i in range(1, N + 1):
            body = [f"ORD_{s}{i} = 0;"]
            for j in range(1, N + 1):
                if j == i:
                    continue
                tie = f" || (X_{s}{j} == X_{s}{i})" if j < i else ""
                body.append(f"if (X_{s}{j} > 0 && ((X_{s}{j} > X_{s}{i}){tie})) {{ ORD_{s}{i} = ORD_{s}{i} + 1; }}")
            L.append(f"if (X_{s}{i} > 0) {{ " + " ".join(body) + " }")
    # ---- Bessel J_ORD(X) per level
    for s in SIDES:
        for i in range(1, N + 1):
            L += [f"if (ORD_{s}{i} >= 0) {{",
                  f"    LOCAL::M = 64 + 2 * (ORD_{s}{i} + FLOOR(X_{s}{i}));",
                  "    LOCAL::ACC = 0;",
                  "    for (LOCAL::K = 0; LOCAL::K <= LOCAL::M; LOCAL::K = LOCAL::K + 1) {",
                  "        LOCAL::T = LOCAL::K * PI() / LOCAL::M;",
                  "        LOCAL::W = 1;",
                  "        if (LOCAL::K == 0 || LOCAL::K == LOCAL::M) { LOCAL::W = 0.5; }",
                  f"        LOCAL::ACC = LOCAL::ACC + LOCAL::W * COS(ORD_{s}{i} * LOCAL::T - X_{s}{i} * SIN(LOCAL::T));",
                  "    }",
                  f"    J_{s}{i} = LOCAL::ACC / LOCAL::M;",
                  f"    {s}_J = {s}_J + J_{s}{i};",
                  f"    {s}_J2 = {s}_J2 + J_{s}{i} * J_{s}{i};",
                  "}"]
    L += ["if (BID_J + ASK_J != 0) { IMB_J = (BID_J - ASK_J) / (BID_J + ASK_J); }",
          "if (BID_J2 + ASK_J2 != 0) { IMB_J2 = (BID_J2 - ASK_J2) / (BID_J2 + ASK_J2); }"]
    return "\\\n".join(L)


def main():
    fields = (["MID", "IMB_J2", "IMB_J", "BID_J2", "ASK_J2", "BID_J", "ASK_J", "TRADE_PRICE", "TRADE_SIZE", "TN"]
              + [f"{s}_{f}{i}" for s in SIDES for i in range(1, N + 1) for f in ("PRICE", "SIZE")]
              + [f"{f}_{s}{i}" for s in SIDES for i in range(1, N + 1) for f in ("X", "ORD", "J")])
    doc = " ".join(__doc__.split("Ranking and Bessel")[0].split("Per $BUCKET")[1].split())
    otq = f"""
[BesselTradeNorm]
COMMENT = Per $BUCKET{doc}
CPU_NUMBER = 1
DB_HINT_FOR_PROCESSING_HOST =
NESTED_OTQS_USE_ONLY_SINKS_FOR_OUTPUT = TRUE
one_to_many_symbol_mapping = 0
PARAMETER = SYMBOL NASDAQ::TSM
PARAMETER = BUCKET 30
PARAMETER = LEVELS 5
NODE_1 = OB_SNAPSHOT_FLAT(BUCKET_INTERVAL="$BUCKET",MAX_LEVELS="$LEVELS")
NODE_1_COMMENT = One tick per snapshot with all levels of both sides.
NODE_1_NAME = BK
NODE_1_TICK_TYPE = PRL_FULL
NODE_1_X = 600
NODE_1_Y = 60
NODE_2 = PASSTHROUGH(FIELDS="PRICE,SIZE")
NODE_2_COMMENT = Raw trades for the per-bucket averages.
NODE_2_NAME = TR
NODE_2_TICK_TYPE = TRD
NODE_2_X = 250
NODE_2_Y = 60
NODE_3 = JOIN_WITH_AGGREGATED_WINDOW(AGGREGATION="AVERAGE(INPUT_FIELD_NAME='PRICE') TP, AVERAGE(INPUT_FIELD_NAME='SIZE') TSZ, NUM_TICKS TN",BUCKET_INTERVAL="$BUCKET",AGGREGATION_SOURCE=TR,PASS_SOURCE=BK,APPEND_OUTPUT_FIELD_NAME=false,BOUNDARY_AGGR_TICK_BEHAVIOR=PREV_WINDOW)
NODE_3_COMMENT = Average trade price and size of the trades in the snapshot's own bucket (T - BUCKET, T].
NODE_3_SOURCE =  NODE_2 NODE_1
NODE_3_X = 450
NODE_3_Y = 200
NODE_4 = PER_TICK_SCRIPT(SCRIPT="{script()}")
NODE_4_COMMENT = X per level, rank within side (highest X = J0), Bessel J per level, side sums and imbalances.
NODE_4_SOURCE =  NODE_3
NODE_4_X = 450
NODE_4_Y = 340
ROOT = PASSTHROUGH(FIELDS="{','.join(fields)}")
ROOT_SOURCE =  NODE_4
ROOT_X = 450
ROOT_Y = 480
SECURITY = $SYMBOL 0
SHOW_TEMPLATE =
TYPE = GRAPH

[_meta]
ApplyTimesDaily = 0
end = 20261015103000000
execute_based_on_query_structure = 1
file_version = 1.0
RunningQuery = 0
start = 20261015093000000
SYMBOL_DATE =
TZ = EST5EDT
USER_NAME = 
"""
    open(OUT, "w", encoding="utf-8").write(otq)
    print(f"wrote {OUT}")


if __name__ == "__main__":
    main()
