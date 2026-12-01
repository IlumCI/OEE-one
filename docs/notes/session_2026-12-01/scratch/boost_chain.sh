#!/usr/bin/env bash
cd /home/user/OEE-one
ep(){ awk '!/^#/{x=$1}END{print x+0}' runs8/w2b5_$1/log.txt; }
until [ "$(ep LT_s5)" -ge 2000 ];do sleep 20;done;sleep 10
[ "$(ep L_s6)" -lt 1950 ]&&tools/w/boost.sh runs8/w2b5_L_s6 2
until [ "$(ep LT_s6)" -ge 2000 ];do sleep 20;done;sleep 10
[ "$(ep L_s6)" -lt 1950 ]&&tools/w/boost.sh runs8/w2b5_L_s6 4
echo "$(date -u +%FT%TZ) chain done"
