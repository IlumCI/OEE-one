#!/usr/bin/env python3
# AR10-x7 (docs/ARTIFACTS.md): the knowledge/habits split on the AR8c LT3 champions. Reads tools/w/ar10x3_stats.py
# output for x7_lt3_sN_splitA.txt (A 1: arm K, the law; A 2: arm B, habits) and prints s per arm with intervals and the
# verdict over seeds 1-6 (4 of 6). Usage: tools/w/ar10x7_summary.py STATS_FILE
import sys,re
T={};cur=None
for l in open(sys.argv[1]):
  m=re.match(r'x7_lt3_s(\d)_split(\d)\.txt',l)
  if m:cur=(int(m.group(1)),int(m.group(2)));T[cur]={};continue
  m=re.match(r'\s+(.+?)\s+low\s+\S+\s+high\s+\S+\s+ratio ([0-9.]+) \[([0-9.]+), ([0-9.]+)\]',l)
  if m and cur:T[cur][m.group(1).strip()]=tuple(float(m.group(i)) for i in (2,3,4))
def s(k):v,lo,hi=T[k]['w offspring/individual'];return v-1,lo-1,hi-1
f=lambda k,n:'%.3f'%T[k][n][0]+('*' if T[k][n][1]>1 or T[k][n][2]<1 else '')
print('| LT3 seed | law only: s [95%] | habits only: s [95%] | repro share K / B | eat share K / B | futile share of eats K / B |')
print('|---|---|---|---|---|---|')
conf=ref=0
for sd in range(1,7):
  if (sd,1) not in T or (sd,2) not in T:continue
  K,B=s((sd,1)),s((sd,2))
  print('| %d | %+.3f [%+.3f, %+.3f] | %+.3f [%+.3f, %+.3f] | %s / %s | %s / %s | %s / %s |'%(sd,*K,*B,f((sd,1),'repro share'),f((sd,2),'repro share'),f((sd,1),'eat share'),f((sd,2),'eat share'),f((sd,1),'futile share of eats'),f((sd,2),'futile share of eats')))
  if B[0]<0 and B[2]<0 and K[0]>=B[0]+0.05:conf+=1
  if K[0]<=B[0]:ref+=1
print('\nseeds 1-6: split confirmed in %d, refuted (s_K <= s_B) in %d -> %s'%(conf,ref,'CONFIRMED' if conf>=4 else 'REFUTED' if ref>=4 else 'UNCLEAR'))
