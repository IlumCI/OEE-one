#!/usr/bin/env bash
# AR6 genetic tracking (docs/ARTIFACTS.md): champions of RUN at the given epochs play themselves in the run's own arena
# (-seed0 = its training seed, so the artifacts and the law of era 0, epochs 0..(art_era/H)-1, are the training ones).
# A champion that evolved during era 0 and opens with fewer tokens than later champions has tracked that law in its genes.
# Usage: tools/w/ar6_track.sh BIN RUN EPOCH... [env: SEEDS=1 THREADS=2]
set -u;bin="$1";run="$2";shift 2;d=$(dirname "$0");W=$("$d"/wflags.sh "$run");s=$(grep -o -- '-seed [0-9]*' "$run/cmd.txt"|awk '{print $2}')
for e in "$@";do g="$run/archive/egg_$e.bin";[ -f "$g" ]||{ echo "$(basename $run) e$e: missing";continue; }
  "$bin" -tourney "$g" "$g" -seed0 $s -seeds ${SEEDS:-1} -threads ${THREADS:-2} $W -stats 1|awk -v r="$(basename $run)" -v e=$e '/^stats A/{for(i=3;i<=NF;++i){if($i=="tokens_per_opening")tp=$(i+1);if($i=="art_openings/kt")op=$(i+1);if($i=="agent_ticks")at=$(i+1)}}END{printf "%s e%s on era 0 law: tokens/opening %s openings/kt %s agent_ticks %s\n",r,e,tp,op,at}';done
