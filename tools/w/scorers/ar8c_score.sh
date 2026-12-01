#!/usr/bin/env bash
# AR8c (docs/ARTIFACTS.md): score each LT/LT3 run when it reaches epoch 2000: training-world arenas (criteria),
# generated arenas, whole era (descriptive). L/E runs: intact only. docs/results/ar8c/RUN.txt and raw/.
cd /home/user/OEE-one;B=runs8/oee_w_v39;R=docs/results/ar8c/raw;mkdir -p $R
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for r in "$@";do (n=$(basename $r);until done2k $r;do sleep 120;done;o=docs/results/ar8c/$n.txt
  case $n in *_LT_*|*_LT3_*)
    nice -n 5 tools/w/ar8c.sh $B $r > $R/$n.txt;NT=1 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_nt.txt
    X="-gen 1" nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_gen.txt;X="-gen 1" NT=1 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_gen_nt.txt
    TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_era.txt;TICKS=10000 PH=625 NT=1 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_era_nt.txt
    { tools/w/ar8c_stats.py $n $R/$n.txt $R/${n}_nt.txt;tools/w/ar8c_stats.py ${n}_gen $R/${n}_gen.txt $R/${n}_gen_nt.txt
      echo "== whole era (10,000 ticks, 625-tick bins)";tools/w/ar8c_curve.py intact=$R/${n}_era.txt nobody_teaches=$R/${n}_era_nt.txt; } > $o;;
    *) nice -n 5 tools/w/ar8c.sh $B $r > $R/$n.txt;TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_era.txt
    { tools/w/ar8c_stats.py $n $R/$n.txt;echo "== whole era (10,000 ticks, 625-tick bins)";tools/w/ar8c_curve.py intact=$R/${n}_era.txt; } > $o;;esac
  echo "$(date -u +%FT%TZ) ar8c scored $r") & sleep 1;done;wait
