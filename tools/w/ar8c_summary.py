#!/usr/bin/env python3
# AR8c summary tables over seeds from docs/results/ar8c/raw (whatever exists): whole-era newborn tokens per opening
# (first bin, ticks 1250-2499, last 2500 ticks), the fidelity sweep (last 2500 ticks), greedy speech, slow learners,
# change of law. Usage: tools/w/ar8c_summary.py [RAWDIR]
import sys,os
R=sys.argv[1] if len(sys.argv)>1 else 'docs/results/ar8c/raw'
def rd(p):
  if not os.path.exists(p) or os.path.getsize(p)==0:return None
  a={}
  for l in open(p):
    f=l.split()
    if len(f)==8:
      t=int(f[1]);v=list(map(int,f[2:]));s=a.setdefault(t,[0]*6)
      for i in range(6):s[i]+=v[i]
  return a
def tpo(a,bins,c=0):
  if a is None:return '-'
  t=sum(a.get(b,[0]*6)[2*c] for b in bins);o=sum(a.get(b,[0]*6)[2*c+1] for b in bins)
  return '%.1f'%(t/o) if o else '-'
F=(0,);M=(1250,1875);P=(7500,8125,8750,9375)
print("Whole era (10,000 ticks), newborn tokens per opening: first 625 ticks / ticks 1,250-2,499 / last 2,500 ticks\n")
print("| Seed | LT3 | LT3, nobody teaches | LT | LT, nobody teaches | L | E |\n|---|---|---|---|---|---|---|")
for s in range(1,7):
  row=[]
  for n in (f'w2b5_LT3_s{s}_era',f'w2b5_LT3_s{s}_era_nt',f'w2b5_LT_s{s}_era',f'w2b5_LT_s{s}_era_nt',f'w2b5_L_s{s}_era',f'w2b0_E_s{s}_era'):
    a=rd(f'{R}/{n}.txt');row.append('-' if a is None else f'{tpo(a,F)} / {tpo(a,M)} / {tpo(a,P)}')
  if any(x!='-' for x in row):print(f"| {s} | "+" | ".join(row)+" |")
print("\nFidelity at test time (LT3), newborn tokens per opening in the last 2,500 ticks\n")
print("| Seed | 1/2 | 3/4 | 7/8 (evolved) | 15/16 | 63/64 | nearly all | greedy at 7/8 | greedy at 63/64 |\n|---|---|---|---|---|---|---|---|---|")
for s in range(1,7):
  row=[tpo(rd(f'{R}/w2b5_LT3_s{s}_fid{k}.txt'),P) for k in (1,2,3,4,6,16)]+[tpo(rd(f'{R}/w2b5_LT3_s{s}_greedy.txt'),P),tpo(rd(f'{R}/w2b5_LT3_s{s}_greedy_fid6.txt'),P)]
  if any(x!='-' for x in row):print(f"| {s} | "+" | ".join(row)+" |")
print("\nSlow learners (LT3, raw-input rate set at test time), newborn tokens per opening: first 625 ticks / last 2,500 ticks\n")
print("| Seed | 2^-3 | 2^-5 | 2^-5, nobody teaches | 2^-7 | 2^-7, nobody teaches |\n|---|---|---|---|---|---|")
for s in range(1,7):
  row=[]
  for n in (f'w2b5_LT3_s{s}_fid3',f'w2b5_LT3_s{s}_xeta5',f'w2b5_LT3_s{s}_xeta5_nt',f'w2b5_LT3_s{s}_xeta7',f'w2b5_LT3_s{s}_xeta7_nt'):
    a=rd(f'{R}/{n}.txt');row.append('-' if a is None else f'{tpo(a,F)} / {tpo(a,P)}')
  if any(x!='-' for x in row):print(f"| {s} | "+" | ".join(row)+" |")
print("\nChange of law: newborn tokens per opening in the first 1,000 / 2,000-2,999 / 4,000-4,999 ticks under the second era's laws\n")
print("| Seed | LT3 after the change | LT3 from scratch | LT3 nobody teaches, after | LT3 nobody teaches, from scratch | LT after | LT from scratch |\n|---|---|---|---|---|---|---|")
for s in range(1,7):
  def ch(n,off):
    a=rd(f'{R}/{n}.txt')
    return '-' if a is None else ' / '.join(tpo(a,(off+d,)) for d in (0,2000,4000))
  row=[ch(f'w2b5_LT3_s{s}_chg',10000),ch(f'w2b5_LT3_s{s}_e1fresh',0),ch(f'w2b5_LT3_s{s}_chg_nt',10000),ch(f'w2b5_LT3_s{s}_e1fresh_nt',0),ch(f'w2b5_LT_s{s}_chg',10000),ch(f'w2b5_LT_s{s}_e1fresh',0)]
  if any(x!='-' for x in row):print(f"| {s} | "+" | ".join(row)+" |")
