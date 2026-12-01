#!/usr/bin/env bash
# AR8c-x 3 (docs/ARTIFACTS.md): a change of law. 15,000-tick games, 1,000-tick bins of game time, when each run reaches
# epoch 2000. LT/LT3: intact and nobody teaches; L/E: intact. docs/results/ar8c/RUN_change.txt and raw/.
cd /home/user/OEE-one;B=runs8/oee_w_v40;R=docs/results/ar8c/raw;mkdir -p $R
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for r in "$@";do (n=$(basename $r);until done2k $r;do sleep 120;done;o=docs/results/ar8c/${n}_change.txt
  TICKS=15000 PH=-1000 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_chg.txt
  case $n in *_LT_*|*_LT3_*)TICKS=15000 PH=-1000 NT=1 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_chg_nt.txt
    tools/w/ar8c_curve.py intact=$R/${n}_chg.txt nobody_teaches=$R/${n}_chg_nt.txt > $o;;
    *)tools/w/ar8c_curve.py intact=$R/${n}_chg.txt > $o;;esac
  echo "$(date -u +%FT%TZ) ar8c change scored $r") & sleep 1;done;wait
