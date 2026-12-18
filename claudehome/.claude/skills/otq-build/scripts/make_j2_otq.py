#!/usr/bin/env python3
"""
Derive ForBessel_J2_Dash.otq from ForBessel_Dash.otq: same book, NORM, X and Bessel J, but the
per-side sums use J^2 instead of J:
    ASK_J2 = sum of BESSEL_J^2 over the ask levels, BID_J2 = same for the bid levels
    IMBALANCE = (ASK_J2 - BID_J2) / (ASK_J2 + BID_J2)      -> always within [-1, 1]
BesselLevels additionally outputs BESSEL_J2. Every edit is an exact text replacement that must
match once per occurrence, so a changed source file fails loudly instead of being half-converted.
"""
import sys

SRC = r"<WORK_DIR>\ForBessel_Dash.otq"
DST = r"<WORK_DIR>\ForBessel_J2_Dash.otq"


def rep(text, old, new, count):
    found = text.count(old)
    if found != count:
        sys.exit(f"expected {count} x {old[:60]!r}, found {found}")
    return text.replace(old, new)


def main():
    s = open(SRC, encoding="utf-8").read()
    # Bessel script (NODE_7, in BesselLevels and BesselImbalance): add BESSEL_J2 = BESSEL_J^2
    s = rep(s, "double BESSEL_J = 0;\\\n", "double BESSEL_J = 0;\\\ndouble BESSEL_J2 = 0;\\\n", 2)
    s = rep(s, "BESSEL_J = BESSEL_J / LOCAL::M;\")",
            "BESSEL_J = BESSEL_J / LOCAL::M;\\\nBESSEL_J2 = BESSEL_J * BESSEL_J;\")", 2)
    s = rep(s, 'ROOT = PASSTHROUGH(FIELDS="BUY_SELL_FLAG,LEVEL,PRICE,SIZE,NOTIONAL,NORM,X,BESSEL_ORDER,BESSEL_J")',
            'ROOT = PASSTHROUGH(FIELDS="BUY_SELL_FLAG,LEVEL,PRICE,SIZE,NOTIONAL,NORM,X,BESSEL_ORDER,BESSEL_J,BESSEL_J2")', 1)
    # per-side sums of J^2
    s = rep(s, "JA = BESSEL_J; ISA = 1;", "JA = BESSEL_J2; ISA = 1;", 1)
    s = rep(s, "JB = BESSEL_J; ISB = 1;", "JB = BESSEL_J2; ISB = 1;", 1)
    s = rep(s, "SUM(INPUT_FIELD_NAME='JA') ASK_J, SUM(INPUT_FIELD_NAME='JB') BID_J,",
            "SUM(INPUT_FIELD_NAME='JA') ASK_J2, SUM(INPUT_FIELD_NAME='JB') BID_J2,", 1)
    s = rep(s, "if (ASK_J + BID_J != 0) { IMBALANCE = (ASK_J - BID_J) / (ASK_J + BID_J); }",
            "if (ASK_J2 + BID_J2 != 0) { IMBALANCE = (ASK_J2 - BID_J2) / (ASK_J2 + BID_J2); }", 1)
    s = rep(s, 'ROOT = PASSTHROUGH(FIELDS="MID,IMBALANCE,ASK_J,BID_J,ASK_LEVELS,BID_LEVELS,NORM,ASK_PRICE1,BID_PRICE1")',
            'ROOT = PASSTHROUGH(FIELDS="MID,IMBALANCE,ASK_J2,BID_J2,ASK_LEVELS,BID_LEVELS,NORM,ASK_PRICE1,BID_PRICE1")', 1)
    # comments
    s = rep(s, "ASK_J / BID_J = sum of BESSEL_J over that side's levels (level n uses J_(n-1)), "
               "IMBALANCE = (ASK_J - BID_J) / (ASK_J + BID_J),",
            "ASK_J2 / BID_J2 = sum of BESSEL_J^2 over that side's levels (level n uses J_(n-1)), "
            "IMBALANCE = (ASK_J2 - BID_J2) / (ASK_J2 + BID_J2), always within [-1, 1],", 1)
    s = rep(s, "BESSEL_J = J_(LEVEL-1)(X) via Bessel's integral",
            "BESSEL_J = J_(LEVEL-1)(X), BESSEL_J2 = BESSEL_J^2; J via Bessel's integral", 1)
    open(DST, "w", encoding="utf-8").write(s)
    print(f"wrote {DST}")


if __name__ == "__main__":
    main()
