#!/usr/bin/env python3
# AR8c-x: knowledge curves over a game from tools/w/ar8c.sh outputs: pooled tokens per opening per tick bin for newborns
# (age 0-99) and agents aged 400+, one column pair per file.  Usage: tools/w/ar8c_curve.py LABEL=FILE ...
import sys
cols=[];bins=set()
for x in sys.argv[1:]:
  lab,p=x.split('=',1);a={}
  for l in open(p):
    f=l.split()
    if len(f)!=8:continue
    t=int(f[1]);v=list(map(int,f[2:]));s=a.setdefault(t,[0]*6)
    for i in range(6):s[i]+=v[i]
    bins.add(t)
  cols.append((lab,a))
print("tick\t"+"\t".join("%s:newborn\t%s:400+"%(l,l) for l,_ in cols))
for t in sorted(bins):
  r=[]
  for _,a in cols:
    s=a.get(t,[0]*6);r.append("%.2f(%d)"%(s[0]/s[1],s[1]) if s[1] else "-(0)");r.append("%.2f(%d)"%(s[4]/s[5],s[5]) if s[5] else "-(0)")
  print("%d\t%s"%(t,"\t".join(r)))
