#!/usr/bin/env bash
# AR8 (b) extension, seeds 4-6: the L runs, which the LT/LT3 newborn criterion compares with (newborns below L's of the
# same seed). Same script as L seeds 1-3 (tools/w/ar5_eval.sh) without E, as there are no E runs for these seeds.
# docs/results/ar8/w2b5_L_sS.txt. Run at low priority, one seed at a time.
cd /home/user/OEE-one;B=runs8/oee_w_v36
done2k(){ [ -f $1/archive/egg_2000.bin ]&&[ "$(awk '!/^#/{x=$1}END{print x+0}' $1/log.txt 2>/dev/null)" -ge 2000 ]; }
for s in 4 5 6;do r=runs8/w2b5_L_s$s;o=docs/results/ar8/w2b5_L_s$s.txt;until done2k $r;do sleep 120;done
  tools/w/ar5_eval.sh $B $r > $o 2>&1;tools/w/viab_any.sh $r >> $o;echo "$(date -u +%FT%TZ) scored $r (extension L)";done
