#!/bin/bash
# usage: bash cmp.sh <a.csv> <b.csv> : compare ignoring row order and the last 2 columns (symbol, tick type)
diff <(sed 's/,[^,]*,[^,]*$//' "$1" | sort) <(sed 's/,[^,]*,[^,]*$//' "$2" | sort) > cmp_last.diff \
  && echo "IDENTICAL ($1 vs $2)" || echo "DIFF lines: $(grep -c '^[<>]' cmp_last.diff) (see cmp_last.diff)"
