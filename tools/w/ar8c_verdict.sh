#!/usr/bin/env bash
# AR8c verdict (docs/ARTIFACTS.md) from DIR/w2b5_{LT,LT3}_sS.txt (tools/w/ar8c_stats.py output; first block: training
# arenas, criteria; "_gen" block: held-out generated arenas). An arm passes if (T) and (R) both hold in at least 2 of
# seeds 1-3; kill: (T) fails in every scored seed 1-3 of both arms. Replication: LT3 seeds 4-6, (T) and (R) in at
# least 2 of 3. Usage: tools/w/ar8c_verdict.sh [DIR]
d="${1:-docs/results/ar8c}"
row(){ awk -v blk="$2" '/^== /{b=($2~/_gen$/)?"gen":"train"}b==blk&&/\(T\) D/{t=$NF}b==blk&&/\(R\) Q/{for(i=1;i<=NF;++i)if($i=="PASS"||$i=="fail")r=$i}END{printf "%s %s",(t==""?"-":t),(r==""?"-":r)}' "$1"; }
printf "| run | (T) train | (R) train | (T) generated | (R) generated |\n|---|---|---|---|---|\n"
for a in LT LT3;do for s in 1 2 3 4 5 6;do f="$d/w2b5_${a}_s$s.txt";[ -f "$f" ]||continue
  set -- $(row "$f" train) $(row "$f" gen);printf "| %s s%s | %s | %s | %s | %s |\n" $a $s $1 $2 $3 $4;done;done
for a in LT LT3;do n=0;p=0;tf=0;for s in 1 2 3;do f="$d/w2b5_${a}_s$s.txt";[ -f "$f" ]||continue;set -- $(row "$f" train);n=$((n+1));[ "$1" = PASS ]&&[ "$2" = PASS ]&&p=$((p+1));[ "$1" = fail ]&&tf=$((tf+1));done
  v=PENDING;[ $n -ge 3 ]&&{ [ $p -ge 2 ]&&v=PASS||v=FAIL; };[ $n -lt 3 ]&&[ $p -ge 2 ]&&v=PASS;[ $n -lt 3 ]&&[ $((p+3-n)) -lt 2 ]&&v=FAIL
  echo "$a (seeds 1-3): $n scored, both criteria in $p: $v";eval "TF_$a=$tf;N_$a=$n";done
[ $((N_LT+N_LT3)) -ge 6 ]&&{ [ $((TF_LT+TF_LT3)) -eq $((N_LT+N_LT3)) ]&&echo "kill: MET"||echo "kill: not met"; }||echo "kill: pending ($((TF_LT+TF_LT3)) of $((N_LT+N_LT3)) scored seeds fail (T))"
n=0;p=0;for s in 4 5 6;do f="$d/w2b5_LT3_s$s.txt";[ -f "$f" ]||continue;set -- $(row "$f" train);n=$((n+1));[ "$1" = PASS ]&&[ "$2" = PASS ]&&p=$((p+1));done
v=PENDING;[ $p -ge 2 ]&&v=CONFIRMED;[ $((p+3-n)) -lt 2 ]&&v="NOT CONFIRMED";echo "replication (LT3 seeds 4-6): $n scored, both criteria in $p: $v"
