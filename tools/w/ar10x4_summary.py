#!/usr/bin/env python3
# AR10-x4 (docs/ARTIFACTS.md): split assay summary. Reads tools/w/ar10x3_stats.py output for the files
# x4_sN_payP_splitA.txt (A 1: arm K, fidelity on the symbol head; A 2: arm B, fidelity on the action synapses) and
# prints s = w-ratio - 1 with its interval, and the repro share, eat share and openings ratios, then the verdict
# (seeds 1-3 at art_pay 600). Usage: tools/w/ar10x4_summary.py STATS_FILE
import sys,re
T={};cur=None
for l in open(sys.argv[1]):
  m=re.match(r'x4_s(\d)_pay(\d+)_split(\d)\.txt',l)
  if m:cur=(int(m.group(1)),int(m.group(2)),int(m.group(3)));T[cur]={};continue
  m=re.match(r'\s+(.+?)\s+low\s+\S+\s+high\s+\S+\s+ratio ([0-9.]+) \[([0-9.]+), ([0-9.]+)\]',l)
  if m and cur:T[cur][m.group(1).strip()]=tuple(float(m.group(i)) for i in (2,3,4))
def s(k):v,lo,hi=T[k]['w offspring/individual'];return v-1,lo-1,hi-1
print('| Seed, art_pay | arm K: s [95%] | arm B: s [95%] | repro share K / B | eat share K / B | openings K / B |')
print('|---|---|---|---|---|---|')
for p in (150,600):
  for sd in (1,2,3,4):
    if (sd,p,1) not in T or (sd,p,2) not in T:continue
    K,B=s((sd,p,1)),s((sd,p,2))
    f=lambda k,n:'%.3f'%T[k][n][0]+('*' if T[k][n][1]>1 or T[k][n][2]<1 else '')
    print('| %d, %d | %+.3f [%+.3f, %+.3f] | %+.3f [%+.3f, %+.3f] | %s / %s | %s / %s | %s / %s |'%(sd,p,*K,*B,f((sd,p,1),'repro share'),f((sd,p,2),'repro share'),f((sd,p,1),'eat share'),f((sd,p,2),'eat share'),f((sd,p,1),'openings/individual'),f((sd,p,2),'openings/individual')))
conf=ref=0
for sd in (1,2,3):
  if (sd,600,1) not in T or (sd,600,2) not in T:continue
  K,B=s((sd,600,1)),s((sd,600,2))
  if B[0]<0 and B[2]<0 and K[0]>=B[0]+0.05:conf+=1
  if K[0]<=B[0]:ref+=1
print('\nseeds 1-3 at art_pay 600: split confirmed in %d, refuted (s_K <= s_B) in %d -> %s'%(conf,ref,'CONFIRMED' if conf>=2 else 'REFUTED' if ref>=2 else 'UNCLEAR'))
