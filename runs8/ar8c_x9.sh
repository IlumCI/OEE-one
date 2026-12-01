#!/usr/bin/env bash
# AR8c-x 9 (docs/ARTIFACTS.md): random founders (epoch 0) of LT3 seeds 4-6 with teaching 7/8, intact and nobody teaches;
# G = log(champion e2000 / founder) late newborn tokens per opening. docs/results/ar8c/founders_s456.txt and raw/.
cd /home/user/OEE-one;B=runs8/oee_w_v39;R=docs/results/ar8c/raw;o=docs/results/ar8c/founders_s456.txt
for s in 4 5 6;do r=runs8/w2b5_LT3_s$s;n=w2b5_LT3_s$s
  nice -n 5 tools/w/ar8c.sh $B $r 0 > $R/${n}_e0.txt;NT=1 nice -n 5 tools/w/ar8c.sh $B $r 0 > $R/${n}_e0_nt.txt;done
until [ -s $R/w2b5_LT3_s6.txt ]&&! pgrep -f "ar8c.sh $B runs8/w2b5_LT3_s6\$" >/dev/null;do sleep 30;done
{ echo "# AR8c-x 9: founders (epoch 0) of LT3 seeds 4-6 + teaching 7/8; G = log(champion e2000 / founder), PASS = champion better"
for s in 4 5 6;do n=w2b5_LT3_s$s;tools/w/ar8c_stats.py "seed $s founder (epoch 0) + teaching 7/8" $R/${n}_e0.txt $R/${n}_e0_nt.txt
  tools/w/ar8c_g.py "G s$s (champion e2000 vs founder e0)" $R/$n.txt $R/${n}_e0.txt;done; } > $o
echo "$(date -u +%FT%TZ) ar8c-x9 scored"
