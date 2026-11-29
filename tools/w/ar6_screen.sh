#!/usr/bin/env bash
# AR6 parameter screen (docs/ARTIFACTS.md): a probe champion against itself with A modified (none, artguess, artmemo,
# artmemol, artoracle), 16 seeds x 2, in the probe run's world (wflags.sh) with the set's overrides. One line per set and
# ablation, in the AR5 screen's format (tokens per life = tokens per thousand agent-ticks x 0.5).
# Usage: tools/w/ar6_screen.sh BIN RUN EPOCH "SET1" "SET2" ...   (a set: "-art_kmax 3 -regrow 12 -art_pay 150 ...")
set -u;bin="$1";run="$2";ep="$3";shift 3;d=$(dirname "$0");W=$("$d"/wflags.sh "$run");g="$run/archive/egg_$ep.bin";T="${THREADS:-4}"
for s in "$@";do for a in none artguess artmemo artmemol artoracle;do ab="";[ $a != none ]&&ab="-ablate $a"
  "$bin" -tourney "$g" "$g" -seeds 16 -threads $T $W $s $ab -stats 1|awk -v s="$s" -v a="$a" '/^stats A/{for(i=3;i<=NF;++i){if($i=="agent_ticks")at=$(i+1);if($i=="art_tokens/kt")tk=$(i+1);if($i=="art_openings/kt")op=$(i+1);if($i=="art_energy/kt")en=$(i+1);if($i=="tokens_per_opening")tp=$(i+1)}}
    /^mean_lshareA/{sh=$2;t=$6}END{printf "%s %s: agent_ticks %s tokens/kt %s tokens/life %.1f openings/kt %s art_energy/kt %s tokens/opening %s share %s t %s\n",s,a,at,tk,tk*0.5,op,en,tp,sh,t}';done;done
