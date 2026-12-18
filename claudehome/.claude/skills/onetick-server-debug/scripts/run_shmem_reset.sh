#!/bin/bash
# Memdb crash repro, stage 3: remove MYDB's shmem while reader queries are running on the server.
# Writer (plays the loader) fills the memdb -> long readers start -> writer stopped -> shmem deleted mid-read.
# LOCAL tick server only (REM_LTST = localhost:40001).
# usage: bash run_shmem_reset.sh [readers=3] [fill_sec=30] [read_before_rm_sec=15]
set -u
cd "$(dirname "$0")"
READERS=${1:-3}; FILL=${2:-30}; PRE=${3:-15}; CTX=REM_LTST; WCTX=${4:-DEFAULT}  # writer in-process = separate loader process
SHMEM=<OMD_ROOT>/data/mydb/shmem
Q=<OT_INSTALL_DIR>/bin/tickdb_query.exe
OTQ="$(cygpath -w "$PWD/REPRO_MEMDB.otq")"
DAY=$(TZ=America/New_York date +%Y-%m-%d)
mkdir -p logs3; rm -f logs3/*
ts() { date +%H:%M:%S.%3N; }

echo "$(ts) writer start (CEP, 5 min max, context $WCTX)" | tee -a logs3/timeline.log
"$Q" -context $WCTX -otq_file "$OTQ::Writer" -running_query true -s "$(date +%Y%m%d%H%M%S)" \
     -e "$(date -d '+5 minutes' +%Y%m%d%H%M%S)" > logs3/writer.log 2>&1 &
WPID=$!
sleep "$FILL"

for i in $(seq 1 "$READERS"); do
  ( s=$(ts); out=$("$Q" -context $CTX -otq_file "$OTQ::Reader" -otq_params "DAY=$DAY" -separator , 2>&1 | grep -vE 'INFO|GRAPH|EndGraph')
    echo "$s -> $(ts) reader $i: $(echo "$out" | tail -2 | tr '\n' ' ' | cut -c1-300)" >> logs3/timeline.log ) &
done
echo "$(ts) $READERS readers started" | tee -a logs3/timeline.log
sleep "$PRE"

echo "$(ts) stopping writer pid $WPID (loader stop)" | tee -a logs3/timeline.log
kill "$WPID" 2>/dev/null; sleep 2

echo "$(ts) removing $SHMEM/* while readers run" | tee -a logs3/timeline.log
ls -laR "$SHMEM" > logs3/shmem_before.txt 2>&1
rm -rf "$SHMEM"/* > logs3/rm.log 2>&1; echo "rm exit $?" >> logs3/rm.log
ls -laR "$SHMEM" > logs3/shmem_after.txt 2>&1
echo "$(ts) rm done: $(grep -c 'cannot remove\|Device or resource busy\|Permission denied' logs3/rm.log) files refused; $(find "$SHMEM" -type f | wc -l) files left" | tee -a logs3/timeline.log

wait
echo "$(ts) all readers finished" | tee -a logs3/timeline.log
