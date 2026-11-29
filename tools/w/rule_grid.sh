#!/usr/bin/env bash
# Test-time rule grid (diagnostic, not a result): a learning run's champion plays itself in its training world with the
# learning rule changed at test time (all lineages), 16 seeds x 2; prints tokens per opening (all, ages 0-99, 300+).
# Usage: rule_grid.sh BIN RUN EPOCH LABEL FLAGS...
set -u;bin="$1";r="$2";ep="$3";lab="$4";shift 4;d=$(dirname "$0")
x=$("$bin" -tourney "$r/archive/egg_$ep.bin" "$r/archive/egg_$ep.bin" -seeds 16 -threads 1 $("$d"/wflags.sh "$r") "$@" -stats 1|awk '/^stats A/{for(i=3;i<=NF;++i){if($i=="tokens_per_opening")tp=$(i+1);if($i~/^art_by_age/){for(j=i+1;j<=i+6;++j){split($j,x,"[:/]");if(x[1]=="300"||x[1]=="400"){t+=x[2];o+=x[3]}if(x[1]=="0")nb=(x[3]>0?x[2]/x[3]:0)}}}}END{printf "%s %.2f %.2f",tp,nb,(o>0?t/o:0)}')
echo "$(basename $r) e$ep $lab: $x"
