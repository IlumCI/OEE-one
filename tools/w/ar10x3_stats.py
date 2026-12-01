#!/usr/bin/env python3
# AR10-x3 (docs/ARTIFACTS.md): where the cost of fidelity falls. Input: tools/w/ar10x3.sh output ("arena fid born kids
# ticks noop fwd left right eat repro attack starved aged killed agesum tokY openY tokO openO resY resO"). For high
# (a=5,6) over low (a=1,2): ratios of pooled measures with a 95% bootstrap interval over arenas (10,000, fixed seed).
# Usage: tools/w/ar10x3_stats.py FILE...
import sys,random
C=['born','kids','ticks','noop','fwd','left','right','eat','repro','attack','starved','aged','killed','agesum','tokY','openY','tokO','openO','resY','resO','futile','futeat']
def ld(p):
  D={}
  for l in open(p):
    f=l.split()
    if len(f) not in (22,24):continue  # 24 with v46's futile counters (AR10-x6)
    D.setdefault(int(f[0]),{})[int(f[1])]=dict(zip(C,list(map(int,f[2:]))+[0,0]))
  return D
def sm(D,ar,fs):
  t=dict.fromkeys(C,0)
  for k in ar:
    for a in fs:
      if a in D[k]:
        for c in C:t[c]+=D[k][a][c]
  return t
def dv(x,y):return x/y if y else float('nan')
M=[('w offspring/individual',lambda t:dv(t['kids'],t['born'])),('L agent-ticks/individual',lambda t:dv(t['ticks'],t['born'])),
   ('b births/1000 agent-ticks',lambda t:1e3*dv(t['kids'],t['ticks'])),('eat share',lambda t:dv(t['eat'],t['ticks'])),
   ('attack share',lambda t:dv(t['attack'],t['ticks'])),('repro share',lambda t:dv(t['repro'],t['ticks'])),
   ('fwd share',lambda t:dv(t['fwd'],t['ticks'])),('starved/individual',lambda t:dv(t['starved'],t['born'])),
   ('killed/individual',lambda t:dv(t['killed'],t['born'])),('aged/individual',lambda t:dv(t['aged'],t['born'])),
   ('mean age at death',lambda t:dv(t['agesum'],t['starved']+t['aged']+t['killed'])),
   ('tokens/1000 agent-ticks',lambda t:1e3*dv(t['tokY']+t['tokO'],t['ticks'])),
   ('tokens/opening <100',lambda t:dv(t['tokY'],t['openY'])),('tokens/opening 100+',lambda t:dv(t['tokO'],t['openO'])),
   ('openings/individual',lambda t:dv(t['openY']+t['openO'],t['born'])),
   ('old/young tokens per opening',lambda t:dv(dv(t['tokO'],t['openO']),dv(t['tokY'],t['openY']))),
   ('futile action share',lambda t:dv(t['futile'],t['ticks'])),('futile share of eats',lambda t:dv(t['futeat'],t['eat']))]
for p in sys.argv[1:]:
  D=ld(p);ar=sorted(D);rg=random.Random(12345);bs=[[] for _ in M]
  for _ in range(10000):
    r=[rg.choice(ar) for _ in ar];lo,hi=sm(D,r,[1,2]),sm(D,r,[5,6])
    for i,(n,f) in enumerate(M):bs[i].append(dv(f(hi),f(lo)))
  lo,hi=sm(D,ar,[1,2]),sm(D,ar,[5,6]);print('%s (%d arenas)'%(p,len(ar)))
  for i,(n,f) in enumerate(M):
    b=sorted(bs[i]);r=dv(f(hi),f(lo));fl='*' if b[249]>1 or b[9749]<1 else ' '
    print('  %-30s low %9.4f high %9.4f ratio %.3f [%.3f, %.3f] %s'%(n,f(lo),f(hi),r,b[249],b[9749],fl))
