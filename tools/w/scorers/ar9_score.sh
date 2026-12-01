#!/usr/bin/env bash
# AR9 (docs/ARTIFACTS.md): when a run reaches epoch 1000: (K) its champion's late newborn tokens per opening against its
# own founder's (epoch 0), paired bootstrap over 16 arenas (tools/w/ar8c_g.py); (F) champion against founder solo
# (log ratio of post-founder biomass, 16 arenas x 2); descriptive: (T)/(R) of the champion, whole-era plateau of both.
cd /home/user/OEE-one;B=runs8/oee_w_v39;R=docs/results/ar9/raw;mkdir -p $R
done1k(){ [ -f $1/archive/egg_1000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 1000 ]; }
for r in "$@";do (n=$(basename $r);until done1k $r;do sleep 120;done;W=$(tools/w/wflags.sh $r);o=docs/results/ar9/$n.txt
  nice -n 5 tools/w/ar8c.sh $B $r 1000 > $R/${n}_e1000.txt;NT=1 nice -n 5 tools/w/ar8c.sh $B $r 1000 > $R/${n}_e1000_nt.txt
  nice -n 5 tools/w/ar8c.sh $B $r 0 > $R/${n}_e0.txt
  TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh $B $r 1000 > $R/${n}_e1000_era.txt;TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh $B $r 0 > $R/${n}_e0_era.txt
  f=$(nice -n 5 $B -tourney $r/archive/egg_1000.bin $r/archive/egg_0.bin -solo 1 -seeds 16 -threads 1 $W|awk '/^solo_log_ratio/{printf "%s (se %s, t %s, wins %s)",$2,$4,$6,$8}')
  { echo "== $n ($W)";tools/w/ar8c_g.py "(K) champion e1000 vs founder e0" $R/${n}_e1000.txt $R/${n}_e0.txt
    echo "(F) champion vs founder solo: log ratio $f"
    tools/w/ar8c_stats.py "${n}_e1000 (descriptive)" $R/${n}_e1000.txt $R/${n}_e1000_nt.txt
    echo "== whole era";tools/w/ar8c_curve.py champion=$R/${n}_e1000_era.txt founder=$R/${n}_e0_era.txt; } > $o
  tools/w/viab_any.sh $r >> $o;echo "$(date -u +%FT%TZ) ar9 scored $r") & sleep 1;done;wait
