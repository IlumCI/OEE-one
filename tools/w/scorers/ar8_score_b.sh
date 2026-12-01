#!/usr/bin/env bash
# AR8 (b): AR6 with the fast learner. Score each run when it and the controls it is compared with reach epoch 2000 (L: against
# the AR6 E run of its seed; LT: against E and L; LT3: against E, L and LT, keephalf), plus the learner-screen ratio against
# E; docs/results/ar8/RUN.txt
cd /home/user/OEE-one;mkdir -p docs/results/ar8;B=runs8/oee_w_v36
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for r in "$@";do (s=${r##*_s};a=$(basename $r);a=${a#w2b5_};a=${a%_s*};E=runs8/w2b0_E_s$s;L=runs8/w2b5_L_s$s;T=runs8/w2b5_LT_s$s;o=docs/results/ar8/$(basename $r).txt
  case $a in L)dep="$E";;LT)dep="$E $L";;LT3)dep="$E $L $T";;esac
  ready(){ done2k $r||return 1;for x in $dep;do done2k $x||return 1;done; };until ready;do sleep 60;done
  case $a in L)tools/w/ar5_eval.sh $B $r $E > $o 2>&1;;LT)tools/w/ar5_eval.sh $B $r $E $L > $o 2>&1;;
    LT3)ABL=keephalf BOV="-tkeep_b 1" tools/w/sl2_eval.sh $B $r $E $L $T > $o 2>&1;;esac
  THREADS=1 tools/w/ar6_lscreen.sh $B $r $E 2000 >> $o 2>&1;tools/w/viab_any.sh $r >> $o;echo "$(date -u +%FT%TZ) scored $r") & done;wait
