#!/usr/bin/env bash
# AR6 verdict (docs/ARTIFACTS.md) from DIR/w2b0_{E,L,LT,LT3}_s*.txt. Solo primary. Each criterion in ceil(2n/3) seeds:
#  L: freeze_solo t<-3 and vs_E_solo t>2. LT, LT3: noteach_solo t<-3, vs_L_solo t>2, newborn (age 0-99) tokens per
#  opening below L's of the same seed. Kill: noteach_solo |t|<2 in every scored seed of LT and LT3.
#  Extension: a grey t (freeze/noteach solo in [-3,-2], vs_E/vs_L solo in [2,3]) that decides the verdict.
# Usage: [PFX=w2b0] tools/w/ar6_verdict.sh [DIR]   (PFX: run-name prefix of the score files, e.g. w2b5 for AR8)
d="${1:-docs/results/ar6}";P="${PFX:-w2b0}";tmp=$(mktemp)
nb(){ awk '$1=="knowledge"{for(i=3;i<=NF;++i)if($i~/^0:/){split($i,x,"[:/]");if(x[3]>0)printf "%.3f",x[2]/x[3]}}' "$1" 2>/dev/null; }
tp(){ awk '$1=="knowledge"{for(i=3;i<NF;++i)if($i=="tokens_per_opening")print $(i+1)}' "$1" 2>/dev/null; }
printf "| run | freeze solo (t) | noteach solo (t) | vs E solo (t) | vs L solo (t) | vs E h2h (t) | vs L h2h (t) | tokens/opening all (newborn) | max reseeds |\n|---|---|---|---|---|---|---|---|---|\n"
for a in E L LT LT3;do for f in "$d"/${P}_${a}_s*.txt;do [ -f "$f" ]||continue;s=${f##*_s};s=${s%.txt}
  awk -v a=$a -v s=$s -v P="$P" -v F="$tmp" -v nbn="$(nb "$f")" -v nbl="$(nb "$d/${P}_L_s$s.txt")" -v tpa="$(tp "$f")" 'function c(k){return (k in V)?V[k]:"-"}function q(k){return (k in T)?T[k]:"-"}
    NF>=5&&$1!="knowledge"&&$1!="=="{V[$1]=$3" ("$5")";T[$1]=$5}$1~"^"P"_.*:[0-9]+:[0-9]+"{split($1,z,":");R=z[3]}
    END{printf "| %s s%s | %s | %s | %s | %s | %s | %s | %s (%s) | %s |\n",a,s,c("freeze_solo"),c("noteach_solo"),c("vs_E_solo"),c("vs_L_solo"),c("vs_E"),c("vs_L"),tpa,nbn,R
      printf "%s %s %s %s %s %s %s %s\n",a,s,q("freeze_solo"),q("noteach_solo"),q("vs_E_solo"),q("vs_L_solo"),nbn==""?"-":nbn,nbl==""?"-":nbl >> F}' "$f";done;done
awk 'function g(x,lo,hi){return x!="-"&&x+0>=lo&&x+0<=hi}
  {a=$1;s=$2;fz=$3;nt=$4;ve=$5;vl=$6;nb=$7;nl=$8;N[a]++
  if(a=="L"){if(fz!="-"){C[a,1]+=fz<-3;LO[a,1]+=fz<-3;HI[a,1]+=fz<=-2;if(g(fz,-3,-2))G[a]=G[a]" freeze_s"s}
    if(ve!="-"){C[a,2]+=ve>2;LO[a,2]+=ve>3;HI[a,2]+=ve>=2;if(g(ve,2,3))G[a]=G[a]" vsE_s"s}}
  if(a=="LT"||a=="LT3"){if(nt!="-"){C[a,1]+=nt<-3;LO[a,1]+=nt<-3;HI[a,1]+=nt<=-2;if(g(nt,-3,-2))G[a]=G[a]" noteach_s"s;nk++;if(nt>-2&&nt<2)kz++}
    if(vl!="-"){C[a,2]+=vl>2;LO[a,2]+=vl>3;HI[a,2]+=vl>=2;if(g(vl,2,3))G[a]=G[a]" vsL_s"s}
    if(nb!="-"&&nl!="-"){x=nb+0<nl+0;C[a,3]+=x;LO[a,3]+=x;HI[a,3]+=x}}}
  END{for(i=1;i<=3;++i){a=i==1?"L":i==2?"LT":"LT3";n=N[a]+0;if(!n)continue;b=int((2*n+2)/3);m=a=="L"?2:3;ok=lo=hi=1
      for(j=1;j<=m;++j){ok=ok&&C[a,j]>=b;lo=lo&&LO[a,j]>=b;hi=hi&&HI[a,j]>=b}
      v=ok?"PASS":"FAIL";if(n<3)v="PENDING (fewer than 3 seeds)";else if(n<6&&lo!=hi)v="EXTEND to 6 seeds before a verdict (provisional "v")"
      if(a=="L")printf "\nL: %d seeds, bar %d; freeze solo %d, beats E alone %d\n  %s%s\n",n,b,C[a,1]+0,C[a,2]+0,v,G[a]!=""?"; grey zone:"G[a]:""
      else printf "\n%s: %d seeds, bar %d; noteach solo %d, beats L alone %d, newborns below L %d\n  %s%s\n",a,n,b,C[a,1]+0,C[a,2]+0,C[a,3]+0,v,G[a]!=""?"; grey zone:"G[a]:""}
    printf "\nkill (noteach solo |t|<2 in every scored seed of LT and LT3, %d scored): %s\n",nk,nk==0?"PENDING":kz==nk?"MET":"not met"}' "$tmp"
rm -f "$tmp"
