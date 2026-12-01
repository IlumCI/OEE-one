#!/usr/bin/env bash
# AR8c-x 5-7 (fidelity sweep, greedy speech, slow learners) on LT3 seeds 4-6, one seed at a time, started only when a
# core is free (fewer than 4 World runs active and LT seed 6 started), so the extension runs are not slowed.
cd /home/user/OEE-one
until [ -f runs8/w2b5_LT_s6/log.txt ]&&[ "$(pgrep -fc '[.][.]/oee_w_v')" -lt 4 ];do sleep 60;done
for s in 4 5 6;do runs8/ar8c_extra_score.sh runs8/w2b5_LT3_s$s;done
