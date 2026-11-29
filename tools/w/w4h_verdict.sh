#!/usr/bin/env bash
# W4h verdict (docs/WORLD.md, W4h protocol and clarification) from DIR/w4l_{E,L,LV}_s*.txt (runs8/w4h_score.sh).
# A seed passes if the no-feed ablation in fresh homestead arenas costs fitness (share < 0.5, t < -3). An arm passes in
# at least 2 of 3 seeds; if E also passes, the cause is the code. Kill: no-feed costs nothing (t > -3 or share >= 0.5)
# in every seed of both learning arms. Usage: tools/w/w4h_verdict.sh [DIR]
d="${1:-docs/results/w4h}"
printf "| run | no-feed fresh (t) | no-feed own world (t) | feed champion / random | home champion / random | freeze solo (t) | vs E h2h (t) | vs E solo (t) | notd solo (t) |\n|---|---|---|---|---|---|---|---|---|\n"
for a in E L LV;do for f in "$d"/w4l_${a}_s*.txt;do [ -f "$f" ]||continue;s=${f##*_s};s=${s%.txt}
  awk -v a=$a -v s=$s 'function c(k){return (k in V)?V[k]:"-"}
    $1=="nofeed"&&$3=="fresh"{V["nf"]=$4" ("$6")";NF_[1]=$4;NT[1]=$6}$1=="nofeed"&&$3=="own"{V["no"]=$4" ("$6")"}
    $1=="champion"{for(i=2;i<=NF;++i){if($i=="feed")cf=$(i+1);if($i=="home")ch=$(i+1)}}$1=="random"{for(i=2;i<=NF;++i){if($i=="feed")rf=$(i+1);if($i=="home")rh=$(i+1)}}
    $1=="freeze_solo"||$1=="vs_E"||$1=="vs_E_solo"||$1=="notd_solo"{V[$1]=$3" ("$5")"}
    END{printf "| %s s%s | %s | %s | %s / %s | %s / %s | %s | %s | %s | %s |\n",a,s,c("nf"),c("no"),cf,rf,ch,rh,c("freeze_solo"),c("vs_E"),c("vs_E_solo"),c("notd_solo")
      printf "%s %s %s %s\n",a,s,NF_[1],NT[1] > "/dev/stderr"}' "$f";done;done 2> /tmp/w4hv.$$
awk '{n[$1]++;if($3!=""&&$3<0.5&&$4<-3)p[$1]++;if(!($3!=""&&$3<0.5&&$4<-3))z[$1]++}
  END{for(a in n)printf "\n%s: %d seeds; no-feed costs fitness in fresh arenas in %d -> %s",a,n[a],p[a]+0,(p[a]>=2?"PASS":"no pass");
    nk=n["L"]+n["LV"];printf "\n\nkill (no-feed costs nothing in every seed of L and LV, %d scored): %s\n",nk,nk==0?"PENDING":(z["L"]+z["LV"]==nk?"MET":"not met")}' /tmp/w4hv.$$
rm -f /tmp/w4hv.$$
