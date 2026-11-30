#!/usr/bin/env bash
# AR8c (docs/ARTIFACTS.md): art tokens/openings by tick in the game (250-tick bins) x speaker age (0-99, 100-399, 400+)
# for side A of a run's champion in self-play in its training world, each arena (seed0 1000..1015) run on its own
# (2 mirrored games) so arenas can be resampled. Conditions: intact; with NT=1, nobody teaches (-ablate noteach
# -teach_b 0). Output: one line per arena and bin: "arena tick tok0 open0 tok1 open1 tok2 open2".
# Extensions (AR8c-x): X="extra tournament flags" (e.g. -gen 1), TICKS (game length, default 2000), PH (bin width, 250).
# Usage: [NT=1] [X=..] [TICKS=..] [PH=..] tools/w/ar8c.sh BIN RUN [EPOCH=2000]
set -u;bin="$1";r="$2";ep="${3:-2000}";d=$(dirname "$0");W=$("$d"/wflags.sh "$r");g="$r/archive/egg_$ep.bin"
x="${X:-} -ticks ${TICKS:-2000}";[ "${NT:-0}" = 1 ]&&x="$x -ablate noteach -teach_b 0"
for k in $(seq 0 15);do "$bin" -tourney "$g" "$g" -seeds 1 -seed0 $((1000+k)) -threads 1 $W $x -stats 1 -art_ph ${PH:-250}|
  awk -v k=$k '/^stats A/{for(i=3;i<=NF;++i)if($i~/^art_by_phase/){for(j=i+1;j<=NF;++j){split($j,z,"[:/,]");print k,z[1],z[2],z[3],z[4],z[5],z[6],z[7]}}}';done
