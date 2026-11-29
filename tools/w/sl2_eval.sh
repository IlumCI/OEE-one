#!/usr/bin/env bash
# SL2 measures (docs/SOCIAL.md) for one LT2 run in its training world (wflags.sh), head to head and solo (-solo 1: each
# side alone in the same arenas; log ratio of post-founder biomass, A over B): tkpar (A's newborns taught by their
# parent only), noteach, freeze; against the E (B does not learn), L (B does not teach) and LT (B teaches from its
# parent) champions of the same seed; knowledge (tokens per opening by speaker age); progress against epoch E/2.
# Usage: tools/w/sl2_eval.sh BIN RUN ERUN LRUN LTRUN [env: SEEDS=16 THREADS=1 E=2000 ABL=tkpar BOV="-tk_b 0"]
# (the high-fidelity arm LT3: ABL=keephalf BOV="-tkeep_b 1")
set -u;bin="$1";a="$2";er="$3";lr="$4";tr="$5";n="${SEEDS:-16}";T="${THREADS:-1}";e="${E:-2000}";d=$(dirname "$0");W=$("$d"/wflags.sh "$a")
t(){ "$bin" -tourney "$@" -seeds $n -threads $T $W|awk '/^mean_lshareA/{printf "%s\t%s\t%s\t%s",$2,$4,$6,$8}'; }
ts(){ "$bin" -tourney "$@" -solo 1 -seeds $n -threads $T $W|awk '/^solo_log_ratio/{printf "%s\t%s\t%s\t%s",$2,$4,$6,$8}'; }
g="$a/archive/egg_$e.bin";echo "== $a ($W)"
for x in ${ABL:-tkpar} noteach freeze;do echo -e "$x\t$e\t$(t "$g" "$g" -ablate $x)";echo -e "${x}_solo\t$e\t$(ts "$g" "$g" -ablate $x)";done
for p in "vs_E $er -life_b 0" "vs_L $lr -teach_b 0" "vs_LT $tr ${BOV:--tk_b 0}";do set -- $p;n1=$1;r1=$2;shift 2;echo -e "$n1\t$r1\t$(t "$g" "$r1/archive/egg_$e.bin" "$@")";echo -e "${n1}_solo\t$r1\t$(ts "$g" "$r1/archive/egg_$e.bin" "$@")";done
echo -e "knowledge\t$e\t$("$bin" -tourney "$g" "$g" -seeds $n -threads $T $W -stats 1|awk '/^stats A/{o="";for(i=3;i<=NF;++i){if($i~/^(symbol|art_tokens\/kt|art_openings\/kt|art_energy\/kt|tokens_per_opening)$/)o=o" "$i" "$(i+1);if($i~/^art_by_age/){for(j=i+1;j<=i+6&&j<=NF;++j)o=o" "$j}}print o}')"
echo -e "vs_own\t$((e/2))\t$(t "$g" "$a/archive/egg_$((e/2)).bin")"
