#!/usr/bin/env bash
# AR10 verdict (docs/ARTIFACTS.md): Δ = mean fidelity allele A - mean neutral marker B (log columns 15, 16), averaged over
# the log lines of epochs E-99..E for each run. Pass: Δ >= +0.5 in at least 2 of seeds 1-3; kill: Δ <= 0 in at least 2;
# otherwise the same rule at epoch 2000. Seed 4 is reported only. Usage: tools/w/ar10_verdict.sh [E=1000]
E=${1:-1000};cd "$(dirname "$0")/../..";p=0;k=0;n=0
for s in 1 2 3 4;do f=runs8/w2b7_HF_s$s/log.txt;[ -f $f ]||continue
  r=$(awk -v E=$E '!/^#/&&$1>E-100&&$1<=E{a+=$15;b+=$16;n++}END{if(n)printf "%d %.3f %.3f %.3f",n,a/n,b/n,(a-b)/n;else print "0"}' $f)
  set -- $r;last=$(awk '!/^#/{x=$1}END{print x+0}' $f)
  if [ "$1" -lt 100 ];then echo "seed $s: at epoch $last, window $((E-99))-$E not complete";continue;fi
  echo "seed $s: epochs $((E-99))-$E mean A $2, mean B $3, delta $4";[ $s -le 3 ]||continue;n=$((n+1))
  awk -v d=$4 'BEGIN{exit !(d>=0.5)}'&&p=$((p+1));awk -v d=$4 'BEGIN{exit !(d<=0)}'&&k=$((k+1))
done
if [ $n -lt 3 ];then echo "verdict at $E: pending ($n of 3 seeds scored)";elif [ $p -ge 2 ];then echo "verdict at $E: PASS ($p of 3 seeds delta >= 0.5)"
elif [ $k -ge 2 ];then echo "verdict at $E: KILL ($k of 3 seeds delta <= 0)";else echo "verdict at $E: neither ($p pass, $k kill); decide at 2000";fi
