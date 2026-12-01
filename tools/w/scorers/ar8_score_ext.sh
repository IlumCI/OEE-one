#!/usr/bin/env bash
# AR8 (b) extension seeds 4-6 (AR6 grey-zone rule, docs/ARTIFACTS.md): no E runs for these seeds, so E rows are empty.
# LT: ar5_eval against L of the same seed; LT3: sl2_eval against L and LT of the same seed (keephalf). docs/results/ar8/RUN.txt
cd /home/user/OEE-one;mkdir -p docs/results/ar8;B=runs8/oee_w_v36
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for r in "$@";do (s=${r##*_s};a=$(basename $r);a=${a#w2b5_};a=${a%_s*};L=runs8/w2b5_L_s$s;T=runs8/w2b5_LT_s$s;o=docs/results/ar8/$(basename $r).txt
  case $a in LT)dep="$L";;LT3)dep="$L $T";;esac
  ready(){ done2k $r||return 1;for x in $dep;do done2k $x||return 1;done; };until ready;do sleep 120;done
  case $a in LT)tools/w/ar5_eval.sh $B $r "" $L > $o 2>&1;;LT3)ABL=keephalf BOV="-tkeep_b 1" tools/w/sl2_eval.sh $B $r "" $L $T > $o 2>/dev/null;;esac
  tools/w/viab_any.sh $r >> $o;echo "$(date -u +%FT%TZ) scored $r (extension)") & sleep 1;done;wait
