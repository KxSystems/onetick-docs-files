#!/bin/bash
# usage: W=<work dir> bash run.sh <otq> <graph> <tag>
# Plain run on the private env (context DEFAULT, in-process).
# -> <tag>.csv data rows; prints rows, peak working set MB, elapsed s, first error
. "$(dirname "$0")/_ot.sh"
"$OT_BIN/tickdb_query" -context DEFAULT -otq_file "$1::$2" -separator , > "$3.raw" 2> "$3.err"
grep -vE 'INFO|GRAPH|EndGraph|^<' "$3.raw" > "$3.csv"
pk=$(grep -h 'Working Set Peak' "$3.raw" "$3.err" | awk '{print $NF}' | tail -1)
el=$(grep -h 'FINAL Elapsed' "$3.raw" "$3.err" | grep -oE '[0-9.]+$' | tail -1)
echo "$3: rows=$(($(wc -l < "$3.csv")-1)) peakMB=$((${pk:-0}/1048576)) elapsed_s=$el $(grep -hE 'ERR_|Exception' "$3.err" | head -1)"
