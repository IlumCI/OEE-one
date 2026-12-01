#include "w/life.hpp"

#include <algorithm>

#include "w/world.hpp"

namespace oee::w {

std::uint32_t LifeCfg::mask(int na,bool matter) const{std::uint32_t m=0;
  for(int a=0;a<na&&a<32;++a){if(a==5&&!repro)continue;if(matter&&a>=7&&a<=10&&!(a==9&&feed))continue;if(!matter&&a==7)continue;m|=1u<<a;}return m;}
void Life::init(int RR,int DD,int nn,int ns,int xx,int oo,int td){R=RR;D=DD;na=nn;nl=na+ns;nx=xx;so=oo;J=D+1+nx;W.assign((std::size_t)R*nl*J,0);e.assign((std::size_t)R*nl*J,0);b.assign(R,0);
  nc=td?1+nx:0;const std::size_t q=td?(std::size_t)R:0;C.assign(q*nc,0);xp.assign(q*nx,0);vp.assign(q,0);rp.assign(q,0);hp.assign(q,0);}
void Life::reset(int r){const std::size_t n=(std::size_t)nl*J;std::fill(W.begin()+r*n,W.begin()+(r+1)*n,0);std::fill(e.begin()+r*n,e.begin()+(r+1)*n,0);b[r]=0;
  if(nc){std::fill(C.begin()+(std::size_t)r*nc,C.begin()+(std::size_t)(r+1)*nc,0);std::fill(xp.begin()+(std::size_t)r*nx,xp.begin()+(std::size_t)(r+1)*nx,0);vp[r]=rp[r]=0;hp[r]=0;}}
void Life::inherit(int rd,int rs,int keep){const std::size_t n=(std::size_t)nl*J;
  for(std::size_t i=0;i<n;++i){const std::int32_t w=W[rs*n+i];W[rd*n+i]=keep<=1?w>>1:w-(w>>keep);e[rd*n+i]=0;}b[rd]=b[rs];
  if(nc){for(int j=0;j<nc;++j){const std::int32_t w=C[(std::size_t)rs*nc+j];C[(std::size_t)rd*nc+j]=keep<=1?w>>1:w-(w>>keep);}hp[rd]=0;}}  // TD: the critic is taught alike
void Life::inherit2(int rd,int rs,int ka,int ks){const std::size_t n=(std::size_t)nl*J,na_=(std::size_t)na*J;
  for(std::size_t i=0;i<n;++i){const std::int32_t w=W[rs*n+i];const int k=i<na_?ka:ks;W[rd*n+i]=k<=1?w>>1:w-(w>>k);e[rd*n+i]=0;}b[rd]=b[rs];
  if(nc){for(int j=0;j<nc;++j){const std::int32_t w=C[(std::size_t)rs*nc+j];C[(std::size_t)rd*nc+j]=ka<=1?w>>1:w-(w>>ka);}hp[rd]=0;}}
void Life::inherit_mean(int rd,const int* rs,int n,int keep){const std::size_t m=(std::size_t)nl*J;std::int64_t bs=0;
  for(std::size_t i=0;i<m;++i){std::int64_t s=0;for(int q=0;q<n;++q)s+=W[(std::size_t)rs[q]*m+i];const std::int32_t w=(std::int32_t)(s/n);W[(std::size_t)rd*m+i]=keep<=1?w>>1:w-(w>>keep);e[(std::size_t)rd*m+i]=0;}
  for(int q=0;q<n;++q)bs+=b[rs[q]];b[rd]=(std::int32_t)(bs/n);
  if(nc){for(int j=0;j<nc;++j){std::int64_t s=0;for(int q=0;q<n;++q)s+=C[(std::size_t)rs[q]*nc+j];const std::int32_t w=(std::int32_t)(s/n);C[(std::size_t)rd*nc+j]=keep<=1?w>>1:w-(w>>keep);}hp[rd]=0;}}
void Life::copy_row(int rd,const Life& s,int rs){const std::size_t n=(std::size_t)nl*J;
  std::copy(s.W.begin()+rs*n,s.W.begin()+(rs+1)*n,W.begin()+rd*n);std::copy(s.e.begin()+rs*n,s.e.begin()+(rs+1)*n,e.begin()+rd*n);b[rd]=s.b[rs];
  if(nc&&s.nc==nc){std::copy(s.C.begin()+(std::size_t)rs*nc,s.C.begin()+(std::size_t)(rs+1)*nc,C.begin()+(std::size_t)rd*nc);std::copy(s.xp.begin()+(std::size_t)rs*nx,s.xp.begin()+(std::size_t)(rs+1)*nx,xp.begin()+(std::size_t)rd*nx);vp[rd]=s.vp[rs];rp[rd]=s.rp[rs];hp[rd]=s.hp[rs];}}
namespace {
inline int xin(const std::int8_t* h,const std::int8_t* x,int j,int D){return j<D?h[j]:j==D?64:x[j-D-1];}
constexpr int kJ=1024;  // inputs gathered into one array (branch-free loops the compiler vectorises); larger J: scalar path
inline void gather(std::int32_t* X,const std::int8_t* h,const std::int8_t* x,int D,int J){for(int j=0;j<D;++j)X[j]=h[j];X[D]=64;for(int j=D+1;j<J;++j)X[j]=x[j-D-1];}
inline std::int64_t dot(const std::int32_t* __restrict w,const std::int32_t* __restrict X,int a,int b){std::int64_t s=0;for(int j=a;j<b;++j)s+=(std::int64_t)w[j]*X[j];return s;}
// trace and synapse update over inputs a..b-1 at shift s (the loop of learn8; dm = d*m, the same product as d*t*m)
inline void upd(std::int32_t* __restrict w,std::int32_t* __restrict t,const std::int32_t* __restrict X,int a,int b,std::int64_t lam,std::int64_t g,std::int64_t dm,int s){
  for(int j=a;j<b;++j){std::int64_t tr=(((std::int64_t)t[j]*lam)>>8)+((g*X[j])>>7);tr=std::min<std::int64_t>(std::max<std::int64_t>(tr,-(1LL<<30)),1LL<<30);t[j]=(std::int32_t)tr;
    std::int64_t nw=(std::int64_t)w[j]+((dm*tr)>>s);nw=std::min<std::int64_t>(std::max<std::int64_t>(nw,-(1LL<<28)),1LL<<28);w[j]=(std::int32_t)nw;}}
// TD order: the pending error dm moves the synapses along the traces of the last tick, then this tick's eligibility
// enters the traces
inline void updtd(std::int32_t* __restrict w,std::int32_t* __restrict t,const std::int32_t* __restrict X,int a,int b,std::int64_t lam,std::int64_t g,std::int64_t dm,int s){
  for(int j=a;j<b;++j){std::int64_t nw=(std::int64_t)w[j]+((dm*t[j])>>s);nw=std::min<std::int64_t>(std::max<std::int64_t>(nw,-(1LL<<28)),1LL<<28);w[j]=(std::int32_t)nw;
    std::int64_t tr=(((std::int64_t)t[j]*lam)>>8)+((g*X[j])>>7);tr=std::min<std::int64_t>(std::max<std::int64_t>(tr,-(1LL<<30)),1LL<<30);t[j]=(std::int32_t)tr;}}
}
void Life::apply(const LifeCfg& c,std::uint32_t msk,int r,const std::int8_t* h,const std::int8_t* x,std::int8_t* l) const{
  if(!c.on)return;
  std::int32_t X[kJ];const bool v=J<=kJ;if(v)gather(X,h,x,D,J);
  for(int a=0;a<nl;++a){if(a<na&&!((msk>>a)&1u))continue;const std::int32_t* w=&W[((std::size_t)r*nl+a)*J];std::int64_t s=0;const int j0=a<na||c.symh?0:D;
    if(v)s=dot(w,X,j0,J);else for(int j=j0;j<J;++j)s+=(std::int64_t)w[j]*xin(h,x,j,D);
    const int li=a<na?a:so+a-na;l[li]=(std::int8_t)std::clamp<std::int64_t>((std::int64_t)l[li]+(s>>16),-128,127);}}
// Units: g = 1[a chosen] - pi_a in Q15; trace e += g*x*256 per tick (x the input, int8); delta = dE - baseline in Q8
// (energy units * 256); m in Q7 (128 = 1). dW = delta*e*m >> (eta + 15), i.e. W += 2^-eta * m * delta(energy) * e.
// One tick with g = 1, delta = 1 energy unit, m = 1 changes the action's plastic logit by about 2^-eta * 256 * |x|^2 /
// 65536 (|x|^2 summed over the J inputs). The symbol head (rows na..na+3) is a second softmax over logits so..so+3 with
// its own g (the symbol emitted) and the same delta, traces and rate.
void Life::learn8(const LifeCfg& c,std::uint32_t msk,int r,const std::int8_t* h,const std::int8_t* x,const std::int8_t* l,int a,int sg,std::int64_t r8){
  if(!c.on)return;
  const std::int64_t* E=act_weights();std::int64_t S=0;for(int k=0;k<na;++k)S+=E[(int)l[k]+128];if(S<=0)return;
  if(c.td>0&&nc)return learn_td(c,msk,r,h,x,l,a,sg,r8,S);
  const std::int64_t d=r8-b[r];b[r]+=(std::int32_t)(d>>c.beta);
  const std::int64_t m=c.mod?(std::int64_t)l[c.mlog]+128:128;
  std::int64_t Ss=0;if(nl>na)for(int k=0;k<4;++k)Ss+=E[(int)l[so+k]+128];
  std::int32_t X[kJ];const bool v=J<=kJ;if(v)gather(X,h,x,D,J);
  for(int k=0;k<nl;++k){std::int64_t g;
    if(k<na){if(!((msk>>k)&1u))continue;g=((k==a?S:0)-E[(int)l[k]+128])*32768/S;}
    else g=Ss>0&&sg>=0?((k-na==sg?Ss:0)-E[(int)l[so+k-na]+128])*32768/Ss:0;
    std::int32_t* w=&W[((std::size_t)r*nl+k)*J];std::int32_t* t=&e[((std::size_t)r*nl+k)*J];const int sh=(k<na||c.seta<0?c.eta:c.seta)+15,shx=c.xeta>=0?c.xeta+15:sh;
    const int j0=k<na||c.symh?0:D;
    if(v){upd(w,t,X,j0,D+1,c.lam,g,d*m,sh);upd(w,t,X,D+1,J,c.lam,g,d*m,shx);continue;}
    for(int j=j0;j<J;++j){const std::int64_t tr=((std::int64_t)t[j]*c.lam>>8)+((g*xin(h,x,j,D))>>7);t[j]=(std::int32_t)std::clamp<std::int64_t>(tr,-(1LL<<30),1LL<<30);
      const std::int64_t nw=(std::int64_t)w[j]+((d*t[j]*m)>>(j>D?shx:sh));w[j]=(std::int32_t)std::clamp<std::int64_t>(nw,-(1LL<<28),1LL<<28);}}}
std::int64_t Life::value(const LifeCfg& c,int r,const std::int8_t* x,const std::int8_t* l) const{std::int64_t v=0;
  if(nc){const std::int32_t* cr=&C[(std::size_t)r*nc];v=(std::int64_t)cr[0]*64;for(int j=0;j<nx;++j)v+=(std::int64_t)cr[1+j]*x[j];v>>=6;}
  if(c.vlog>=0&&l)v+=(std::int64_t)l[c.vlog]*(1LL<<c.vsh);return std::clamp<std::int64_t>(v,-(1LL<<30),1LL<<30);}
// AR7: d = r + g V(s') - V(s) for the pending tick (s, r) now that s' (inputs x, logits l) is seen; the critic moves by
// TD(0) on the inputs of s, the policy along the traces as they were after s; then this tick becomes the pending one
void Life::learn_td(const LifeCfg& c,std::uint32_t msk,int r,const std::int8_t* h,const std::int8_t* x,const std::int8_t* l,int a,int sg,std::int64_t r8,std::int64_t S){
  const std::int64_t* E=act_weights();const std::int64_t d0=r8-b[r];b[r]+=(std::int32_t)(d0>>c.beta);  // the baseline is kept (SL1 O reads it)
  std::int64_t d=0;
  if(hp[r]){const std::int64_t V=value(c,r,x,l);d=std::clamp<std::int64_t>(rp[r]+V-(V>>c.td)-vp[r],-(1LL<<22),1LL<<22);
    std::int32_t* cr=&C[(std::size_t)r*nc];const std::int8_t* xq=xp.data()+(std::size_t)r*nx;const int cs=6+c.ceta;
    cr[0]=(std::int32_t)std::clamp<std::int64_t>(cr[0]+((d*64)>>cs),-(1LL<<28),1LL<<28);
    for(int j=0;j<nx;++j)if(xq[j])cr[1+j]=(std::int32_t)std::clamp<std::int64_t>(cr[1+j]+((d*xq[j])>>cs),-(1LL<<28),1LL<<28);}
  std::int64_t Ss=0;if(nl>na)for(int k=0;k<4;++k)Ss+=E[(int)l[so+k]+128];
  std::int32_t X[kJ];const bool v=J<=kJ;if(v)gather(X,h,x,D,J);const std::int64_t dm=d*128;
  for(int k=0;k<nl;++k){std::int64_t g;
    if(k<na){if(!((msk>>k)&1u))continue;g=((k==a?S:0)-E[(int)l[k]+128])*32768/S;}
    else g=Ss>0&&sg>=0?((k-na==sg?Ss:0)-E[(int)l[so+k-na]+128])*32768/Ss:0;
    std::int32_t* w=&W[((std::size_t)r*nl+k)*J];std::int32_t* t=&e[((std::size_t)r*nl+k)*J];const int sh=(k<na||c.seta<0?c.eta:c.seta)+15,shx=c.xeta>=0?c.xeta+15:sh;
    const int j0=k<na||c.symh?0:D;
    if(v){updtd(w,t,X,j0,D+1,c.lam,g,dm,sh);updtd(w,t,X,D+1,J,c.lam,g,dm,shx);continue;}
    for(int j=j0;j<J;++j){const std::int64_t nw=(std::int64_t)w[j]+((dm*t[j])>>(j>D?shx:sh));w[j]=(std::int32_t)std::clamp<std::int64_t>(nw,-(1LL<<28),1LL<<28);
      const std::int64_t tr=((std::int64_t)t[j]*c.lam>>8)+((g*xin(h,x,j,D))>>7);t[j]=(std::int32_t)std::clamp<std::int64_t>(tr,-(1LL<<30),1LL<<30);}}
  vp[r]=value(c,r,x,l);rp[r]=r8;hp[r]=1;if(nx)std::copy(x,x+nx,xp.begin()+(std::size_t)r*nx);}
void Life::learn_obs(const LifeCfg& c,std::uint32_t msk,int r,const std::int8_t* h,const std::int8_t* x,const std::int8_t* l,int a,std::int64_t d){
  if(!c.on||a<0||a>=na||!((msk>>a)&1u))return;
  const std::int64_t* E=act_weights();std::int64_t S=0;for(int k=0;k<na;++k)S+=E[(int)l[k]+128];if(S<=0)return;
  const std::int64_t m=c.mod?(std::int64_t)l[c.mlog]+128:128;
  for(int k=0;k<na;++k){if(!((msk>>k)&1u))continue;const std::int64_t g=((k==a?S:0)-E[(int)l[k]+128])*32768/S;std::int32_t* w=&W[((std::size_t)r*nl+k)*J];
    for(int j=0;j<J;++j){const std::int64_t nw=(std::int64_t)w[j]+((d*((g*xin(h,x,j,D))>>7)*m)>>(c.eta+16));w[j]=(std::int32_t)std::clamp<std::int64_t>(nw,-(1LL<<28),1LL<<28);}}}
void Life::save(std::FILE* f) const{const std::int32_t hd[5]={R,D,na,nl,J};std::fwrite(hd,4,nl==na&&nx==0?3:5,f);  // the LL1 layout keeps its 3-word header
  std::fwrite(W.data(),4,W.size(),f);std::fwrite(e.data(),4,e.size(),f);std::fwrite(b.data(),4,b.size(),f);
  if(nc){std::fwrite(C.data(),4,C.size(),f);std::fwrite(xp.data(),1,xp.size(),f);std::fwrite(vp.data(),8,vp.size(),f);std::fwrite(rp.data(),8,rp.size(),f);std::fwrite(hp.data(),1,hp.size(),f);}}
bool Life::load(std::FILE* f){std::int32_t hd[5];const std::size_t nh=nl==na&&nx==0?3:5;if(std::fread(hd,4,nh,f)!=nh||hd[0]!=R||hd[1]!=D||hd[2]!=na||(nh==5&&(hd[3]!=nl||hd[4]!=J)))return false;
  bool ok=std::fread(W.data(),4,W.size(),f)==W.size()&&std::fread(e.data(),4,e.size(),f)==e.size()&&std::fread(b.data(),4,b.size(),f)==b.size();
  if(ok&&nc)ok=std::fread(C.data(),4,C.size(),f)==C.size()&&std::fread(xp.data(),1,xp.size(),f)==xp.size()&&std::fread(vp.data(),8,vp.size(),f)==vp.size()&&std::fread(rp.data(),8,rp.size(),f)==rp.size()&&std::fread(hp.data(),1,hp.size(),f)==hp.size();
  return ok;}

}  // namespace oee::w
