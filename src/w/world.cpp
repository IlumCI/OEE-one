#include "w/world.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace oee::w {

namespace {
std::uint64_t mix(std::uint64_t x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
const int FX[4]={0,1,0,-1},FY[4]={-1,0,1,0};  // dir 0 = north (y-1), clockwise
}  // namespace

const std::uint8_t kCode[16]={'<','>','{','}','+','-','.',',','[',']','E','D','S','C','W','R'};
namespace {
struct CodeIdx{std::uint8_t v[256];CodeIdx(){for(auto& x:v)x=255;for(int i=0;i<16;++i)v[kCode[i]]=(std::uint8_t)i;}};
const CodeIdx& code_idx(){static CodeIdx c;return c;}
}  // namespace

int act_of(const std::int8_t* l,int n){int b=0;for(int a=1;a<n;++a)if(l[a]>l[b])b=a;return b;}
namespace {
const std::int64_t* ew(){static std::int64_t E[256];static bool init=[]{for(int i=0;i<256;++i)E[i]=(std::int64_t)std::llround(16*std::exp2(i/16.0));return true;}();(void)init;return E;}
const std::int64_t* ew8(){static std::int64_t E[256];static bool init=[]{for(int i=0;i<256;++i)E[i]=(std::int64_t)std::llround(16*std::exp2(i/8.0));return true;}();(void)init;return E;}
int act_sample8(const std::int8_t* l,std::uint64_t bits,int n){const std::int64_t* E=ew8();std::int64_t w[32],tot=0;for(int a=0;a<n;++a){w[a]=E[(int)l[a]+128];tot+=w[a];}
  std::int64_t u=(std::int64_t)(bits%(std::uint64_t)tot);for(int a=0;a<n;++a){if(u<w[a])return a;u-=w[a];}return n-1;}
}  // namespace
const std::int64_t* act_weights(){return ew();}
int act_sample(const std::int8_t* l,std::uint64_t bits,int n){
  const std::int64_t* E=ew();std::int64_t w[32],tot=0;for(int a=0;a<n;++a){w[a]=E[(int)l[a]+128];tot+=w[a];}
  std::int64_t u=(std::int64_t)(bits%(std::uint64_t)tot);for(int a=0;a<n;++a){if(u<w[a])return a;u-=w[a];}return n-1;
}

void World::init(const WParams& pp,int founders){
  if(pp.L<5)throw std::invalid_argument("World: L must be at least 5");
  p=pp;t=0;next_id=1;const int N=p.L*p.L;res.assign(N,0);fert.assign(N,0);racc.assign(N,0);occ.assign(N,-1);ag.assign((std::size_t)p.K*p.S,Agent{});
  std::vector<double> f(N,0);
  for(int i=0;i<p.patches;++i){const std::uint64_t h=mix(p.seed*0x51ed27ULL+i);const double cx=(h&0xffff)/65536.0*p.L,cy=((h>>16)&0xffff)/65536.0*p.L;
    const double r=3+((h>>32)&0xff)/255.0*3;
    for(int y=0;y<p.L;++y)for(int x=0;x<p.L;++x){double dx=std::fabs(x-cx),dy=std::fabs(y-cy);dx=std::min(dx,p.L-dx);dy=std::min(dy,p.L-dy);
      f[y*p.L+x]+=255*std::exp(-(dx*dx+dy*dy)/(2*r*r));}}
  for(int c=0;c<N;++c){fert[c]=(std::uint8_t)std::min(255.0,std::floor(f[c]));res[c]=fert[c];}
  fp.clear();ph.clear();per=0;
  if(p.season>0){fp.assign((std::size_t)p.patches*N,0);  // the same bumps, one layer per patch
    for(int i=0;i<p.patches;++i){const std::uint64_t h=mix(p.seed*0x51ed27ULL+i);const double cx=(h&0xffff)/65536.0*p.L,cy=((h>>16)&0xffff)/65536.0*p.L;
      const double r=3+((h>>32)&0xff)/255.0*3;
      for(int y=0;y<p.L;++y)for(int x=0;x<p.L;++x){double dx=std::fabs(x-cx),dy=std::fabs(y-cy);dx=std::min(dx,p.L-dx);dy=std::min(dy,p.L-dy);
        fp[(std::size_t)i*N+y*p.L+x]=(std::uint8_t)std::min(255.0,std::floor(255*std::exp(-(dx*dx+dy*dy)/(2*r*r))));}}
    set_climate(0);for(int c=0;c<N;++c)res[c]=(std::uint8_t)cap(c);}
  mat.clear();tape.clear();mip.clear();mh0.clear();mh1.clear();mdir.clear();mst.clear();mhalt.clear();mlin.clear();mbt.clear();mfx.clear();
  nph.clear();ncyc.clear();
  if(p.matter){mat.assign(N,0);tape.assign((std::size_t)N*16,0);mip.assign(N,0);mh0.assign(N,0);mh1.assign(N,0);mdir.assign(N,0);mst.assign(N,0);
    mhalt.assign(N,0);mlin.assign(N,-1);mbt.assign(N,0);mfx.assign((std::size_t)N*4,0);if(p.irr>0)irl.assign(N,0);else irl.clear();
    if(p.land&&p.irr>0){lown.assign(N,-1);mfd.assign(N,-1);}else{lown.clear();mfd.clear();}ilin.clear();if(p.farms>0)hfm.assign(N,0);else hfm.clear();
    if(p.nodes>0){nph.assign(N,0);ncyc.assign(N,-1);const int nn=std::max(1,(int)std::lround((double)p.nodes*N/1024));int placed=0;
      for(std::uint64_t i=0;placed<nn&&i<(std::uint64_t)64*N;++i){const std::uint64_t h=mix(mix(p.seed^0x40deULL)+i);const int c=(int)(h%N);if(mat[c])continue;
        mat[c]=3;res[c]=0;nph[c]=(int)((h>>32)%(std::uint64_t)std::max(1,p.node_per));++placed;}}}
  aglyph.clear();aprog.clear();arest.clear();astat.clear();
  if(p.art>0){aglyph.assign(N,-1);aprog.assign(N,0);arest.assign(N,0);const int na=std::max(1,(int)std::lround((double)p.art*N/1024));int placed=0;
    for(std::uint64_t i=0;placed<na&&i<(std::uint64_t)64*N;++i){const std::uint64_t h=mix(mix(p.seed^0xa47eULL)+i);const int c=(int)(h%N);if(aglyph[c]>=0)continue;
      aglyph[c]=(std::int8_t)((h>>32)%(std::uint64_t)std::max(1,p.art_glyphs));++placed;}}
  fkind.clear();kstat.clear();if(p.kinds>0){fkind.assign(N,0);for(int c=0;c<N;++c)fkind[c]=(std::uint8_t)(mix(mix(p.seed^0x6b1dULL)+(std::uint64_t)c)%(std::uint64_t)p.kinds);}
  for(int k=0;k<p.K;++k)reseed_lineage(k,founders,0);
}
std::int8_t* World::kmrow(int s){const int n=p.K*p.S;if(kmem.size()!=(std::size_t)(n+p.K)*4){kmem.assign((std::size_t)(n+p.K)*4,0);kmid.assign((std::size_t)n,0);}
  const Agent& a=ag[s];if((kindmemol>>a.lineage)&1u)return &kmem[((std::size_t)n+a.lineage)*4];
  std::int8_t* m=&kmem[(std::size_t)s*4];if(kmid[s]!=a.id){std::fill(m,m+4,0);kmid[s]=a.id;}return m;}  // a newborn starts empty
bool World::ktox(int kind,long era) const{
  if(p.kind_bad>0){const int b=std::min(p.kind_bad,p.kinds-1);int bad[4]={0,0,0,0},n=0;  // exactly b distinct kinds, drawn in order
    for(std::uint64_t i=0;n<b&&i<64;++i){const int k=(int)(mix(mix(p.seed^0x70c5ULL)+(std::uint64_t)era*64+i)%(std::uint64_t)p.kinds);if(!bad[k]){bad[k]=1;++n;}}
    return bad[kind]!=0;}
  bool any=false;for(int i=0;i<p.kinds;++i)any=any||!(mix(mix(p.seed^0x70c5ULL)+(std::uint64_t)era*64+i)&1);
  if(!any)return kind!=(int)(era%p.kinds);return mix(mix(p.seed^0x70c5ULL)+(std::uint64_t)era*64+kind)&1;}
void World::art_key(int g,long era,int* key,int& k) const{
  if(p.art_family){const std::uint64_t h=mix(mix(p.seed^0xa4f0ULL)+(std::uint64_t)g),e=mix(mix(p.seed^0xe7a0ULL)+(std::uint64_t)era);  // base table, era shift and order
    k=(int)(h%7)<4?1:(int)(h%7)<6?2:3;const int sh=(int)(e%3),rev=(int)((e>>8)&1);for(int i=0;i<k;++i)key[rev?k-1-i:i]=1+((int)((h>>(8+2*i))%3)+sh)%3;}
  else{const std::uint64_t h=mix(mix(p.seed^0xa4f0ULL)+((std::uint64_t)era<<16)+(std::uint64_t)g);k=(int)(h%7)<4?1:(int)(h%7)<6?2:3;
    for(int i=0;i<k;++i)key[i]=1+(int)((h>>(8+2*i))%3);}
  if(p.art_kmax<3)k=std::min(k,std::max(1,p.art_kmax));  // AR5: short keys
  if(p.art_kfix&&k<p.art_kmax){const std::uint64_t h2=mix(mix(p.seed^0xa4f1ULL)+((std::uint64_t)era<<16)+(std::uint64_t)g);
    for(int i=k;i<p.art_kmax;++i)key[i]=1+(int)((h2>>(8+2*i))%3);k=p.art_kmax;}}  // AR6: every key art_kmax long

void World::set_climate(std::uint64_t salt){
  if(p.season<=0)return;const std::uint64_t h=mix(mix(p.seed^0xc11eULL)+salt);
  per=std::max(4,p.season/2+(int)(h%(std::uint64_t)std::max(1,p.season)));ph.assign(p.patches,0);
  for(int i=0;i<p.patches;++i)ph[i]=(int)(mix(h+i+1)%(std::uint64_t)per);
}
namespace {
// productivity of a patch at phase x of period q: triangle wave, 256 at mid-cycle, 0 for the first and last quarter
inline int prod(int x,int q){const int a=std::abs(2*x-q);return std::max(0,256*(q-2*a)/q);}
}  // namespace
int World::cap(int c) const{
  if(p.season<=0)return fert[c];const int N=p.L*p.L;int s=0;
  for(int i=0;i<p.patches;++i)s+=fp[(std::size_t)i*N+c]*prod((int)((t+ph[i])%per),per);
  return std::min(255,s>>8);
}

void World::reseed_lineage(int k,int founders,std::uint64_t salt){
  const int N=p.L*p.L;int placed=0;
  for(std::uint64_t i=0;placed<founders&&i<(std::uint64_t)64*N;++i){
    const std::uint64_t h=mix(mix(p.seed^0xf00dULL)+((std::uint64_t)k<<40)+(salt<<20)+i);const int c=(int)(h%N);if(occ[c]>=0||(p.matter&&mat[c])||is_art(c))continue;
    if(fert[c]<32&&i<(std::uint64_t)32*N)continue;  // prefer fertile cells
    int s=-1;for(int j=0;j<p.S;++j)if(!ag[(std::size_t)k*p.S+j].alive){s=j;break;}if(s<0)break;
    Agent& a=ag[(std::size_t)k*p.S+s];a=Agent{};a.x=c%p.L;a.y=c/p.L;a.dir=(int)((h>>32)&3);a.energy=p.e0;a.lineage=k;a.alive=true;a.id=next_id++;
    occ[c]=k*p.S+s;++placed;}
}

void World::observe(int slot,std::int8_t* o) const{
  std::fill(o,o+din(),0);const Agent& a=ag[slot];if(!a.alive)return;
  const int L=p.L,fx=FX[a.dir],fy=FY[a.dir],rx=-fy,ry=fx,lin=a.lineage;int i=0;  // right = forward rotated clockwise
  const bool hear=p.signals&&!((deaf>>lin)&1),hk=!((deaf_kin>>lin)&1),ho=!((deaf_other>>lin)&1);
  auto wr=[L](int z){return z<0?z+L:(z>=L?z-L:z);};  // offsets are at most 4 and L >= 5: one wrap suffices
  for(int v=2;v>=-2;--v){const int bx=a.x+v*fx,by=a.y+v*fy;
    for(int u=-2;u<=2;++u,++i){const int c=wr(by+u*ry)*L+wr(bx+u*rx);
      if(std::max(std::abs(u),std::abs(v))<=p.view&&!(p.land&&!lown.empty()&&lown[c]>=0&&lown[c]!=lin&&irl[c]>0))o[i]=(std::int8_t)(res[c]>>1);const int q=occ[c];
      if(q>=0&&q!=slot){o[25+i]=(std::int8_t)(ag[q].lineage==lin?64:-64);if(hear&&(!p.kin_sig||ag[q].lineage==lin)&&(ag[q].lineage==lin?hk:ho))o[53+i]=(std::int8_t)(32*ag[q].sig);}}}
  o[50]=(std::int8_t)std::min(127,a.energy/8);o[51]=(std::int8_t)std::min(127,a.age/4);o[52]=64;
  if(p.kinds>0){const int c0=a.y*L+a.x,cf=wr(a.y+fy)*L+wr(a.x+fx);if(res[c0]>0)o[53+fkind[c0]]=64;if(res[cf]>0)o[53+p.kinds+fkind[cf]]=64;}  // LL1c
  if(p.signals)o[78]=(std::int8_t)(32*a.sig);
  if(p.art>0){i=0;  // AR1: artifacts in the window (15*(glyph+1); no food shown there); the one in front: progress, rest
    for(int v=2;v>=-2;--v){const int bx=a.x+v*fx,by=a.y+v*fy;for(int u=-2;u<=2;++u,++i){const int c=wr(by+u*ry)*L+wr(bx+u*rx);if(aglyph[c]>=0){o[79+i]=(std::int8_t)(15*(aglyph[c]+1));o[i]=0;}}}
    const int fa=wr(a.y+fy)*L+wr(a.x+fx);if(aglyph[fa]>=0){if(p.art_code){if(arest[fa]==0)o[104+3*aglyph[fa]+aprog[fa]]=64;}
      else{o[104]=(std::int8_t)(32*aprog[fa]);o[105]=(std::int8_t)(arest[fa]>0?-64:64);}}}
  if(p.give){const int q=occ[wr(a.y+fy)*L+wr(a.x+fx)];if(q>=0&&q!=slot&&ag[q].lineage==lin)o[din()-1]=(std::int8_t)std::min(127,ag[q].energy/8);}  // IN1: need of the kin in front
  if(p.matter){i=0;
    for(int v=2;v>=-2;--v){const int bx=a.x+v*fx,by=a.y+v*fy;
      for(int u=-2;u<=2;++u,++i){const int c=wr(by+u*ry)*L+wr(bx+u*rx);o[79+i]=(std::int8_t)(mat[c]==1?48:mat[c]==2?-48:mat[c]==3?96:0);
        if(mat[c]==3)o[i]=(std::int8_t)(std::max(std::abs(u),std::abs(v))<=p.view&&ripe(c)?127:0);}}
    const int fc=wr(a.y+fy)*L+wr(a.x+fx);
    if(mat[fc]==1){const CodeIdx& ci=code_idx();for(int j=0;j<16;++j){const int x=ci.v[tape[(std::size_t)fc*16+j]];o[104+j]=(std::int8_t)(x<16?8*x+4:-64);}
      o[120]=(std::int8_t)std::min(127,mst[fc]/4);}
    o[121]=(std::int8_t)(8*a.wpos);
    if(p.land&&!lown.empty()){const int c0=a.y*L+a.x;if(irl[c0]>0&&lown[c0]>=0)o[122]=(std::int8_t)(lown[c0]==lin?64:-64);}
    if((p.home_cue||p.farm_code)&&p.farms>0&&!((nocue>>lin)&1u)){int bd=1<<30,bc=-1,bf=0,br=0;  // W4g: nearest own homestead farm
      for(int i=0;i<p.farms;++i){const int c=home_cell(lin,i);int dx=c%L-a.x,dy=c/L-a.y;if(dx>L/2)dx-=L;if(dx<-L/2)dx+=L;if(dy>L/2)dy-=L;if(dy<-L/2)dy+=L;
        const int d=std::abs(dx)+std::abs(dy);if(d<bd){bd=d;bc=c;bf=dx*fx+dy*fy;br=dx*rx+dy*ry;}}
      if(p.farm_code&&bc>=0){std::int8_t* q=o+128;auto sb=[](int s){return s<=0?0:s<40?1:s<200?2:3;};bool own=false;  // W4h: categorical farm code
        for(int i=0;i<p.farms&&!own;++i)own=home_cell(lin,i)==fc;
        if(own&&mat[fc]==1&&!hfm.empty()&&hfm[fc])q[sb(mst[fc])]=64;
        const int c0=a.y*L+a.x;if(!irl.empty()&&irl[c0]>0&&!lown.empty()&&lown[c0]>=0)q[lown[c0]==lin?4:5]=64;
        if(bd<=1)q[14]=64;else{const int af=std::abs(bf),ar=std::abs(br);const int sct=5*ar<=2*af?(bf>0?0:4):5*af<=2*ar?(br>0?2:6):bf>0?(br>0?1:7):(br>0?3:5);q[6+sct]=64;}
        if(mat[bc]==1&&!hfm.empty()&&hfm[bc])q[15+sb(mst[bc])]=64;}
      if(p.home_cue&&bc>=0){o[123]=(std::int8_t)std::clamp(8*bf,-127,127);o[124]=(std::int8_t)std::clamp(8*br,-127,127);
        o[125]=(std::int8_t)((mat[bc]==1&&!hfm.empty()&&hfm[bc])?std::min(127,mst[bc]/2):0);o[126]=(std::int8_t)(irl.empty()?0:irl[bc]/2);}}}
}

void World::tick(const std::int8_t* const* logits,std::vector<int>& born){
  const int N=p.L*p.L;std::vector<int> order;parents.clear();
  for(int s=0;s<p.K*p.S;++s)if(ag[s].alive)order.push_back(s);
  for(int i=(int)order.size()-1;i>0;--i){const int j=(int)(mix(mix(p.seed^0x7e1cULL)+((std::uint64_t)t<<20)+i)%(std::uint64_t)(i+1));std::swap(order[i],order[j]);}
  std::vector<int> act(p.K*p.S,0),code;if(p.matter)code.assign(p.K*p.S,0);const int nv_=nv(),so=sig_off();
  for(int s:order){const int k=s/p.S;const std::int8_t* l=logits[k]+(std::size_t)(s%p.S)*nv_;
    act[s]=p.stoch?act_sample(l,mix(mix(p.seed^0xac7ULL)+((std::uint64_t)t<<24)+ag[s].id),p.nact):act_of(l,p.nact);  // same draws in mirrored forks
    if((sharp>>k)&1u)act[s]=act_sample8(l,mix(mix(p.seed^0xac7ULL)+((std::uint64_t)t<<24)+ag[s].id),p.nact);else if((greedy>>k)&1u)act[s]=act_of(l,p.nact);  // analysis
    if(p.signals)ag[s].sig=(((greedysig>>k)&1u)&&(long)t>=greedy_from)?act_of(l+so,4):act_sample(l+so,mix(mix(p.seed^0x5197ULL)+((std::uint64_t)t<<24)+ag[s].id),4);  // heard next tick (AR8c-x 6: argmax)
    if(p.matter)code[s]=p.stoch?act_sample(l+16,mix(mix(p.seed^0xc0deULL)+((std::uint64_t)t<<24)+ag[s].id),16):act_of(l+16,16);
    if(((gate_eat|gate_all)>>k)&1u){const bool all=(gate_all>>k)&1u;  // analysis: draw a futile choice again
      if((all||act[s]==4)&&futile(s,act[s])){const std::int64_t* E=ew();std::int64_t w[32],tot=0;
        for(int a=0;a<p.nact;++a){w[a]=(a==act[s]||(all&&futile(s,a)))?0:E[(int)l[a]+128];tot+=w[a];}
        if(tot>0){std::uint64_t u=mix(mix(p.seed^0x9a7eULL)+((std::uint64_t)t<<24)+ag[s].id)%(std::uint64_t)tot;for(int a=0;a<p.nact;++a){if(u<(std::uint64_t)w[a]){act[s]=a;break;}u-=(std::uint64_t)w[a];}}}}
    if(p.kinds>0&&act[s]==4&&(((kindoracle|kindmemo|kindmemol)>>k)&1u)){const int c0=ag[s].y*p.L+ag[s].x;  // analysis: value of information
      if(res[c0]>0){if((kindoracle>>k)&1u){if(ktox(fkind[c0],p.kind_era>0?t/p.kind_era:0))act[s]=1;}
        else if(kmrow(s)[fkind[c0]]==2&&mix(mix(p.seed^0x5e7eULL)+((std::uint64_t)t<<24)+ag[s].id)%16!=0)act[s]=1;}}}
  if(track&&stat.size()<(std::size_t)p.K*32)stat.assign((std::size_t)p.K*32,0);
  if(probe){const int n=p.K*p.S;pact.assign(n,-1);peff.assign(n,0);pdie.assign(n,0);for(int s:order)pact[s]=(std::int16_t)act[s];}
  if(p.farms>0&&p.land&&!lown.empty()&&t%std::max(1,p.farm_every)==0)homestead();
  if(track&&p.matter&&p.irr>0&&ilin.size()!=(std::size_t)N){ilin.assign(N,-1);if(mfd.size()!=(std::size_t)N)mfd.assign(N,-1);}
  if(track)for(int s:order){const int k=ag[s].lineage;++stat[(std::size_t)k*32+act[s]];++stat[(std::size_t)k*32+22];if(ag[s].sig>0)++stat[(std::size_t)k*32+21];
    if(!tkx.empty()&&ag[s].tka>0){long* x=&tkx[((std::size_t)k*16+ag[s].tka)*24];if(act[s]>=0&&act[s]<8)++x[act[s]];++x[8];if(futile(s,act[s])){++x[19];if(act[s]==4)++x[20];}}  // AR10-x3 (x6: futile actions 19, futile eats 20)
    if(!lown.empty()){const int c=ag[s].y*p.L+ag[s].x;if(lown[c]==k&&irl[c]>0)++stat[(std::size_t)k*32+29];}}
  std::vector<std::pair<int,int>> neat;  // W3.3: (node cell, eater slot) this tick
  auto giv=[&](Agent& a,int s,int fc){const int q=occ[fc];  // IN1: energy to the kin agent in front
    if(q>=0&&ag[q].alive&&ag[q].lineage==a.lineage&&!((nogive>>a.lineage)&1u)){const int amt=std::min(p.give_amt,std::max(0,a.energy-1));a.energy-=amt;
      ag[q].energy=std::min(p.ecap,ag[q].energy+amt);if(probe)peff[s]=(std::int16_t)amt;if(track)stat[(std::size_t)a.lineage*32+30]+=amt;}};
  for(int s:order){Agent& a=ag[s];if(!a.alive)continue;const int c=a.y*p.L+a.x;
    const int fc=((a.y+FY[a.dir]+p.L)%p.L)*p.L+(a.x+FX[a.dir]+p.L)%p.L;
    switch(act[s]){
      case 1:if(occ[fc]<0&&!is_art(fc)&&(!p.matter||!mat[fc]||(p.pass&&mat[fc]==1))){occ[c]=-1;a.x=fc%p.L;a.y=fc/p.L;occ[fc]=s;if(probe)peff[s]=1;}a.energy-=p.move;break;
      case 2:a.dir=(a.dir+3)&3;a.energy-=p.turn;if(probe)peff[s]=1;break;
      case 3:a.dir=(a.dir+1)&3;a.energy-=p.turn;if(probe)peff[s]=1;break;
      case 4:{if(p.nodes>0&&p.matter&&mat[fc]==3)neat.push_back({fc,s});
        const bool fen=p.land&&!lown.empty()&&lown[c]>=0&&lown[c]!=a.lineage&&irl[c]>0;  // W4d: another lineage's land
        int take=fen?0:std::min<int>(res[c],p.bite);res[c]-=(std::uint8_t)take;
        if(track&&p.matter){const std::size_t k=(std::size_t)a.lineage;stat[k*32+28]+=take;
          if(!ilin.empty()&&irl[c]>0){const int L=ilin[c];if(L==a.lineage)stat[k*32+24]+=take;else if(L>=0)stat[(std::size_t)L*32+25]+=take;else stat[k*32+26]+=take;}}
        if(p.pass&&p.matter&&take<p.bite&&mat[c]==1&&(p.graze?(!p.own||mlin[c]<0||mlin[c]==a.lineage):(p.own&&mlin[c]==a.lineage))){const int t2=std::min<int>(p.bite-take,mst[c]);mst[c]=(std::int16_t)(mst[c]-t2);take+=t2;}  // underfoot
        if(p.matter&&take<p.bite&&mat[fc]==1&&(p.graze?(!p.own||mlin[fc]<0||mlin[fc]==a.lineage):(p.own&&mlin[fc]==a.lineage))){const int t2=std::min<int>(p.bite-take,mst[fc]);mst[fc]=(std::int16_t)(mst[fc]-t2);take+=t2;}  // granary or grazing
        int gain=take;if(p.kinds>0&&take>0){const bool tx=ktox(fkind[c],p.kind_era>0?t/p.kind_era:0);if(tx)gain=-p.kind_tox*take;  // LL1c
          if(track){if(kstat.size()!=(std::size_t)p.K*3)kstat.assign((std::size_t)p.K*3,0);const std::size_t k=(std::size_t)a.lineage*3;++kstat[k+(tx?1:0)];if(tx)kstat[k+2]+=p.kind_tox*take;
            if(kage.size()!=(std::size_t)p.K*12)kage.assign((std::size_t)p.K*12,0);const long era=p.kind_era>0?t/p.kind_era:0,born=(long)t-a.age;
            const int bin=p.kind_era>0&&born<era*(long)p.kind_era?5:std::min(4,a.age/100);++kage[(std::size_t)a.lineage*12+2*bin+(tx?1:0)];}
          if(((kindmemo|kindmemol)>>a.lineage)&1u)kmrow(s)[fkind[c]]=(std::int8_t)(tx?2:1);}
        a.energy=std::min(p.ecap,a.energy+gain);if(probe)peff[s]=(std::int16_t)take;break;}
      case 5:if(a.energy>=p.repro_min&&occ[fc]<0&&!is_art(fc)&&(!p.matter||!mat[fc]||(p.pass&&mat[fc]==1))){const int k=a.lineage;int j=-1;
          for(int q=0;q<p.S;++q)if(!ag[(std::size_t)k*p.S+q].alive){j=q;break;}
          if(j>=0){const int cs=k*p.S+j;Agent& b=ag[cs];b=Agent{};b.x=fc%p.L;b.y=fc/p.L;b.dir=a.dir;b.energy=p.repro_give;b.lineage=k;b.alive=true;b.id=next_id++;
            occ[fc]=cs;a.energy-=p.repro_give+p.repro_cost;born.push_back(cs);parents.push_back(s);if(track)++stat[(std::size_t)k*32+17];if(probe)peff[s]=1;}}
        break;
      case 6:{const int q=occ[fc];a.energy-=p.atk_cost;
        if(q>=0&&ag[q].alive){Agent& v=ag[q];const int take=std::min(v.energy,p.atk_take);v.energy-=take;a.energy=std::min(p.ecap,a.energy+take);if(probe)peff[s]=(std::int16_t)take;
          if(v.energy<=0){v.alive=false;occ[fc]=-1;if(probe)pdie[q]=3;if(track){++stat[(std::size_t)a.lineage*32+16];++stat[(std::size_t)v.lineage*32+20];}if(!tkx.empty()&&v.tka>0){long* x=&tkx[((std::size_t)v.lineage*16+v.tka)*24];++x[11];x[12]+=v.age;}}}
        break;}
      case 7:if(p.matter){if(mat[fc]==1){tape[(std::size_t)fc*16+a.wpos]=kCode[code[s]];a.wpos=(a.wpos+1)&15;if(probe)peff[s]=1;}a.energy-=p.wr_cost;}  // write
        else if(p.give)giv(a,s,fc);break;  // IN1 without matter: give
      case 10:if(p.give&&p.matter)giv(a,s,fc);break;  // IN1 with matter: give
      case 8:if(p.matter){if(mat[fc]==0&&occ[fc]<0){make_machine(fc,a.dir,a.lineage);a.wpos=0;a.energy-=p.mk_cost;if(probe)peff[s]=1;}  // make or unmake
          else if(mat[fc]==1){if(!p.own||mlin[fc]<0||mlin[fc]==a.lineage){a.energy=std::min(p.ecap,a.energy+mst[fc]);kill_machine(fc);a.energy-=p.move;if(probe)peff[s]=2;}
            else{kill_machine(fc);a.energy-=2*p.mk_cost;if(probe)peff[s]=3;}}}  // W3.2: someone else's machine can only be destroyed
        break;
      case 9:if(p.matter&&mat[fc]==1&&!(nofeed>>a.lineage&1u)){const int amt=std::min(p.feed_amt,std::max(0,a.energy-1));a.energy-=amt;mst[fc]=(std::int16_t)std::min(1000,mst[fc]+amt);if(p.claim&&mlin[fc]<0)mlin[fc]=(std::int8_t)a.lineage;
        if(amt>0){if(!mfd.empty())mfd[fc]=(std::int8_t)a.lineage;if(track)stat[(std::size_t)a.lineage*32+27]+=amt;}if(probe)peff[s]=(std::int16_t)amt;}break;  // feed (claim: a wild machine becomes the feeder's)
      default:break;}
  }
  if(!neat.empty()){std::sort(neat.begin(),neat.end());  // joint harvests: at least two eaters on a ripe node in the same tick
    for(std::size_t i=0;i<neat.size();){std::size_t j=i;while(j<neat.size()&&neat[j].first==neat[i].first)++j;const int nc=neat[i].first;
      if(j-i>=2&&ripe(nc)){for(std::size_t k=i;k<j;++k){Agent& e=ag[neat[k].second];if(e.alive)e.energy=std::min(p.ecap,e.energy+p.node_pay);}
        ncyc[nc]=(std::int32_t)((t+nph[nc])/std::max(1,p.node_per));if(track)stat[(std::size_t)ag[neat[i].second].lineage*32+23]+=(long)(j-i);}
      i=j;}}
  if(p.art>0){const long er=p.art_era>0?t/p.art_era:0,era=er+p.art_e0;if(p.art_era>0&&t%p.art_era==0)std::fill(aprog.begin(),aprog.end(),0);  // AR1: a new law resets the locks
    if(track&&astat.size()!=(std::size_t)p.K*4)astat.assign((std::size_t)p.K*4,0);std::vector<char> heard(N,0);
    if(artoracle)for(int s:order){Agent& a=ag[s];if(!a.alive||!((artoracle>>a.lineage)&1u))continue;  // analysis: the value of knowing the law
      const int fc=((a.y+FY[a.dir]+p.L)%p.L)*p.L+(a.x+FX[a.dir]+p.L)%p.L;if(!is_art(fc)||arest[fc]>0)continue;int key[3],k=1;art_key(aglyph[fc],era,key,k);a.sig=key[aprog[fc]];}
    const std::uint32_t amask=artguess|artmemo|artmemol;const int G3=3*p.art_glyphs;
    auto mrow=[&](int s)->std::int8_t*{const Agent& a=ag[s];if((artmemol>>a.lineage)&1u){if(amem.size()<(std::size_t)(p.K*p.S+p.K)*G3*2){amem.assign((std::size_t)(p.K*p.S+p.K)*G3*2,0);amid.assign((std::size_t)p.K*p.S,0);}
        return &amem[((std::size_t)p.K*p.S+a.lineage)*G3*2];}
      if(amem.size()<(std::size_t)(p.K*p.S+p.K)*G3*2){amem.assign((std::size_t)(p.K*p.S+p.K)*G3*2,0);amid.assign((std::size_t)p.K*p.S,0);}
      std::int8_t* m=&amem[(std::size_t)s*G3*2];if(amid[s]!=a.id){std::fill(m,m+G3*2,0);amid[s]=a.id;}return m;};  // a newborn starts empty
    if(amask)for(int s:order){Agent& a=ag[s];if(!a.alive||!((amask>>a.lineage)&1u))continue;
      const int fc=((a.y+FY[a.dir]+p.L)%p.L)*p.L+(a.x+FX[a.dir]+p.L)%p.L;if(!is_art(fc)||arest[fc]>0)continue;
      const std::uint64_t rb=mix(mix(p.seed^0xa11eULL)+((std::uint64_t)t<<24)+a.id);if((artguess>>a.lineage)&1u){a.sig=1+(int)(rb%3);continue;}
      std::int8_t* m=mrow(s)+2*(3*aglyph[fc]+aprog[fc]);if(m[0]){a.sig=m[0];continue;}
      int un[3],nu=0;for(int x=1;x<=3;++x)if(!((m[1]>>x)&1))un[nu++]=x;if(!nu){m[1]=0;un[0]=1;un[1]=2;un[2]=3;nu=3;}a.sig=un[rb%nu];}
    for(int s:order){Agent& a=ag[s];if(!a.alive||a.sig<=0)continue;const int fc=((a.y+FY[a.dir]+p.L)%p.L)*p.L+(a.x+FX[a.dir]+p.L)%p.L;
      if(!is_art(fc)||arest[fc]>0||heard[fc])continue;heard[fc]=1;if((artmute>>a.lineage)&1u)continue;
      if(((artmemo|artmemol)>>a.lineage)&1u){int key[3],k=1;art_key(aglyph[fc],era,key,k);std::int8_t* m=mrow(s)+2*(3*aglyph[fc]+aprog[fc]);  // the memory learns the outcome
        if(a.sig==key[aprog[fc]])m[0]=(std::int8_t)a.sig;else{if(m[0]==a.sig)m[1]=0;m[0]=0;m[1]|=(std::int8_t)(1<<a.sig);}}
      int key[3],k=1;art_key(aglyph[fc],era,key,k);const std::size_t ls=(std::size_t)a.lineage*4;if(track)++astat[ls];long* tx=!tkx.empty()&&a.tka>0?&tkx[((std::size_t)a.lineage*16+a.tka)*24]:nullptr;if(tx)++tx[a.age<100?13:15];
      std::size_t lb=0;if(track){if(aage.size()!=(std::size_t)p.K*18)aage.assign((std::size_t)p.K*18,0);const long born=(long)t-a.age;
        const int bin=p.art_era>0&&born<er*(long)p.art_era?5:std::min(4,a.age/100);lb=(std::size_t)a.lineage*18+3*bin;++aage[lb];}
      std::size_t lp=0;const bool ph=track&&art_ph!=0;if(ph){if(aph.size()!=(std::size_t)p.K*96)aph.assign((std::size_t)p.K*96,0);const long te=art_ph>0&&p.art_era>0?(long)t-er*(long)p.art_era:(long)t;
        lp=(std::size_t)a.lineage*96+6*std::min(15L,te/std::abs(art_ph))+2*(a.age<100?0:a.age<400?1:2);++aph[lp];}
      if(a.sig==key[aprog[fc]]){if(++aprog[fc]>=k){a.energy=std::min(p.ecap,a.energy+p.art_pay);aprog[fc]=0;arest[fc]=(std::int16_t)p.art_rest;if(track){++astat[ls+1];astat[ls+3]+=p.art_pay;++aage[lb+1];}if(tx)++tx[a.age<100?14:16];if(ph)++aph[lp+1];}}
      else{aprog[fc]=0;arest[fc]=(std::int16_t)p.art_lock;if(track){++astat[ls+2];++aage[lb+2];}if(tx)++tx[a.age<100?17:18];}}
    for(auto& r:arest)if(r>0)--r;}
  for(int s=0;s<p.K*p.S;++s){Agent& a=ag[s];if(!a.alive)continue;a.energy-=p.base+(a.sig>0?p.sig_cost:0);++a.age;
    if(a.energy<=0||a.age>p.max_age){a.alive=false;occ[a.y*p.L+a.x]=-1;if(track)++stat[(std::size_t)a.lineage*32+(a.energy<=0?18:19)];if(!tkx.empty()&&a.tka>0){long* x=&tkx[((std::size_t)a.lineage*16+a.tka)*24];++x[a.energy<=0?9:10];x[12]+=a.age;}if(probe)pdie[s]=a.energy<=0?1:2;}}
  if(p.matter)run_machines();
  if(p.matter&&p.irr>0&&t%std::max(1,p.irr_decay)==std::max(1,p.irr_decay)-1)for(int c=0;c<N;++c)if(irl[c]&&!--irl[c]&&!lown.empty())lown[c]=-1;  // irrigation decays; land lapses at 0
  if(p.matter&&p.wall_decay>0)for(int c=0;c<N;++c)if(mat[c]==2&&(int)(mix(mix(p.seed^0xe40dULL)+((std::uint64_t)t<<24)+c)&0xffff)<p.wall_decay)mat[c]=0;  // erosion
  if(p.matter&&p.spawn>0){const long r=(long)p.spawn*N/1024;const std::uint64_t h=mix(mix(p.seed^0x5badULL)+(std::uint64_t)t);  // spontaneous generation
    const int n=(int)(r/1000)+((long)(h%1000)<r%1000?1:0);if(n>0)seed_programs(n,(std::uint64_t)t*16+7,50,0.7);}
  if(p.season>0){int w[64];for(int i=0;i<p.patches&&i<64;++i)w[i]=prod((int)((t+ph[i])%per),per);  // seasonal capacity, rot above it
    for(int c=0;c<N;++c){if(p.matter&&mat[c]>=2)continue;int cp=0;for(int i=0;i<p.patches&&i<64;++i)cp+=fp[(std::size_t)i*N+c]*w[i];cp=std::min(255,cp>>8);if(p.irr>0&&p.matter)cp=std::min(255,cp+irl[c]);
      if(res[c]>cp){res[c]=(std::uint8_t)std::max(cp,(int)res[c]-p.rot);continue;}
      if(p.regrow>0&&res[c]<cp){int a=racc[c]+cp*p.regrow;int r=res[c];while(a>=4096&&r<cp){++r;a-=4096;}racc[c]=(std::uint16_t)std::min(a,4095);res[c]=(std::uint8_t)r;}}}
  else if(p.regrow>0)for(int c=0;c<N;++c){const int fc2=p.irr>0&&p.matter?std::min(255,fert[c]+irl[c]):fert[c];if(res[c]<fc2&&!(p.matter&&mat[c]>=2)){int a=racc[c]+fc2*p.regrow;int r=res[c];while(a>=4096&&r<fc2){++r;a-=4096;}
      racc[c]=(std::uint16_t)std::min(a,4095);res[c]=(std::uint8_t)r;}}  // rate (fert+irrigation)*regrow/4096 per tick
  ++t;
}

bool World::futile(int s,int a) const{const Agent& g=ag[s];const int L=p.L,c=g.y*L+g.x,fc=((g.y+FY[g.dir]+L)%L)*L+(g.x+FX[g.dir]+L)%L;
  const bool fb=occ[fc]>=0||is_art(fc)||(p.matter&&mat[fc]&&!(p.pass&&mat[fc]==1));  // front blocked (moves, births)
  auto gr=[&](int x){return p.matter&&mat[x]==1&&mst[x]>0&&(p.graze?(!p.own||mlin[x]<0||mlin[x]==g.lineage):(p.own&&mlin[x]==g.lineage));};
  switch(a){
    case 1:return fb;
    case 4:{const bool fen=p.land&&!lown.empty()&&lown[c]>=0&&lown[c]!=g.lineage&&irl[c]>0;
      return (fen||res[c]==0)&&!(p.pass&&gr(c))&&!gr(fc)&&!(p.nodes>0&&p.matter&&mat[fc]==3);}
    case 5:{if(g.energy<p.repro_min||fb)return true;for(int q=0;q<p.S;++q)if(!ag[(std::size_t)g.lineage*p.S+q].alive)return false;return true;}
    case 6:return occ[fc]<0;
    case 7:if(!p.matter)return !(p.give&&occ[fc]>=0&&ag[occ[fc]].lineage==g.lineage&&g.energy>1&&!((nogive>>g.lineage)&1u));return mat[fc]!=1;
    case 10:return !(p.give&&p.matter&&occ[fc]>=0&&ag[occ[fc]].lineage==g.lineage&&g.energy>1&&!((nogive>>g.lineage)&1u));
    case 8:return !p.matter||!((mat[fc]==0&&occ[fc]<0)||mat[fc]==1);
    case 9:return !p.matter||mat[fc]!=1||g.energy<=1||((nofeed>>g.lineage)&1u);
    default:return false;}}
bool World::ripe(int c) const{if(p.nodes<=0||mat[c]!=3)return false;const long per=std::max(1,p.node_per),cyc=(t+nph[c])/per;
  return (t+nph[c])%per<p.node_ripe&&ncyc[c]!=(std::int32_t)cyc;}
int World::front_of(int c,int dir) const{const int L=p.L,x=c%L,y=c/L;return ((y+FY[dir]+L)%L)*L+(x+FX[dir]+L)%L;}
void World::make_machine(int c,int dir,int lin){mat[c]=1;std::fill(tape.begin()+(std::size_t)c*16,tape.begin()+(std::size_t)c*16+16,0);
  mip[c]=mh0[c]=mh1[c]=0;mdir[c]=(std::uint8_t)dir;mst[c]=0;mhalt[c]=0;mlin[c]=(std::int8_t)lin;mbt[c]=t;std::fill(mfx.begin()+(std::size_t)c*4,mfx.begin()+(std::size_t)c*4+4,0);if(!mfd.empty())mfd[c]=-1;if(!hfm.empty())hfm[c]=0;}
int World::home_cell(int k,int i) const{const int L=p.L;const std::uint64_t h=mix(mix(p.seed^0x40e5ULL)+(std::uint64_t)k);
  const int cx=(int)(h%(std::uint64_t)L),cy=(int)((h>>20)%(std::uint64_t)L);return ((cy+i/3)%L)*L+(cx+i%3)%L;}
void World::homestead(){const bool full=p.farm_reset||t==0;
  for(int k=0;k<p.K;++k){if(count(k)==0)continue;
    for(int i=0;i<p.farms;++i){const int c=home_cell(k,i);if(mat[c]>=2)continue;  // walls and nodes stay
      if(!full){if(!(mat[c]==1&&mlin[c]==k&&!hfm.empty()&&hfm[c])){make_machine(c,0,k);for(int j=0;j<16;++j)tape[(std::size_t)c*16+j]=(std::uint8_t)',';
        mfd[c]=(std::int8_t)k;if(!hfm.empty())hfm[c]=1;}continue;}  // W4f: rebuild a destroyed farm, empty; land untouched
      if(mat[c]==1&&mlin[c]==k)mst[c]=(std::int16_t)std::max<int>(mst[c],p.farm_store);
      else{make_machine(c,0,k);for(int j=0;j<16;++j)tape[(std::size_t)c*16+j]=(std::uint8_t)',';mst[c]=(std::int16_t)p.farm_store;}
      mfd[c]=(std::int8_t)k;lown[c]=(std::int8_t)k;irl[c]=255;if(!hfm.empty())hfm[c]=1;}}}
void World::kill_machine(int c){mat[c]=0;mst[c]=0;mhalt[c]=0;mlin[c]=-1;std::fill(tape.begin()+(std::size_t)c*16,tape.begin()+(std::size_t)c*16+16,0);if(!mfd.empty())mfd[c]=-1;if(!hfm.empty())hfm[c]=0;}
// Machines run in a rotated cell order (deterministic per tick); a machine made this tick starts next tick.
void World::run_machines(){
  const int N=p.L*p.L;const int st=(int)(mix(mix(p.seed^0x3ac4ULL)+(std::uint64_t)t)%(std::uint64_t)N);
  for(int q=0;q<N;++q){const int c=(st+q)%N;if(mat[c]!=1||mbt[c]==t)continue;
    if(mst[c]<=0){if(++mhalt[c]>p.m_decay&&!(p.farms&&!p.farm_reset&&!hfm.empty()&&hfm[c]))kill_machine(c);continue;}
    mhalt[c]=0;if(!(p.farm_free&&!hfm.empty()&&hfm[c])&&(p.m_cost<=1||(t-mbt[c])%p.m_cost==0))--mst[c];std::uint8_t* tp=&tape[(std::size_t)c*16];int ip=mip[c],h0=mh0[c],h1=mh1[c];std::int32_t* fx=&mfx[(std::size_t)c*4];
    for(int n=0;n<p.m_steps;++n){
      switch(tp[ip]){
        case '<':h0=(h0+15)&15;break;case '>':h0=(h0+1)&15;break;case '{':h1=(h1+15)&15;break;case '}':h1=(h1+1)&15;break;
        case '+':++tp[h0];break;case '-':--tp[h0];break;case '.':tp[h1]=tp[h0];break;case ',':if(p.irr>0){if((p.irr_full?irl[c]+p.irr<=255:irl[c]<255)&&mst[c]>=1){irl[c]=(std::uint8_t)std::min(255,irl[c]+p.irr);--mst[c];if(!ilin.empty())ilin[c]=mfd[c];if(!lown.empty())lown[c]=mfd[c];}}else tp[h0]=tp[h1];break;
        case '[':if(tp[h0]==0){int d=1,j=ip;for(int k=0;k<16&&d>0;++k){j=(j+1)&15;if(tp[j]=='[')++d;else if(tp[j]==']')--d;}if(d==0)ip=j;}break;
        case ']':if(tp[h0]!=0){int d=1,j=ip;for(int k=0;k<16&&d>0;++k){j=(j+15)&15;if(tp[j]==']')++d;else if(tp[j]=='[')--d;}if(d==0)ip=j;}break;
        case 'E':{const int take=std::min<int>({(int)res[c],8,1000-mst[c]});res[c]=(std::uint8_t)(res[c]-take);mst[c]=(std::int16_t)(mst[c]+take);fx[0]+=take;break;}
        case 'D':{const int f=front_of(c,mdir[c]);if(mat[f]<2){const int r=std::min(255,(int)res[f]+std::min<int>(8,mst[c]));const int mv=r-res[f];
            res[f]=(std::uint8_t)r;mst[c]=(std::int16_t)(mst[c]-mv);fx[1]+=mv;}break;}
        case 'S':tp[h0]=res[front_of(c,mdir[c])];break;
        case 'C':{const int f=front_of(c,mdir[c]);if(mat[f]==0&&occ[f]<0&&mst[c]>=p.rep_cost+p.m_give){mst[c]=(std::int16_t)(mst[c]-p.rep_cost-p.m_give);
            make_machine(f,mdir[c],p.own==2?-1:mlin[c]);mst[f]=(std::int16_t)p.m_give;std::copy(tp,tp+16,tape.begin()+(std::size_t)f*16);++fx[2];
            if(p.mut>0)for(int j=0;j<16;++j){const std::uint64_t h=mix(mix(p.seed^0xbad5ULL)+((std::uint64_t)t<<24)+((std::uint64_t)c<<5)+j);  // imperfect copy
              if((int)(h&0xffff)<p.mut)tape[(std::size_t)f*16+j]=kCode[(h>>16)&15];}}
          break;}
        case 'W':{const int f=front_of(c,mdir[c]);if(mst[c]>=p.wall_cost&&occ[f]<0&&mat[f]!=1){mst[c]=(std::int16_t)(mst[c]-p.wall_cost);
            if(mat[f]==0){mat[f]=2;res[f]=0;}else mat[f]=0;++fx[3];}break;}
        case 'R':mdir[c]=(std::uint8_t)((mdir[c]+tp[h1])&3);break;
        default:break;}
      ip=(ip+1)&15;}
    mip[c]=(std::uint8_t)ip;mh0[c]=(std::uint8_t)h0;mh1[c]=(std::uint8_t)h1;}
}
int World::seed_programs(int n,std::uint64_t salt,int store,double cont){
  if(!p.matter)return 0;const int N=p.L*p.L;int placed=0;const std::uint64_t ct=(std::uint64_t)std::llround(std::clamp(cont,0.0,1.0)*65536);
  for(std::uint64_t i=0;placed<n&&i<(std::uint64_t)64*N;++i){const std::uint64_t h=mix(mix(p.seed^0x9a11ULL)+(salt<<20)+i);const int c=(int)(h%N);
    if(occ[c]>=0||mat[c])continue;
    make_machine(c,(int)((h>>32)&3),-1);mbt[c]=-1;mst[c]=(std::int16_t)std::min(1000,store);
    std::uint64_t g=mix(h^0x5eedULL);int len=1;while(len<16&&(g&0xffff)<ct){++len;g=mix(g);}
    std::uint64_t b=mix(h^0xb17eULL);for(int j=0;j<len;++j){tape[(std::size_t)c*16+j]=kCode[(b>>(4*j))&15];}
    ++placed;}
  return placed;
}
int World::swap_programs(std::uint64_t salt,int store,double cont){
  if(!p.matter)return 0;int n=0;for(int c=0;c<p.L*p.L;++c)if(mat[c]==1&&mlin[c]<0){kill_machine(c);++n;}
  return seed_programs(n,salt,store,cont);
}
int World::catastrophe(std::uint64_t salt,double keep){
  const int L=p.L;const int side=std::max(1,std::min(L,(int)std::lround(L*std::sqrt(std::clamp(keep,0.0,1.0)))));
  const std::uint64_t h=mix(mix(p.seed^0xca7aULL)+salt);const int x0=(int)(h%L),y0=(int)((h>>20)%L);int n=0;
  for(std::size_t s=0;s<ag.size();++s){Agent& a=ag[s];if(!a.alive)continue;const int dx=((a.x-x0)%L+L)%L,dy=((a.y-y0)%L+L)%L;
    if(dx<side&&dy<side)continue;a.alive=false;occ[a.y*L+a.x]=-1;++n;}
  return n;
}
int World::wipe(int k){int n=0;if(!p.matter)return 0;for(int c=0;c<p.L*p.L;++c)if(mat[c]==1&&mlin[c]==k){kill_machine(c);++n;}return n;}
void World::census(int min_age,int& machines,int& walls,int& tapes,int& classes) const{
  machines=walls=tapes=classes=0;if(!p.matter)return;std::vector<std::uint64_t> th;bool cls[16]={false};
  for(int c=0;c<p.L*p.L;++c){if(mat[c]==2){++walls;continue;}if(mat[c]!=1)continue;++machines;if(t-mbt[c]<min_age)continue;
    std::uint64_t h=1469598103934665603ULL;for(int j=0;j<16;++j)h=(h^tape[(std::size_t)c*16+j])*1099511628211ULL;th.push_back(h);
    const std::int32_t* fx=&mfx[(std::size_t)c*4];cls[(fx[0]>0)|((fx[1]>0)<<1)|((fx[2]>0)<<2)|((fx[3]>0)<<3)]=true;}
  std::sort(th.begin(),th.end());tapes=(int)(std::unique(th.begin(),th.end())-th.begin());for(bool b:cls)classes+=b;
}

long World::biomass(int k) const{long b=0;for(int s=0;s<p.S;++s){const Agent& a=ag[(std::size_t)k*p.S+s];if(a.alive)b+=a.energy;}return b;}
int World::count(int k) const{int n=0;for(int s=0;s<p.S;++s)n+=ag[(std::size_t)k*p.S+s].alive;return n;}
long World::resources() const{long r=0;for(auto x:res)r+=x;return r;}
namespace {
void wr(std::FILE* f,std::int64_t x){std::fwrite(&x,8,1,f);}
bool rd(std::FILE* f,std::int64_t& x){return std::fread(&x,8,1,f)==1;}
constexpr std::int64_t kExt=0x5458453257LL;  // "W2EXT": marks the W2a extension of a world record
constexpr std::int64_t kExt3=0x5458453357LL;  // "W3EXT": marks the W3 matter block
constexpr std::int64_t kExt31=0x3133584533LL;  // W3 matter block with the W3.1 substrate settings
constexpr std::int64_t kExt4=0x3245564157LL;   // wave-2 flags (kin_sig, lamarck)
constexpr std::int64_t kExt5=0x3545564157LL;   // machine economy (m_cost, m_give)
constexpr std::int64_t kExt6=0x3645564157LL;   // machine economy with grazing (m_cost, m_give, graze)
constexpr std::int64_t kExt7=0x3745564157LL;   // machine economy with grazing and passable machines (+ pass)
constexpr std::int64_t kExt8=0x3845564157LL;   // W4a irrigation (irr, per-cell levels)
constexpr std::int64_t kExt9=0x3945564157LL;   // W4b claim
constexpr std::int64_t kExt10=0x4145564157LL;  // W4d land (land, per-cell owners, last feeders)
constexpr std::int64_t kExt11=0x4245564157LL;  // W4e homesteads (farms, farm_store, farm_every, farm_free, irr_full, hfm)
constexpr std::int64_t kExt12=0x4345564157LL;  // W4f homesteads (kExt11 + farm_reset)
constexpr std::int64_t kExt13=0x4445564157LL;  // W4g homesteads (kExt12 + home_cue)
constexpr std::int64_t kExt14=0x4545564157LL;  // IN1 give (give, give_amt)
constexpr std::int64_t kExt15=0x4645564157LL;  // AR1 artifacts (params, glyphs, locks, rest)
constexpr std::int64_t kExt16=0x4745564157LL;  // art_code; LL1c food kinds (params, kind map)
constexpr std::int64_t kExt17=0x4845564157LL;  // AR5 art_kmax
constexpr std::int64_t kExt18=0x4945564157LL;  // AR6 art_kfix
constexpr std::int64_t kExt19=0x4a45564157LL;  // W4h farm_code
template<class T> void wv(std::FILE* f,const std::vector<T>& v){wr(f,(std::int64_t)v.size());if(!v.empty())std::fwrite(v.data(),sizeof(T),v.size(),f);}
template<class T> bool rv(std::FILE* f,std::vector<T>& v){std::int64_t n=0;if(!rd(f,n)||n<0||n>(1<<26))return false;v.resize((std::size_t)n);
  return n==0||std::fread(v.data(),sizeof(T),(std::size_t)n,f)==(std::size_t)n;}
}  // namespace

void World::save(std::FILE* f) const{
  const std::int64_t q[]={p.L,p.S,p.K,p.patches,p.e0,p.ecap,p.base,p.move,p.turn,p.bite,p.repro_min,p.repro_give,p.repro_cost,p.max_age,p.regrow,
    p.stoch,p.nact,p.atk_cost,p.atk_take,(std::int64_t)p.seed,t,(std::int64_t)next_id};
  for(auto x:q){wr(f,x);}
  if(ext()){wr(f,kExt);const std::int64_t e[]={p.season,p.view,p.signals,p.rot,p.sig_cost,per};for(auto x:e){wr(f,x);}wv(f,ph);wv(f,fp);}
  if(p.matter){wr(f,(p.spawn||p.mut||p.own||p.nodes)?kExt31:kExt3);const std::int64_t e[]={p.matter,p.m_steps,p.m_decay,p.mk_cost,p.wr_cost,p.feed_amt,p.rep_cost,p.wall_cost};for(auto x:e){wr(f,x);}
    if(p.spawn||p.mut||p.own||p.nodes){wr(f,p.spawn);wr(f,p.mut);wr(f,p.own);wr(f,p.nodes);wr(f,p.node_pay);wr(f,p.node_per);wr(f,p.node_ripe);wv(f,nph);wv(f,ncyc);}
    wv(f,mat);wv(f,tape);wv(f,mip);wv(f,mh0);wv(f,mh1);wv(f,mdir);wv(f,mst);wv(f,mhalt);wv(f,mlin);wv(f,mbt);wv(f,mfx);}
  if(p.kin_sig||p.lamarck||p.wall_decay){wr(f,kExt4);wr(f,p.kin_sig);wr(f,p.lamarck);wr(f,p.wall_decay);}
  if(p.pass){wr(f,kExt7);wr(f,p.m_cost);wr(f,p.m_give);wr(f,p.graze);wr(f,p.pass);}
  else if(p.m_cost!=1||p.m_give||p.graze){wr(f,kExt6);wr(f,p.m_cost);wr(f,p.m_give);wr(f,p.graze);}
  if(p.matter&&p.irr>0){wr(f,kExt8);wr(f,p.irr);wr(f,p.irr_decay);wv(f,irl);}
  if(p.matter&&p.claim){wr(f,kExt9);wr(f,p.claim);}
  if(p.matter&&p.land){wr(f,kExt10);wr(f,p.land);wv(f,lown);wv(f,mfd);}
  if(p.matter&&p.farms){wr(f,kExt13);wr(f,p.farms);wr(f,p.farm_store);wr(f,p.farm_every);wr(f,p.farm_free);wr(f,p.irr_full);wv(f,hfm);wr(f,p.farm_reset);wr(f,p.home_cue);}
  if(p.give){wr(f,kExt14);wr(f,p.give);wr(f,p.give_amt);}
  if(p.art>0){wr(f,kExt15);for(std::int64_t x:{p.art,p.art_glyphs,p.art_pay,p.art_rest,p.art_era,p.art_family,p.art_lock})wr(f,x);wv(f,aglyph);wv(f,aprog);wv(f,arest);}
  if(p.art_code||p.kinds>0){wr(f,kExt16);for(std::int64_t x:{p.art_code,p.kinds,p.kind_era,p.kind_tox,p.kind_bad})wr(f,x);wv(f,fkind);}
  if(p.art_kmax!=3){wr(f,kExt17);wr(f,(std::int64_t)p.art_kmax);}
  if(p.art_kfix){wr(f,kExt18);wr(f,(std::int64_t)p.art_kfix);}
  if(p.farm_code){wr(f,kExt19);wr(f,(std::int64_t)p.farm_code);}
  wv(f,res);wv(f,fert);wv(f,racc);wv(f,occ);wr(f,(std::int64_t)ag.size());
  for(auto& a:ag){const std::int64_t r[]={a.x,a.y,a.dir,a.energy,a.age,a.lineage,a.alive,(std::int64_t)a.id};for(auto x:r)wr(f,x);}
  if(ext())for(auto& a:ag){wr(f,a.sig);}
  if(p.matter)for(auto& a:ag){wr(f,a.wpos);}
}
bool World::load(std::FILE* f){
  std::int64_t q[22];for(auto& x:q)if(!rd(f,x))return false;
  int* ip[]={&p.L,&p.S,&p.K,&p.patches,&p.e0,&p.ecap,&p.base,&p.move,&p.turn,&p.bite,&p.repro_min,&p.repro_give,&p.repro_cost,&p.max_age,&p.regrow,
    &p.stoch,&p.nact,&p.atk_cost,&p.atk_take};
  for(int i=0;i<19;++i){*ip[i]=(int)q[i];}p.seed=(std::uint64_t)q[19];t=q[20];next_id=(std::uint64_t)q[21];
  p.season=0;p.view=2;p.signals=0;p.rot=1;p.sig_cost=0;per=0;ph.clear();fp.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt){std::int64_t e[6];for(auto& x:e)if(!rd(f,x))return false;p.season=(int)e[0];p.view=(int)e[1];p.signals=(int)e[2];p.rot=(int)e[3];p.sig_cost=(int)e[4];per=(int)e[5];
      if(!rv(f,ph)||!rv(f,fp))return false;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // W1 record: no extension
  p.matter=0;mat.clear();tape.clear();mip.clear();mh0.clear();mh1.clear();mdir.clear();mst.clear();mhalt.clear();mlin.clear();mbt.clear();mfx.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    p.spawn=0;p.mut=0;p.own=0;p.nodes=0;nph.clear();ncyc.clear();
    if(m==kExt3||m==kExt31){std::int64_t e[8];for(auto& x:e)if(!rd(f,x))return false;
      p.matter=(int)e[0];p.m_steps=(int)e[1];p.m_decay=(int)e[2];p.mk_cost=(int)e[3];p.wr_cost=(int)e[4];p.feed_amt=(int)e[5];p.rep_cost=(int)e[6];p.wall_cost=(int)e[7];
      if(m==kExt31){std::int64_t a=0,b=0,c=0,d=0,e2=0,g=0,h=0;if(!rd(f,a)||!rd(f,b)||!rd(f,c)||!rd(f,d)||!rd(f,e2)||!rd(f,g)||!rd(f,h))return false;
        p.spawn=(int)a;p.mut=(int)b;p.own=(int)c;p.nodes=(int)d;p.node_pay=(int)e2;p.node_per=(int)g;p.node_ripe=(int)h;if(!rv(f,nph)||!rv(f,ncyc))return false;}
      if(!rv(f,mat)||!rv(f,tape)||!rv(f,mip)||!rv(f,mh0)||!rv(f,mh1)||!rv(f,mdir)||!rv(f,mst)||!rv(f,mhalt)||!rv(f,mlin)||!rv(f,mbt)||!rv(f,mfx))return false;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no W3 block
  p.kin_sig=0;p.lamarck=0;p.wall_decay=0;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt4){std::int64_t a=0,b=0,c=0;if(!rd(f,a)||!rd(f,b)||!rd(f,c))return false;p.kin_sig=(int)a;p.lamarck=(int)b;p.wall_decay=(int)c;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no wave-2 block
  p.m_cost=1;p.m_give=0;p.graze=0;p.pass=0;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt5||m==kExt6||m==kExt7){std::int64_t a=0,b=0,g=0,ps=0;if(!rd(f,a)||!rd(f,b)||(m!=kExt5&&!rd(f,g))||(m==kExt7&&!rd(f,ps)))return false;p.m_cost=(int)a;p.m_give=(int)b;p.graze=(int)g;p.pass=(int)ps;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no machine-economy block
  p.irr=0;p.irr_decay=16;irl.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt8){std::int64_t a=0,b=0;if(!rd(f,a)||!rd(f,b)||!rv(f,irl))return false;p.irr=(int)a;p.irr_decay=(int)b;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no irrigation block
  p.claim=0;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt9){std::int64_t a=0;if(!rd(f,a))return false;p.claim=(int)a;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no claim block
  p.land=0;lown.clear();mfd.clear();ilin.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt10){std::int64_t a=0;if(!rd(f,a)||!rv(f,lown)||!rv(f,mfd))return false;p.land=(int)a;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no land block
  p.farms=0;p.farm_store=40;p.farm_every=600;p.farm_free=0;p.irr_full=0;p.farm_reset=1;p.home_cue=0;hfm.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt11||m==kExt12||m==kExt13){std::int64_t a=0,b=0,c=0,d=0,e=0,g=1,h=0;if(!rd(f,a)||!rd(f,b)||!rd(f,c)||!rd(f,d)||!rd(f,e)||!rv(f,hfm)||(m!=kExt11&&!rd(f,g))||(m==kExt13&&!rd(f,h)))return false;
      p.farms=(int)a;p.farm_store=(int)b;p.farm_every=(int)c;p.farm_free=(int)d;p.irr_full=(int)e;p.farm_reset=(int)g;p.home_cue=(int)h;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no homestead block
  p.give=0;p.give_amt=20;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt14){std::int64_t a=0,b=0;if(!rd(f,a)||!rd(f,b))return false;p.give=(int)a;p.give_amt=(int)b;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no give block
  p.art=0;p.art_glyphs=8;p.art_pay=60;p.art_rest=100;p.art_era=1000;p.art_family=0;p.art_lock=0;aglyph.clear();aprog.clear();arest.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt15){std::int64_t x[7];for(auto& y:x)if(!rd(f,y))return false;if(!rv(f,aglyph)||!rv(f,aprog)||!rv(f,arest))return false;
      p.art=(int)x[0];p.art_glyphs=(int)x[1];p.art_pay=(int)x[2];p.art_rest=(int)x[3];p.art_era=(int)x[4];p.art_family=(int)x[5];p.art_lock=(int)x[6];}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no artifact block
  p.art_code=0;p.kinds=0;p.kind_era=1000;p.kind_tox=1;p.kind_bad=0;fkind.clear();
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt16){std::int64_t x[5];for(auto& y:x)if(!rd(f,y))return false;if(!rv(f,fkind))return false;p.art_code=(int)x[0];p.kinds=(int)x[1];p.kind_era=(int)x[2];p.kind_tox=(int)x[3];p.kind_bad=(int)x[4];}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no art_code / kinds block
  p.art_kmax=3;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt17){std::int64_t x=3;if(!rd(f,x))return false;p.art_kmax=(int)x;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no AR5 block
  p.art_kfix=0;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt18){std::int64_t x=0;if(!rd(f,x))return false;p.art_kfix=(int)x;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no AR6 block
  p.farm_code=0;
  {std::int64_t m=0;const long pos=std::ftell(f);if(!rd(f,m))return false;
    if(m==kExt19){std::int64_t x=0;if(!rd(f,x))return false;p.farm_code=(int)x;}
    else if(std::fseek(f,pos,SEEK_SET)!=0)return false;}  // no W4h block
  if(!rv(f,res)||!rv(f,fert)||!rv(f,racc)||!rv(f,occ)){return false;}std::int64_t n=0;if(!rd(f,n)||n<0||n>(1<<24)){return false;}ag.assign((std::size_t)n,Agent{});
  for(auto& a:ag){std::int64_t r[8];for(auto& x:r)if(!rd(f,x))return false;
    a.x=(int)r[0];a.y=(int)r[1];a.dir=(int)r[2];a.energy=(int)r[3];a.age=(int)r[4];a.lineage=(int)r[5];a.alive=r[6]!=0;a.id=(std::uint64_t)r[7];a.sig=0;}
  if(ext())for(auto& a:ag){std::int64_t x=0;if(!rd(f,x))return false;a.sig=(int)x;}
  for(auto& a:ag)a.wpos=0;
  if(p.matter)for(auto& a:ag){std::int64_t x=0;if(!rd(f,x))return false;a.wpos=(int)x;}
  return (int)res.size()==p.L*p.L&&res.size()==fert.size()&&res.size()==racc.size()&&res.size()==occ.size()&&(int)ag.size()==p.K*p.S;
}

void World::move_slot(int from,int to){Agent& a=ag[from];if(!a.alive)return;ag[to]=a;ag[to].lineage=to/p.S;occ[a.y*p.L+a.x]=to;a=Agent{};}

}  // namespace oee::w
