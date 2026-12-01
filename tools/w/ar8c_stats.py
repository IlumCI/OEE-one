#!/usr/bin/env python3
# AR8c statistics (docs/ARTIFACTS.md) from tools/w/ar8c.sh outputs of one run: INTACT and NOTEACH (nobody teaches).
# Tokens per opening = pooled tokens / pooled openings over arenas. Early = ticks 250-749, late = 1250-1999; newborn =
# age 0-99, old = age 400+. (T) D = log(late/early newborn, intact) - log(late/early newborn, noteach) < 0;
# (R) Q = log(late newborn intact / late old noteach) < 0; 95% intervals from a paired bootstrap over the 16 arenas
# (2000 resamples, seed 1). With one file (no teaching arm: L, E), the intact newborn slope only.
# Usage: tools/w/ar8c_stats.py LABEL INTACT [NOTEACH]
import sys,math,random
def rd(p):
  a={}
  for l in open(p):
    f=l.split()
    if len(f)!=8:continue
    k,t=int(f[0]),int(f[1]);v=list(map(int,f[2:]));a.setdefault(k,{})[t]=v
  return a
E,L=(250,500),(1250,1500,1750)
def tpo(a,ks,win,cls):
  t=o=0
  for k in ks:
    for b in win:
      v=a.get(k,{}).get(b)
      if v:t+=v[2*cls];o+=v[2*cls+1]
  return (t/o if o else float('nan')),o
def slope(a,ks):
  x,_=tpo(a,ks,L,0);y,_=tpo(a,ks,E,0);return math.log(x/y) if x==x and y==y and x>0 and y>0 else float('nan')
def qv(a,n,ks):
  x,_=tpo(a,ks,L,0);y,_=tpo(n,ks,L,2);return math.log(x/y) if x==x and y==y and x>0 and y>0 else float('nan')
lab=sys.argv[1];A=rd(sys.argv[2]);N=rd(sys.argv[3]) if len(sys.argv)>3 else None;ks=list(range(16))
def ci(f):
  rng=random.Random(1);v=[]
  for _ in range(2000):
    s=[rng.randrange(16) for _ in range(16)];x=f(s)
    if x==x:v.append(x)
  if not v:return float('nan'),float('nan'),0  # no data (e.g. the untaught population died out)
  v.sort();return v[int(0.025*len(v))],v[int(0.975*len(v))-1],len(v)
vd=lambda x,hi:"n/a (no data)" if x!=x or hi!=hi else("PASS" if hi<0 else "fail")
def show(nm,a):
  r=[]
  for w,c in ((E,0),(L,0),(E,2),(L,2)):
    x,o=tpo(a,ks,w,c);r.append("%.2f(%d)"%(x,o))
  return "%s newborn early %s late %s | age400+ early %s late %s"%(nm,r[0],r[1],r[2],r[3])
print("== %s"%lab);print("  "+show("intact ",A))
s=slope(A,ks);lo,hi,m=ci(lambda q:slope(A,q))
print("  intact newborn slope log(late/early) %.3f [%.3f, %.3f]"%(s,lo,hi))
if N:
  print("  "+show("noteach",N))
  sn=slope(N,ks);lo,hi,m=ci(lambda q:slope(N,q));print("  noteach newborn slope %.3f [%.3f, %.3f]"%(sn,lo,hi))
  D=s-sn;lo,hi,m=ci(lambda q:slope(A,q)-slope(N,q));print("  (T) D %.3f [%.3f, %.3f] %s"%(D,lo,hi,vd(D,hi)))
  Q=qv(A,N,ks);lo,hi,m=ci(lambda q:qv(A,N,q));print("  (R) Q %.3f [%.3f, %.3f] %s (late taught newborns %.2f vs late untaught 400+ %.2f)"%(Q,lo,hi,vd(Q,hi),tpo(A,ks,L,0)[0],tpo(N,ks,L,2)[0]))
