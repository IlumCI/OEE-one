#!/usr/bin/env bash
# AR8c-x 5: test-time fidelity sweep, whole-era games. Usage: runs8/ar8c_fid.sh RUN [extra flags for teaching]
cd /home/user/OEE-one;B=runs8/oee_w_v39;R=docs/results/ar8c/raw;r=$1;n=$(basename $r);shift
for k in 1 2 3 4 6 16;do X="$* -life_tkeep $k" TICKS=10000 PH=625 nice -n 5 tools/w/ar8c.sh $B $r > $R/${n}_fid$k.txt;done
