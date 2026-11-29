#!/usr/bin/env bash
# SL2 verdict (docs/SOCIAL.md, protocol fixed 2026-11-29 03:15 UTC) from DIR/w2a8_LT2_s*.txt (sl2_eval.sh + viab_any.sh)
# and the AR5 LT scores of the same seeds (newborn tokens per opening, age 0-99). Pass, each in ceil(2n/3) seeds:
# tkpar solo t<-3; newborn tokens per opening below LT's; LT2 beats LT alone (vs_LT solo t>2). Kill: tkpar solo |t|<2
# in every seed. Extension: a grey t (tkpar solo in [-3,-2], vs_LT solo in [2,3]) that decides the verdict.
# Usage: tools/w/sl2_verdict.sh [DIR] [AR5DIR] [env: PFX=w2a8_LT2 ABL=tkpar; the high-fidelity arm: PFX=w2a8_LT3 ABL=keephalf]
d="${1:-docs/results/sl2}";r="${2:-docs/results/ar5}";tmp=$(mktemp);pfx="${PFX:-w2a8_LT2}";abl="${ABL:-tkpar}"
nb(){ awk '$1=="knowledge"{for(i=3;i<=NF;++i)if($i~/^0:/){split($i,x,"[:/]");if(x[3]>0)printf "%.3f",x[2]/x[3]}}' "$1" 2>/dev/null; }
printf "| seed | $abl solo (t) | $abl h2h (t) | noteach solo (t) | freeze solo (t) | vs LT solo (t) | vs LT h2h (t) | vs L solo (t) | vs E solo (t) | vs E h2h (t) | newborn tokens/opening arm (LT) | vs own e1000 (t) | max reseeds |\n|---|---|---|---|---|---|---|---|---|---|---|---|---|\n"
for f in "$d"/${pfx}_s*.txt;do [ -f "$f" ]||continue;s=${f##*_s};s=${s%.txt}
  awk -v s=$s -v F="$tmp" -v A="$abl" -v P="$pfx" -v nbn="$(nb "$f")" -v nbt="$(nb "$r/w2a7_LT_s$s.txt")" 'function c(k){return (k in V)?V[k]:"-"}
    NF>=5&&$1!="knowledge"&&$1!="=="{V[$1]=$3" ("$5")";T[$1]=$5}index($1,P"_s")==1&&$1~/:[0-9]+:[0-9]+/{split($1,z,":");R=z[3]}$1=="vs_own"{O=$3" ("$5")"}
    END{printf "| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s (%s) | %s | %s |\n",s,c(A"_solo"),c(A),c("noteach_solo"),c("freeze_solo"),c("vs_LT_solo"),c("vs_LT"),c("vs_L_solo"),c("vs_E_solo"),c("vs_E"),nbn,nbt,O,R
      printf "%s %s %s %s %s\n",s,((A"_solo") in T)?T[A"_solo"]:"-",("vs_LT_solo" in T)?T["vs_LT_solo"]:"-",nbn==""?"-":nbn,nbt==""?"-":nbt >> F}' "$f"
done
awk -v A="$abl" -v P="$pfx" '{n++;tk=$2;vl=$3;a=$4;b=$5
  if(tk!="-"){C1+=tk<-3;L1+=tk<-3;H1+=tk<=-2;if(tk>=-3&&tk<=-2)g=g" "A"_s"$1;if(tk>-2&&tk<2)nk++}
  if(vl!="-"){C3+=vl>2;L3+=vl>3;H3+=vl>=2;if(vl>=2&&vl<=3)g=g" vsLT_s"$1}
  if(a!="-"&&b!="-")C2+=a+0<b+0}
  END{b0=int((2*n+2)/3);ok=C1>=b0&&C2>=b0&&C3>=b0;lo=L1>=b0&&C2>=b0&&L3>=b0;hi=H1>=b0&&C2>=b0&&H3>=b0
    v=ok?"PASS":"FAIL";if(n<3)v="PENDING (fewer than 3 seeds)";else if(n<6&&lo!=hi)v="EXTEND to 6 seeds before a verdict (provisional "v")"
    printf "\n%s: %d seeds scored, bar %d; %s solo %d, newborns below LT %d, beats LT alone %d\n  %s%s\nkill (%s solo |t|<2 in every seed): %s\n",P,n,b0,A,C1+0,C2+0,C3+0,v,g!=""?"; grey zone:"g:"",A,n==0?"PENDING":nk==n?"MET":"not met"}' "$tmp"
rm -f "$tmp"
