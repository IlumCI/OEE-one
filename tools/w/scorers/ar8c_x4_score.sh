#!/usr/bin/env bash
# AR8c-x 4 (docs/ARTIFACTS.md): for each seed, when L and LT3 reach epoch 2000: L with teaching at 7/8 switched on at
# test time (intact and nobody teaches) and G against LT3 intact (needs raw/w2b5_LT3_sS.txt from ar8c_score.sh).
cd /home/user/OEE-one;B=runs8/oee_w_v39;R=docs/results/ar8c/raw
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for s in "$@";do (l=runs8/w2b5_L_s$s;t=runs8/w2b5_LT3_s$s;until done2k $l&&done2k $t&&[ -s $R/w2b5_LT3_s$s.txt ]&&! pgrep -f "ar8c.sh $B $t" >/dev/null;do sleep 120;done
  X="-life_teach 1 -life_tkeep 3" nice -n 5 tools/w/ar8c.sh $B $l > $R/w2b5_L_s${s}_teach.txt
  NT=1 X="-life_teach 1 -life_tkeep 3" nice -n 5 tools/w/ar8c.sh $B $l > $R/w2b5_L_s${s}_teach_nt.txt
  { tools/w/ar8c_g.py "G s$s (LT3 vs L+teach)" $R/w2b5_LT3_s$s.txt $R/w2b5_L_s${s}_teach.txt
    tools/w/ar8c_stats.py "w2b5_L_s$s + teaching 7/8 at test time" $R/w2b5_L_s${s}_teach.txt $R/w2b5_L_s${s}_teach_nt.txt; } > docs/results/ar8c/s${s}_x4.txt
  echo "$(date -u +%FT%TZ) ar8c-x4 scored seed $s") & sleep 1;done;wait
