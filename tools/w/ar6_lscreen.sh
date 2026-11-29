#!/usr/bin/env bash
# AR6 learner screen (docs/ARTIFACTS.md): tokens per opening of a learning run's champion against an E run's champion
# at the same epoch, self-play in their training world, 16 seeds x 2. Pass: the learner's tokens per opening at ages
# 300+ is at least 30% below E's (ratio <= 0.7).
# Usage: tools/w/ar6_lscreen.sh BIN LRUN ERUN EPOCH [env: LX='-ablate notd' extra tournament flags for the learner only]
set -u;bin="$1";l="$2";e="$3";ep="$4";d=$(dirname "$0")
k(){ "$bin" -tourney "$1/archive/egg_$ep.bin" "$1/archive/egg_$ep.bin" -seeds 16 -threads ${THREADS:-2} $("$d"/wflags.sh "$1") ${2:-} -stats 1|awk '/^stats A/{for(i=3;i<=NF;++i){if($i=="tokens_per_opening")tp=$(i+1);if($i~/^art_by_age/){for(j=i+1;j<=i+6;++j){split($j,x,"[:/]");if(x[1]=="300"||x[1]=="400"){t+=x[2];o+=x[3]}if(x[1]=="0")nb=(x[3]>0?x[2]/x[3]:0)}}}}END{printf "%s %.2f %.2f",tp,nb,(o>0?t/o:0)}'; }
a=($(k "$l" "${LX:-}"));b=($(k "$e"))
awk -v l="$(basename $l)${LX:+ ($LX)}" -v e="$(basename $e)" -v ep=$ep -v la="${a[0]}" -v ln="${a[1]}" -v lo="${a[2]}" -v ea="${b[0]}" -v en="${b[1]}" -v eo="${b[2]}" 'BEGIN{r=(eo>0?lo/eo:9);printf "%s vs %s e%s: tokens/opening all %s / %s, ages 0-99 %s / %s, ages 300+ %s / %s, ratio 300+ %.2f %s\n",l,e,ep,la,ea,ln,en,lo,eo,r,(r<=0.7?"PASS":"fail")}'
