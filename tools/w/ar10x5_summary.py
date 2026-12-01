#!/usr/bin/env python3
# AR10-x5 (docs/ARTIFACTS.md): the habit cost under a learner that counts a birth's energy as kept (-life_repro 1).
# Reads tools/w/ar10x3_stats.py outputs: X4 (x4_stats.txt: arm B = split2), X3 (x3_stats.txt: full fidelity), X5
# (x5_stats.txt: x5_sN_payP_B / _F). Prints s and repro-share ratios side by side and the verdict (seeds 1-3, art_pay 600).
# Usage: tools/w/ar10x5_summary.py X3 X4 X5
import sys,re
def rd(p,pat):
  T={};cur=None
  for l in open(p):
    m=re.match(pat,l)
    if m:cur=tuple(m.groups());T[cur]={};continue
    m=re.match(r'\s+(.+?)\s+low\s+\S+\s+high\s+\S+\s+ratio ([0-9.]+) \[([0-9.]+), ([0-9.]+)\]',l)
    if m and cur:T[cur][m.group(1).strip()]=tuple(float(m.group(i)) for i in (2,3,4))
  return T
X3=rd(sys.argv[1],r'x3_s(\d)_pay(\d+)\.txt');X4=rd(sys.argv[2],r'x4_s(\d)_pay(\d+)_split(\d)\.txt');X5=rd(sys.argv[3],r'x5_s(\d)_pay(\d+)_([BF])\.txt')
def s(r):v,lo,hi=r['w offspring/individual'];return v-1,lo-1,hi-1
def rp(r):v,lo,hi=r['repro share'];return '%.3f%s'%(v,'*' if lo>1 or hi<1 else '')
print('| Seed, art_pay | habits only, energy reward (x4) | habits only, births kept (x5) | full, energy reward (x3) | full, births kept (x5) | repro share ratio, habits: x4 / x5 |')
print('|---|---|---|---|---|---|')
f=lambda t:'%+.3f [%+.3f, %+.3f]'%t
mech=rem=0
for p in ('150','600'):
  for sd in ('1','2','3','4'):
    b4,b5,f3,f5=X4[(sd,p,'2')],X5[(sd,p,'B')],X3[(sd,p)],X5[(sd,p,'F')]
    print('| %s, %s | %s | %s | %s | %s | %s / %s |'%(sd,p,f(s(b4)),f(s(b5)),f(s(f3)),f(s(f5)),rp(b4),rp(b5)))
    if p=='600' and sd in '123':
      if s(b5)[0]>=s(b4)[0]+0.05 and abs(b5['repro share'][0]-1)<abs(b4['repro share'][0]-1):mech+=1
      if s(f5)[0]>0 and s(f5)[1]>0:rem+=1
print('\nseeds 1-3 at art_pay 600: mechanism supported in %d (needs 2), remedy in %d (needs 2) -> mechanism %s, remedy %s'%(mech,rem,'SUPPORTED' if mech>=2 else 'NOT SUPPORTED','YES' if rem>=2 else 'NO'))
