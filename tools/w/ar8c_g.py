#!/usr/bin/env python3
# AR8c-x 4 (docs/ARTIFACTS.md): G = log(late newborn tokens per opening of run A / of run B), both from tools/w/ar8c.sh
# outputs (same 16 arenas); 95% interval from a bootstrap over arenas (2000 resamples, seed 1; the same resampled arenas
# for both, as the arenas are shared). Late = ticks 1250-1999, newborn = age 0-99.  Usage: ar8c_g.py LABEL A B
import sys,math,random
def rd(p):
  a={}
  for l in open(p):
    f=l.split()
    if len(f)==8:a.setdefault(int(f[0]),{})[int(f[1])]=list(map(int,f[2:]))
  return a
L=(1250,1500,1750)
def tpo(a,ks):
  t=o=0
  for k in ks:
    for b in L:
      v=a.get(k,{}).get(b)
      if v:t+=v[0];o+=v[1]
  return t/o if o else float('nan')
lab,A,B=sys.argv[1],rd(sys.argv[2]),rd(sys.argv[3]);ks=list(range(16))
g=lambda q:math.log(tpo(A,q)/tpo(B,q))
rng=random.Random(1);v=[]
for _ in range(2000):
  s=[rng.randrange(16) for _ in range(16)];x=g(s)
  if x==x:v.append(x)
v.sort();lo,hi=v[int(0.025*len(v))],v[int(0.975*len(v))-1]
print("%s: late newborn tokens/opening %.2f vs %.2f, G %.3f [%.3f, %.3f] %s"%(lab,tpo(A,ks),tpo(B,ks),g(ks),lo,hi,"PASS" if hi<0 else "fail"))
