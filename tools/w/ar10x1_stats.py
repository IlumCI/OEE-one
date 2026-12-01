#!/usr/bin/env python3
# AR10-x1 (docs/ARTIFACTS.md): fidelity selection assay statistics. Input: tools/w/ar10x1.sh output files
# ("arena side fid born kids"). Side B equals side A in self-play (the mirrored game is an exact mirror; checked), so
# side A is used. w(a) = kids of parents with a / newborns with a (ratio of sums over arenas); s = w(5,6)/w(1,2) - 1;
# 95% bootstrap over arenas (10,000 resamples, fixed seed); slope of w on a.
# Usage: tools/w/ar10x1_stats.py FILE...
import sys,random
def ld(p):
  A={};B={}
  for l in open(p):
    f=l.split()
    if len(f)!=5:continue
    k,sd,a,n,c=int(f[0]),f[1],int(f[2]),int(f[3]),int(f[4])
    (A if sd=='A' else B).setdefault(k,{})[a]=(n,c)
  return A,B
def wv(ar,D,fs):
  n=sum(D[k].get(a,(0,0))[0] for k in ar for a in fs);c=sum(D[k].get(a,(0,0))[1] for k in ar for a in fs)
  return c/n if n else float('nan')
def sl(ar,D):
  w=[wv(ar,D,[a]) for a in range(1,7)];m=sum(w)/6;return sum((a+1-3.5)*(w[a]-m) for a in range(6))/17.5
def st(ar,D):
  lo,hi=wv(ar,D,[1,2]),wv(ar,D,[5,6]);return hi/lo-1 if lo>0 else float('nan')
for p in sys.argv[1:]:
  A,B=ld(p);ar=sorted(A);same=all(A[k]==B.get(k) for k in ar)
  rg=random.Random(12345);bs=[];bl=[]
  for _ in range(10000):
    r=[rg.choice(ar) for _ in ar];bs.append(st(r,A));bl.append(sl(r,A))
  bs.sort();bl.sort();s=st(ar,A);lo,hi=bs[249],bs[9749]
  out='selected' if s>=0.05 and lo>0 else 'against' if s<=-0.05 and hi<0 else 'neutral'
  ws=' '.join('%d:%.3f'%(a,wv(ar,A,[a])) for a in range(1,7))
  nb=sum(A[k][a][0] for k in ar for a in A[k])
  print('%s arenas %d newborns %d sideB==sideA %s | w(a) %s | s %+.3f [%+.3f, %+.3f] | slope %+.4f [%+.4f, %+.4f] | %s'%(p,len(ar),nb,same,ws,s,lo,hi,sl(ar,A),bl[249],bl[9749],out))
