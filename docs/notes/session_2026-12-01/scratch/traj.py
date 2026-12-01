import sys;sys.path.insert(0,'tools/w');import probe,numpy as np
for f in sys.argv[1:]:
  D=probe.load(f);r=D['r'];a=r['a'].astype(int);e=r['eff'];o=r['o'];food=o[:,12].astype(int)*2;fin=o[:,32]
  fut=np.isin(a,[1,4,5,6,7,8,9])&(e==0);m0=food==0;m1=food>=2
  pe0=(a[m0]==4).mean();pe1=(a[m1]==4).mean();P=probe.pol(r['l'],D['nact']);H=-(P*np.log2(np.maximum(P,1e-300))).sum(1).mean()
  att=a==6;pa_t=(a[fin!=0]==6).mean();pa_n=(a[fin==0]==6).mean()
  print('%-40s n %7d futile %.3f  P(eat|food0) %.3f P(eat|food>=2) %.3f  P(att|agent) %.3f P(att|none) %.3f  H %.2f  pop %.1f'%(f.split('/')[-1],len(r),fut.mean(),pe0,pe1,pa_t,pa_n,H,len(r)/(2*2000)))
