#!/usr/bin/env bash
# AR8c-x 3 amendment (docs/ARTIFACTS.md): from-scratch starts under the second era's laws (-art_e0 1, 5,000 ticks,
# 1,000-tick bins), LT3 and LT intact and nobody teaches, plus E intact, when each run reaches epoch 2000.
cd /home/user/OEE-one;B=runs8/oee_w_v40;R=docs/results/ar8c/raw
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for r in "$@";do (n=$(basename $r);until done2k $r;do sleep 120;done
  X="-art_e0 1" TICKS=5000 PH=-1000 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_e1fresh.txt
  case $n in *_LT_*|*_LT3_*)X="-art_e0 1" TICKS=5000 PH=-1000 NT=1 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_e1fresh_nt.txt;;esac
  echo "$(date -u +%FT%TZ) ar8c fresh scored $r") & sleep 1;done;wait
