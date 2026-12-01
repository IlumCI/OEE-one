#!/usr/bin/env bash
# AR8c-x 8 table for one LT3 run: D, Q and the whole-era newborn plateau against epoch.
cd /home/user/OEE-one;R=docs/results/ar8c/raw;n=$1
echo "| Epoch | Late newborns, intact / nobody teaches | (T) D [95%] | (R) Q [95%] | Whole-era newborn plateau (last 2,500 ticks) |"
echo "|---|---|---|---|---|"
for e in 0 250 500 750 1000 1500 2000;do
  if [ $e = 2000 ];then a=$R/$n.txt;b=$R/${n}_nt.txt;c=$R/${n}_era.txt;else a=$R/${n}_e$e.txt;b=$R/${n}_e${e}_nt.txt;c=$R/${n}_e${e}_era.txt;fi
  [ -s $a ]&&[ -s $b ]||continue
  o=$(tools/w/ar8c_stats.py x $a $b)
  ln=$(echo "$o"|grep "intact  newborn"|awk '{print $6}');nn=$(echo "$o"|grep "noteach newborn early"|awk '{print $6}')
  d=$(echo "$o"|grep "(T) D"|awk '{print $3, $4, $5}');q=$(echo "$o"|grep "(R) Q"|awk '{print $3, $4, $5}')
  p=$(python3 -c "
import sys
t=o=0
for l in open('$c'):
  f=l.split()
  if len(f)==8 and int(f[1]) in (7500,8125,8750,9375):t+=int(f[2]);o+=int(f[3])
print('%.1f'%(t/o) if o else '-')" 2>/dev/null)
  echo "| $e | ${ln%%(*} / ${nn%%(*} | $d | $q | $p |";done
