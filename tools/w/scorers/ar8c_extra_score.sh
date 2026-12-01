#!/usr/bin/env bash
# AR8c-x 5, 6, 7 for an LT3 run at epoch 2000: fidelity sweep, greedy speech from tick 5000, slow raw-input rates;
# whole-era games. docs/results/ar8c/{fidelity,greedy,slow}_sS.txt and raw/.
cd /home/user/OEE-one;R=docs/results/ar8c/raw
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for r in "$@";do (n=$(basename $r);s=${n##*_s};until done2k $r;do sleep 120;done
  for k in 1 2 3 4 6 16;do X="-life_tkeep $k" TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh runs8/oee_w_v39 $r > $R/${n}_fid$k.txt;done
  X="-ablate greedysig -greedy_from 5000" TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh runs8/oee_w_v41 $r > $R/${n}_greedy.txt
  X="-life_tkeep 6 -ablate greedysig -greedy_from 5000" TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh runs8/oee_w_v41 $r > $R/${n}_greedy_fid6.txt
  for x in 5 7;do X="-life_xeta $x" TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh runs8/oee_w_v39 $r > $R/${n}_xeta$x.txt
    NT=1 X="-life_xeta $x" TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh runs8/oee_w_v39 $r > $R/${n}_xeta${x}_nt.txt;done
  tools/w/ar8c_curve.py keep1of2=$R/${n}_fid1.txt keep3of4=$R/${n}_fid2.txt keep7of8=$R/${n}_fid3.txt keep15of16=$R/${n}_fid4.txt keep63of64=$R/${n}_fid6.txt keepall=$R/${n}_fid16.txt > docs/results/ar8c/fidelity_s$s.txt
  tools/w/ar8c_curve.py sampled_7of8=$R/${n}_fid3.txt greedy_7of8=$R/${n}_greedy.txt sampled_63of64=$R/${n}_fid6.txt greedy_63of64=$R/${n}_greedy_fid6.txt > docs/results/ar8c/greedy_s$s.txt
  tools/w/ar8c_curve.py rate2e-3=$R/${n}_fid3.txt rate2e-5=$R/${n}_xeta5.txt rate2e-5_nt=$R/${n}_xeta5_nt.txt rate2e-7=$R/${n}_xeta7.txt rate2e-7_nt=$R/${n}_xeta7_nt.txt > docs/results/ar8c/slow_s$s.txt
  echo "$(date -u +%FT%TZ) ar8c extras scored $r") & sleep 1;done;wait
