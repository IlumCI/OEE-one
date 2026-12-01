#!/usr/bin/env bash
# AR7 TD screen: score each TD arm at epoch 400 against the E keys-of-2 control of its seed, intact and with -ablate notd
# (the champion learning from reward - baseline; reported, not a criterion) (docs/results/ar7/screen.txt)
cd /home/user/OEE-one;o=docs/results/ar7/screen.txt;mkdir -p docs/results/ar7
done4(){ [ -f $1/archive/egg_400.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 400 ]; }
[ -f $o ]||echo "# AR7 TD screen (docs/ARTIFACTS.md): TD learners (keys of exactly 2) against E at epoch 400, self-play in the training world, 16 seeds x 2; pass: ratio of tokens per opening at ages 300+ <= 0.7 in both seeds; notd lines (the champion learning without TD) are reported, not criteria" > $o
for r in "$@";do (s=${r##*_s};e=runs8/w2b1_E_k2_s$s;until done4 $r&&done4 $e;do sleep 60;done;THREADS=1 tools/w/ar6_lscreen.sh runs8/oee_w_v36 $r $e 400 >> $o 2>&1;LX='-ablate notd' THREADS=1 tools/w/ar6_lscreen.sh runs8/oee_w_v36 $r $e 400 >> $o 2>&1;echo "$(date -u +%FT%TZ) scored $r") & done;wait
