#!/bin/bash
# prune.sh dry|go : remove rollback checkpoints of finished, not-running runs; keep ck and archives at 250k*2^k
mode=$1;n=0;freed=0
for d in $(find runs runs2 runs3 runs4 runs5 runs6 -name finished -printf '%h\n');do
[ -f $d/pid ]&&grep -qa oee_geb /proc/$(cat $d/pid)/cmdline 2>/dev/null&&continue
for f in $d/ck.prev $d/ck.archive.*;do
[ -f "$f" ]||continue
b=${f##*/};keep=0
if [[ "$b" =~ ^ck\.archive\.([0-9]+)$ ]];then t=${BASH_REMATCH[1]};k=$((t/250000));[ $((t%250000)) -eq 0 ]&&[ $k -gt 0 ]&&[ $((k&(k-1))) -eq 0 ]&&keep=1;fi
[ $keep = 1 ]&&continue
freed=$((freed+$(stat -c %s "$f")));n=$((n+1))
[ "$mode" = go ]&&rm -f "$f"
done;done
echo "$mode: $n files, $((freed/1000000)) MB"
