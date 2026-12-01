#!/usr/bin/env bash
# Restart a running World run from its checkpoint with more threads, after checking on scratch copies that N threads
# reproduce 1 thread for 3 epochs from the same checkpoint. cmd.txt is not changed (resume is bit-exact at any thread
# count, docs/WORLD.md); the run's log records "# resumed at epoch E, threads N". The restart waits for a fresh
# checkpoint, so at most one epoch of work is lost. Usage: tools/w/boost.sh RUNDIR N
set -u;cd "$(dirname "$0")/../..";r=$1;n=$2;R=$PWD/$r;S=$(mktemp -d)
pidof_run(){ for p in $(pgrep -f '[.][.]/oee_w_v');do [ "$(readlink /proc/$p/cwd)" = "$R" ]&&echo $p;done; }
freshck(){ local m=$(stat -c %Y "$R/ck.bin");until [ "$(stat -c %Y "$R/ck.bin")" != "$m" ];do sleep 2;done;sleep 1; }
pid=$(pidof_run);[ -n "$pid" ]||{ echo "no process for $r";exit 1;}
freshck;e=$(awk '!/^#/{x=$1}END{print x+0}' "$R/log.txt");e=$((e/10*10))
cmd=$(sed 's/  #.*//' "$R/cmd.txt"|sed "s#\.\./oee_w_v#$PWD/runs8/oee_w_v#")
for t in 1 $n;do mkdir -p $S/t$t/archive;cp "$R/ck.bin" $S/t$t/
  (cd $S/t$t&&$(echo "$cmd"|sed "s/-threads [0-9]*/-threads $t/;s/-epochs [0-9]*/-epochs $((e+3))/") >/dev/null 2>&1);done
a=$(grep -v '^#' $S/t1/log.txt|cut -f1-7,9-|md5sum);b=$(grep -v '^#' $S/t$n/log.txt|cut -f1-7,9-|md5sum);k=$(grep -vc '^#' $S/t1/log.txt)  # column 8 is wall seconds
echo "check from epoch $e: $k epochs, 1 thread ${a%% *}, $n threads ${b%% *}"
[ "$a" = "$b" ]&&[ "$k" -ge 3 ]||{ echo "MISMATCH or short check: $r not restarted";exit 1;}
rm -rf $S;freshck;kill $pid;while kill -0 $pid 2>/dev/null;do sleep 1;done
(cd "$R"&&setsid nohup $(sed 's/  #.*//' cmd.txt|sed "s/-threads [0-9]*/-threads $n/") >> stderr.txt 2>&1 < /dev/null &)
sleep 5;echo "$(date -u +%FT%TZ) restarted $r with -threads $n (pid $(pidof_run))"
