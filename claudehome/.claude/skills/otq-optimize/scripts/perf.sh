#!/bin/bash
# usage: W=<work dir> bash perf.sh <otq> <graph> <tag> -> perf_<tag>.txt (measure_perf summary incl. per-EP memory)
# ~50x slower than a plain run: use a small dataset, run one at a time, in background.
# Windows: per-EP memory needs withdll.exe + liballocation_interceptors.dll from the OneTick bin.
. "$(dirname "$0")/_ot.sh"
if [ -f "$OT_BIN/withdll.exe" ]; then
  "$OT_BIN/withdll.exe" -d:"$OT_BIN/liballocation_interceptors.dll" "$OT_BIN/measure_perf.exe" -context DEFAULT \
    -otq_file "$W/$1::$2" -summary_file "$W/perf_$3.txt" > "perf_$3.log" 2>&1
else
  echo "withdll.exe not found in $OT_BIN: running measure_perf without the memory interceptor (memory columns stay empty)"
  "$OT_BIN/measure_perf" -context DEFAULT -otq_file "$W/$1::$2" -summary_file "$W/perf_$3.txt" > "perf_$3.log" 2>&1
fi
echo "exit=$?"; grep -E 'Working Set Peak|Elapsed' "perf_$3.log"
