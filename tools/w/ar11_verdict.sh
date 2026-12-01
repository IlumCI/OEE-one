#!/usr/bin/env bash
# AR11 verdict (docs/ARTIFACTS.md): over the log lines of epochs E-99..E of runs8/w2b8_HF2_sN, dK = mean law fidelity K
# (column 19) - mean marker B (16), dH = mean habit fidelity H (15) - B. Primary: pass if dK >= +0.5 in at least 2 of
# seeds 1-3; kill if dK <= 0 in at least 2; otherwise the same rule at epoch 2000. Secondary (reported): dH <= -0.5.
# Seed 4 is reported only. Usage: tools/w/ar11_verdict.sh [E=1000]
E=${1:-1000};cd "$(dirname "$0")/../..";p=0;k=0;n=0;h=0
for s in 1 2 3 4;do f=runs8/w2b8_HF2_s$s/log.txt;[ -f $f ]||continue
  r=$(awk -v E=$E '!/^#/&&$1>E-100&&$1<=E{a+=$15;b+=$16;c+=$19;n++}END{if(n)printf "%d %.3f %.3f %.3f %.3f %.3f",n,a/n,b/n,c/n,(c-b)/n,(a-b)/n;else print "0"}' $f)
  set -- $r;last=$(awk '!/^#/{x=$1}END{print x+0}' $f)
  if [ "$1" -lt 100 ];then echo "seed $s: at epoch $last, window $((E-99))-$E not complete";continue;fi
  echo "seed $s: epochs $((E-99))-$E mean H $2, B $3, K $4; dK $5, dH $6";[ $s -le 3 ]||continue;n=$((n+1))
  awk -v d=$5 'BEGIN{exit !(d>=0.5)}'&&p=$((p+1));awk -v d=$5 'BEGIN{exit !(d<=0)}'&&k=$((k+1));awk -v d=$6 'BEGIN{exit !(d<=-0.5)}'&&h=$((h+1))
done
if [ $n -lt 3 ];then echo "verdict at $E: pending ($n of 3 seeds scored)";else
  if [ $p -ge 2 ];then v="PASS ($p of 3 dK >= 0.5)";elif [ $k -ge 2 ];then v="KILL ($k of 3 dK <= 0)";else v="neither ($p pass, $k kill); decide at 2000";fi
  echo "verdict at $E: $v; habits dH <= -0.5 in $h of 3 (predicted 2+)";fi
