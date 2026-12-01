#!/usr/bin/env bash
# W2a seed 5 finals: wait until both runs have epoch 3000 and exited, then ablations and era progress.
cd /home/user/OEE-one
busy(){ for p in $(pgrep -f '[.][.]/oee_w_v8');do [ "$(readlink /proc/$p/cwd)" = "$PWD/$1" ]&&return 0;done;return 1; }
until [ -f runs8/w2_sig_s5/archive/egg_3000.bin ]&&[ -f runs8/w2_nosig_s5/archive/egg_3000.bin ]&&! busy runs8/w2_sig_s5&&! busy runs8/w2_nosig_s5;do sleep 60;done
for a in sig nosig;do s=1;[ $a = nosig ]&&s=0
  r=runs8/w2_${a}_s5;W="-S 64 -regrow 16 -nact 7 -season 300 -view 1 -ticks 2000 -signals $s"
  { echo "== w2_${a}_s5 epoch 3000";tools/w/w2_ablate.sh runs8/oee_w_v14 $r 3000 16 2 $W
    printf "era: ";tools/w/w1_eval.sh runs8/oee_w_v14 $r 250 16 2 $W|awk 'NR>1{printf "%s:%.2f ",$1,$8}';echo; } > docs/results/w2a/final_w2_${a}_s5_3000.txt
  cat docs/results/w2a/final_w2_${a}_s5_3000.txt
done
