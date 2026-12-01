#!/usr/bin/env bash
# AR10-x1 (docs/ARTIFACTS.md): fidelity selection assay. Self-play of a run's champion in its training world, each
# held-out arena (seed0 1000..1000+N-1) on its own, every newborn drawing its fidelity 1..6 at random (-tk_evo 3).
# Output: one line per arena, side and fidelity: "arena side fid born kids".
# X="extra flags" are added after the world flags, so they override them (AR10-x2: -art_pay P).
# Usage: [N=64] [TICKS=2000] [X=..] tools/w/ar10x1.sh BIN RUN [EPOCH=1000]
set -u;bin="$1";r="$2";ep="${3:-1000}";d=$(dirname "$0");W=$("$d"/wflags.sh "$r");g="$r/archive/egg_$ep.bin"
for k in $(seq 0 $((${N:-64}-1)));do "$bin" -tourney "$g" "$g" -seeds 1 -seed0 $((1000+k)) -threads 1 $W ${X:-} -ticks ${TICKS:-2000} -stats 1 -tk_evo 3 -tk_max 6|
  awk -v k=$k '/^stats [AB]/{s=$2;for(i=3;i<=NF;++i)if($i~/^tk_assay/){for(j=i+1;j<=NF;++j){split($j,z,"[:/]");print k,s,z[1],z[2],z[3]}}}';done
