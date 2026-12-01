#!/usr/bin/env bash
# AR10-x3 (docs/ARTIFACTS.md): the fidelity assay (-tk_evo 3) with the probe counters of v44, side A only (side B is
# its mirror). Output: one line per arena and fidelity: "arena fid born kids ticks noop fwd left right eat repro attack
# starved aged killed agesum tokY openY tokO openO resY resO" (Y: speaker aged < 100, O: 100+).
# Usage: [N=64] [TICKS=2000] [X=..] tools/w/ar10x3.sh BIN RUN [EPOCH=1000]
set -u;bin="$1";r="$2";ep="${3:-1000}";d=$(dirname "$0");W=$("$d"/wflags.sh "$r");g="$r/archive/egg_$ep.bin"
for k in $(seq 0 $((${N:-64}-1)));do "$bin" -tourney "$g" "$g" -seeds 1 -seed0 $((1000+k)) -threads 1 $W ${X:-} -ticks ${TICKS:-2000} -stats 1 -tk_evo 3 -tk_max 6|
  awk -v k=$k '/^stats A/{delete b;for(i=3;i<=NF;++i){if($i~/^tk_assay/){for(j=i+1;j<=NF&&$j~/^[0-9]+:[0-9]+\/[0-9]+$/;++j){split($j,z,"[:/]");b[z[1]]=z[2]" "z[3]}}
    if($i~/^tk_probe/){for(j=i+1;j<=NF;++j){split($j,z,":");gsub(","," ",z[2]);print k,z[1],b[z[1]],z[2]}}}}';done
