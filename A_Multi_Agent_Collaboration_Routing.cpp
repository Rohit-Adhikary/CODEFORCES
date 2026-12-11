#include <bits/stdc++.h>
using namespace std;
using ll=long long;
#define pb push_back
#define BPC __builtin_popcount
#define BCZ __builtin_ctz
#define V vector
#define CN continue
#define RT return
#define ST static
#define CS const
#define db double
#define vi V<int>
#define EI else if
struct gI{ST CS int SZ=1<<20;char d4[SZ];int p=0,c_=0;inline int gc(){if(p>=c_){c_=fread(d4,1,SZ,stdin);p=0;if(!c_)RT EOF;}
RT(unsigned char)d4[p++];}
ll bq(){int c=gc();while(c!=EOF&&c<=' ')c=gc();ll x=0;while(c>='0'&&c<='9'){x=x*10+(c-'0');c=gc();}
RT x;}
ll d5(){int c=gc();while(c!=EOF&&c<=' ')c=gc();ll x=0;while(c>='0'&&c<='9'){x=x*10+(c-'0');c=gc();}
x*=1000;if(c=='.'){c=gc();ll m=100;while(c>='0'&&c<='9'){x+=(c-'0')*m;m/=10;c=gc();}
}
RT x;}
}
;struct du{uint64_t s;du(uint64_t hu=88172645463325252ULL):s(hu){}
inline uint64_t e9(){s^=s<<13;s^=s>>7;s^=s<<17;RT s;}
inline int aq(int n){RT(int)(((uint64_t)(uint32_t)(e9()>>32)*(uint32_t)n)>>32);}
inline int ac(int l,int r){RT l+aq(r-l+1);}
inline db ar(){RT(e9()>>11)*(1.0/9007199254740992.0);}
}
;CS int ai=505;int N,M;ll L0,B;ll gg[ai],O[ai],aB[ai],eL[ai];int D[ai][ai],F[ai][ai];uint32_t SR[ai][ai];int ba[ai][ai];db aW=1.0,cL=0.0,c7=50000.0;
int eM[ai],eN[ai];int Q[ai],I[ai];vi as[ai],a4[ai];bitset<ai>dR[ai],cH[ai];vi dL;ll C0=0,al=0;db cv=0.0,da=0.0,b8=0.0,aK=50000.0;chrono::steady_clock::time_point cM;
CS db ao=4.44;inline db ab(){RT chrono::duration<db>(chrono::steady_clock::now()-cM).count();}
struct aC{int H[ai];int aI[ai];ll aj[ai],am[ai];ll ag,av,Z;db aX;inline db Y(ll g,ll e,ll c)CS{ll qg=al+g;if(qg>0)RT log((db)qg)-(db)c*cv-2e-6*(db)e;
RT-1e9-(db)c*cv-2e-6*(db)e;}
void bF(){aj[0]=0;am[0]=0;ag=0;av=0;Z=C0;for(int k=1;k<=N;++k){int u=H[k];aI[u]=k;Z+=am[k-1]*aB[u];aj[k]=aj[k-1]+aB[u];am[k]=am[k-1]+O[u];
if(k>1){ag+=D[H[k-1]][u];av+=F[H[k-1]][u];}
}
aX=Y(ag,av,Z);}
void aG(int L,int R){for(int k=L;k<=R;++k){int u=H[k];aI[u]=k;aj[k]=aj[k-1]+aB[u];am[k]=am[k-1]+O[u];}
}
inline void cg(int p,int q,ll&dG,ll&dE,ll&aA)CS{int x=H[p],y=H[q];dG=0;dE=0;uint32_t ad=0,sb=0;if(q==p+1){if(p>1){int a_=H[p-1];ad+=SR[a_][y];
sb+=SR[a_][x];}
ad+=SR[y][x];sb+=SR[x][y];if(q<N){int J=H[q+1];ad+=SR[x][J];sb+=SR[y][J];}
dG=(ll)(ad>>12)-(ll)(sb>>12);dE=(ll)(ad&4095)-(ll)(sb&4095);aA=O[y]*aB[x]-O[x]*aB[y];}
else{if(p>1){int a_=H[p-1];ad+=SR[a_][y];sb+=SR[a_][x];}
{int J=H[p+1];ad+=SR[y][J];sb+=SR[x][J];}
{int a_=H[q-1];ad+=SR[a_][x];sb+=SR[a_][y];}
if(q<N){int J=H[q+1];ad+=SR[x][J];sb+=SR[y][J];}
dG=(ll)(ad>>12)-(ll)(sb>>12);dE=(ll)(ad&4095)-(ll)(sb&4095);ll PM=aj[q-1]-aj[p];ll OM=am[q-1]-am[p];aA=(O[y]-O[x])*PM-(aB[y]-aB[x])*OM+(O[y]*aB[x]-O[x]*aB[y]);
}
}
void cN(int p,int q,ll dG,ll dE,ll aA){std::swap(H[p],H[q]);aG(p,q);ag+=dG;av+=dE;Z+=aA;aX=Y(ag,av,Z);}
inline void bH(int a,int b,int L,ll&dG,ll&dE,ll&aA)CS{if(b==a+L){aa(a,a+L-1,b+L-1,dG,dE,aA);RT;}
int xa=H[a],xb=H[a+L-1];int ya=H[b],yb=H[b+L-1];dG=0;dE=0;if(a>1){int a_=H[a-1];dG+=D[a_][ya]-D[a_][xa];dE+=F[a_][ya]-F[a_][xa];}
{int J=H[a+L];dG+=D[yb][J]-D[xb][J];dE+=F[yb][J]-F[xb][J];}
{int a_=H[b-1];dG+=D[a_][xa]-D[a_][ya];dE+=F[a_][xa]-F[a_][ya];}
if(b+L-1<N){int J=H[b+L];dG+=D[xb][J]-D[yb][J];dE+=F[xb][J]-F[yb][J];}
ll PX=aj[a+L-1]-aj[a-1];ll OX=am[a+L-1]-am[a-1];ll PY=aj[b+L-1]-aj[b-1];ll OY=am[b+L-1]-am[b-1];ll PM=aj[b-1]-aj[a+L-1];ll OM=am[b-1]-am[a+L-1];
aA=(OY-OX)*PM-(PY-PX)*OM+(OY*PX-OX*PY);}
void bI(int a,int b,int L,ll dG,ll dE,ll aA){for(int i=0;i<L;++i)std::swap(H[a+i],H[b+i]);aG(a,b+L-1);ag+=dG;av+=dE;Z+=aA;aX=Y(ag,av,Z);
}
inline void aa(int l1,int r1,int r2,ll&dG,ll&dE,ll&aA)CS{int l2=r1+1;uint32_t ad=SR[H[r2]][H[l1]],sb=SR[H[r1]][H[l2]];if(l1>1){int a_=H[l1-1];
ad+=SR[a_][H[l2]];sb+=SR[a_][H[l1]];}
if(r2<N){int J=H[r2+1];ad+=SR[H[r1]][J];sb+=SR[H[r2]][J];}
dG=(ll)(ad>>12)-(ll)(sb>>12);dE=(ll)(ad&4095)-(ll)(sb&4095);ll PX=aj[r1]-aj[l1-1];ll OX=am[r1]-am[l1-1];ll PY=aj[r2]-aj[r1];ll OY=am[r2]-am[r1];
aA=OY*PX-PY*OX;}
void ak(int l1,int r1,int r2,ll dG,ll dE,ll aA){std::rotate(H+l1,H+r1+1,H+r2+1);aG(l1,r2);ag+=dG;av+=dE;Z+=aA;aX=Y(ag,av,Z);}
void fs(int a,int b,ll&dG,ll&dE,ll&aA)CS{dG=0;dE=0;if(a>1){int a_=H[a-1];dG+=D[a_][H[b]]-D[a_][H[a]];dE+=F[a_][H[b]]-F[a_][H[a]];}
if(b<N){int J=H[b+1];dG+=D[H[a]][J]-D[H[b]][J];dE+=F[H[a]][J]-F[H[b]][J];}
aA=0;for(int k=a;k<=b;++k){if(k<b){dG+=D[H[k+1]][H[k]]-D[H[k]][H[k+1]];dE+=F[H[k+1]][H[k]]-F[H[k]][H[k+1]];}
ll g7=aj[k-1]-aj[a-1];ll g8=aj[b]-aj[k];aA+=O[H[k]]*(g7-g8);}
}
void d6(int a,int b,ll dG,ll dE,ll aA){std::reverse(H+a,H+b+1);aG(a,b);ag+=dG;av+=dE;Z+=aA;aX=Y(ag,av,Z);}
bool cO()CS{ST int dM[ai];for(int i=1;i<=N;++i)dM[i]=0;for(int k=1;k<=N;++k){int u=H[k];if(u<1||u>N||dM[u])RT false;dM[u]=k;if(k<eM[u]||k>eN[u])RT false;
}
for(int u=1;u<=N;++u){for(int v:as[u]){if(dM[u]>=dM[v])RT false;}
}
RT Z<=B;}
}
;bool ch(CS aC&o,int p,int q){int x=o.H[p],y=o.H[q];if(q<Q[x]||q>I[x]||p<Q[y]||p>I[y])RT false;for(int v:as[x])if(o.aI[v]<=q)RT false;
for(int u:a4[y])if(o.aI[u]>=p)RT false;
RT true;}
bool dN(CS aC&o,int a,int b,int L){for(int i=0;i<L;++i){int u=o.H[a+i],v=o.H[b+i];if(b+i<Q[u]||b+i>I[u]||a+i<Q[v]||a+i>I[v])RT false;
}
int g9=b+L-1;for(int i=0;i<L;++i){int u=o.H[a+i];for(int v:as[u])if(o.aI[v]<=g9)RT false;int w=o.H[b+i];for(int z:a4[w])if(o.aI[z]>=a)RT false;
}
RT true;}
bool au(CS aC&o,int l1,int r1,int r2){int l2=r1+1,lx=r1-l1+1,ly=r2-l2+1;if(lx<=ly){for(int k=l1;k<=r1;++k){int u=o.H[k];if(k+ly>I[u]||k+ly<Q[u])RT false;
for(int v:as[u])if(o.aI[v]<=r2)RT false;
}
for(int k=l2;k<=r2;++k){int v=o.H[k];if(k-lx<Q[v]||k-lx>I[v])RT false;}
}
else{for(int k=l2;k<=r2;++k){int v=o.H[k];if(k-lx<Q[v]||k-lx>I[v])RT false;for(int u:a4[v])if(o.aI[u]>=l1)RT false;}
for(int k=l1;k<=r1;++k){int u=o.H[k];if(k+ly>I[u]||k+ly<Q[u])RT false;}
}
RT true;}
bool dw(CS aC&o,int a,int b){for(int k=a;k<=b;++k){int u=o.H[k],np=a+b-k;if(np<Q[u]||np>I[u])RT false;for(int v:as[u])if(o.aI[v]<=b)RT false;
}
RT true;}
void dc(){for(int i=1;i<=N;++i){Q[i]=eM[i];I[i]=eN[i];}
vi bb(N+1,0);for(int u=1;u<=N;++u)for(int v:as[u])bb[v]++;queue<int>q;for(int i=1;i<=N;++i)if(bb[i]==0)q.push(i);dL.clear();while(!q.empty()){
int u=q.front();q.pop();dL.pb(u);for(int v:as[u])if(--bb[v]==0)q.push(v);}
for(int u:dL){for(int v:as[u]){dR[v]|=dR[u];dR[v].set(u);}
}
for(int dx=N-1;dx>=0;--dx){int u=dL[dx];for(int v:as[u]){cH[u]|=cH[v];cH[u].set(v);}
}
bitset<ai>d7;for(int i=1;i<=N;++i)d7.set(i);for(int gV=0;gV<20;++gV){bool b9=false;for(int u:dL){for(int v:as[u]){if(Q[v]<Q[u]+1){
Q[v]=Q[u]+1;b9=true;}
}
}
for(int dx=N-1;dx>=0;--dx){int u=dL[dx];for(int v:as[u]){if(I[u]>I[v]-1){I[u]=I[v]-1;b9=true;}
}
}
vi b0;for(int u=1;u<=N;++u){b0.clear();for(int w=1;w<=N;++w)if(cH[u].test(w))b0.pb(I[w]);if(!b0.empty()){sort(b0.begin(),b0.end());
for(int k=0;k<(int)b0.size();++k){if(I[u]>b0[k]-(k+1)){I[u]=b0[k]-(k+1);b9=true;}
}
}
b0.clear();for(int w=1;w<=N;++w)if(dR[u].test(w))b0.pb(Q[w]);if(!b0.empty()){sort(b0.rbegin(),b0.rend());for(int k=0;k<(int)b0.size();++k){
if(Q[u]<b0[k]+(k+1)){Q[u]=b0[k]+(k+1);b9=true;}
}
}
}
V<bitset<ai>>gh(N+1),gj(N+1),gk(N+1),gl(N+1);V<V<int>>gW(N+1);for(int i=1;i<=N;++i){gW[I[i]].pb(i);for(int d=I[i];d<=N;++d)gh[d].set(i);
for(int a=1;a<=I[i];++a)gj[a].set(i);
for(int d=Q[i];d<=N;++d)gk[d].set(i);
for(int a=1;a<=Q[i];++a)gl[a].set(i);
}
for(int a=1;a<=N;++a){bitset<ai>fP,fQ,e_;int ga=0;for(int d=a;d<=N;++d){for(int w:gW[d]){if(Q[w]>=a){fP.set(w);ga++;fQ|=dR[w];e_|=cH[w];
}
}
if(ga==d-a+1){bitset<ai>fa=(~fP)&d7;bitset<ai>d8=(fQ|gh[d])&fa&gj[a];if(d8.any()){for(int u=1;u<=N;++u){if(d8.test(u)){int ft=I[u],eO=a-1;
if(eO<ft){I[u]=eO;for(int k=eO+1;k<=ft;++k)gj[k].reset(u);for(int k=eO;k<ft;++k)gh[k].set(u);b9=true;}
}
}
}
bitset<ai>dO=(e_|gl[a])&fa&gk[d];if(dO.any()){for(int u=1;u<=N;++u){if(dO.test(u)){int fu=Q[u],eP=d+1;if(eP>fu){Q[u]=eP;for(int k=fu;k<eP;++k)gk[k].reset(u);
for(int k=fu+1;k<=eP;++k)gl[k].set(u);
b9=true;}
}
}
}
}
}
}
if(!b9)break;
}
}
bool dS(int bV,CS int*fb,CS char*d9){ST int bb[ai];ST char cy[ai];ST int eD[ai],dd[ai];if(M==0){ST int fv[ai];for(int i=bV;i<=N;++i)fv[i]=0;
for(int u=1;u<=N;++u)if(!d9[u]){if(I[u]<bV)RT false;
fv[I[u]]++;if(Q[u]>bV)goto gb;}
{int hv=0;for(int k=bV;k<=N;++k){hv+=fv[k];if(hv>k-bV+1)RT false;}
RT true;}
}
gb:;int g_=N-bV+1;if(g_<=0)RT true;for(int i=1;i<=N;++i){bb[i]=fb[i];cy[i]=d9[i];eD[i]=0;}
typedef pair<int,int>P;priority_queue<P,V<P>,greater<P>>pq;for(int u=1;u<=N;++u){if(!cy[u]&&bb[u]==0){if(Q[u]<=bV){pq.push({I[u],u}
);cy[u]=1;}
else{dd[u]=eD[Q[u]];eD[Q[u]]=u;}
}
}
for(int k=bV;k<=N;++k){int aJ=eD[k];while(aJ){int nx=dd[aJ];if(!cy[aJ]){pq.push({I[aJ],aJ}
);cy[aJ]=1;}
aJ=nx;}
if(pq.empty())RT false;
auto[ru,u]=pq.top();pq.pop();if(ru<k)RT false;for(int v:as[u]){if(--bb[v]==0&&!cy[v]){if(Q[v]<=k){pq.push({I[v],v}
);cy[v]=1;}
else{dd[v]=eD[Q[v]];eD[Q[v]]=v;}
}
}
}
RT true;}
bool br(int bW,db wR,db wC,du&U,aC&o){int bb[ai];char d_[ai];for(int i=1;i<=N;++i){bb[i]=(int)a4[i].size();d_[i]=0;}
int dY=0;for(int k=1;k<=N;++k){vi aZ;for(int u=1;u<=N;++u){if(!d_[u]&&bb[u]==0&&Q[u]<=k){if(I[u]<k)RT false;aZ.pb(u);}
}
if(aZ.empty())RT false;
if(bW==0){sort(aZ.begin(),aZ.end(),[&](int a,int b){if(I[a]!=I[b])RT I[a]<I[b];RT O[a]*aB[b]<O[b]*aB[a];}
);}
EI(bW==1){sort(aZ.begin(),aZ.end(),[&](int a,int b){RT O[a]*aB[b]<O[b]*aB[a];}
);}
EI(bW==2||bW==4){db ea=(bW==4)?(aK*0.35+1000.0):0.0;V<pair<db,int>>sc;sc.reserve(aZ.size());for(int u:aZ){db v=(dY?(D[dY][u]-wR*F[dY][u]):0.0)-wC*((db)O[u]*b8-da*(db)aB[u]);
if(ea>0.0)v+=U.ar()*ea;
sc.pb({v,u}
);}
sort(sc.rbegin(),sc.rend());for(int i=0;i<(int)aZ.size();++i)aZ[i]=sc[i].second;}
else{V<pair<db,int>>sc;sc.reserve(aZ.size());for(int u:aZ)sc.pb({(db)I[u]+U.ar()*2.5,u}
);sort(sc.begin(),sc.end());for(int i=0;i<(int)aZ.size();++i)aZ[i]=sc[i].second;}
int cj=-1;if(bW==0||bW==3){cj=aZ[0];}
else{int ha=(bW==1)?48:32;int fw=0;for(int u:aZ){if(++fw>ha){int gm=N+1,fR=-1;for(int w:aZ)if(I[w]<gm){gm=I[w];fR=w;}
cj=fR;break;}
d_[u]=1;for(int v:as[u])bb[v]--;if(dS(k+1,bb,d_)){cj=u;for(int v:as[u])bb[v]++;d_[u]=0;break;}
for(int v:as[u])bb[v]++;
d_[u]=0;}
if(cj==-1)RT false;
}
o.H[k]=cj;d_[cj]=1;for(int v:as[cj])bb[v]--;dY=cj;}
o.bF();RT true;}
ll cP(CS aC&o){ll ck=0;for(int k=1;k<=N;++k){int u=o.H[k];if(k<Q[u])ck+=Q[u]-k;EI(k>I[u])ck+=k-I[u];}
RT ck;}
bool cQ(aC&o,du&U){for(int i=1;i<=N;++i)o.H[i]=dL[i-1];o.bF();ll ck=cP(o);if(ck==0)RT true;db T=2.0;for(int b2=0;b2<500000&&ck>0;++b2){
if((b2&4095)==0)T=max(0.05,T*0.96);
int p=U.ac(1,N),x=o.H[p];int bL=1,bM=N;for(int u:a4[x])bL=max(bL,o.aI[u]+1);for(int v:as[x])bM=min(bM,o.aI[v]-1);if(bL>=bM)CN;int q=U.ac(bL,bM);
if(q==p)CN;
ll dv=0;auto aM=[&](int u,int k)->ll{if(k<Q[u])RT Q[u]-k;if(k>I[u])RT k-I[u];RT 0;}
;dv+=aM(x,q)-aM(x,p);if(q<p){for(int k=q;k<p;++k)dv+=aM(o.H[k],k+1)-aM(o.H[k],k);}
else{for(int k=p+1;k<=q;++k)dv+=aM(o.H[k],k-1)-aM(o.H[k],k);}
if(dv<=0||U.ar()<exp(-(db)dv/T)){if(q<p){rotate(o.H+q,o.H+p,o.H+p+1);o.aG(q,p);}
else{rotate(o.H+p,o.H+p+1,o.H+q+1);o.aG(p,q);}
ck+=dv;}
}
o.bF();RT ck==0;}
void dj(aC&o,du&U,db cI,chrono::steady_clock::time_point bx){aC b3=o;db T=max(1.0,(db)B*0.02);for(int b2=0;b2<500000;++b2){if((b2&2047)==0){
if(b3.Z<=B&&b2>10000)break;
db el=chrono::duration<db>(chrono::steady_clock::now()-bx).count();if(el>cI*0.6)break;T=max(1.0,T*0.97);}
int mv=U.aq(100);if(mv<55){int p=U.ac(1,N),x=o.H[p];int bL=Q[x],bM=I[x];for(int u:a4[x])bL=max(bL,o.aI[u]+1);for(int v:as[x])bM=min(bM,o.aI[v]-1);
if(bL>=bM)CN;
int q=U.ac(bL,bM);if(q==p)CN;int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;if(!au(o,l1,r1,r2))CN;ll dG,dE,aA;o.aa(l1,r1,r2,dG,dE,aA);
if(aA<=0||U.ar()<exp(-(db)aA/T)){o.ak(l1,r1,r2,dG,dE,aA);if(o.Z<b3.Z)b3=o;}
}
EI(mv<85&&N>=2){int p=U.ac(1,N),q=U.ac(1,N);if(p==q)CN;if(p>q)swap(p,q);if(!ch(o,p,q))CN;ll dG,dE,aA;o.cg(p,q,dG,dE,aA);if(aA<=0||U.ar()<exp(-(db)aA/T)){
o.cN(p,q,dG,dE,aA);if(o.Z<b3.Z)b3=o;}
}
EI(N>=3){int L=U.ac(2,min(8,N-1)),a=U.ac(1,N-L+1),b=a+L-1;int l1,r1,r2;if(U.aq(2)&&a>1){l1=U.ac(1,a-1);r1=a-1;r2=b;}
EI(b<N){l1=a;r1=b;r2=U.ac(b+1,N);}
else CN;
if(!au(o,l1,r1,r2))CN;
ll dG,dE,aA;o.aa(l1,r1,r2,dG,dE,aA);if(aA<=0||U.ar()<exp(-(db)aA/T)){o.ak(l1,r1,r2,dG,dE,aA);if(o.Z<b3.Z)b3=o;}
}
}
if(b3.Z>B){aC b_=b3;ll ck=cP(b_);db dk=max(1.0,(db)B*0.05);db bN=(db)b_.Z+dk*(db)ck;T=max(1.0,(db)B*0.02);auto aM=[&](int u,int k)->ll{
if(k<Q[u])RT Q[u]-k;
if(k>I[u])RT k-I[u];
RT 0;}
;for(int b2=0;b2<500000;++b2){if((b2&2047)==0){if(b3.Z<=B)break;db el=chrono::duration<db>(chrono::steady_clock::now()-bx).count();
if(el>cI)break;
T=max(1.0,T*0.97);if(b2>150000)dk=max(dk,(db)B*0.25);bN=(db)b_.Z+dk*(db)ck;}
int p=U.ac(1,N),x=b_.H[p];int bL=1,bM=N;for(int u:a4[x])bL=max(bL,b_.aI[u]+1);for(int v:as[x])bM=min(bM,b_.aI[v]-1);if(bL>=bM)CN;int q=U.ac(bL,bM);
if(q==p)CN;
ll dv=aM(x,q)-aM(x,p);if(q<p)for(int k=q;k<p;++k)dv+=aM(b_.H[k],k+1)-aM(b_.H[k],k);else for(int k=p+1;k<=q;++k)dv+=aM(b_.H[k],k-1)-aM(b_.H[k],k);
int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;ll dG,dE,aA;b_.aa(l1,r1,r2,dG,dE,aA);db np=(db)(b_.Z+aA)+dk*(db)(ck+dv);if(np<=bN||U.ar()<exp((bN-np)/T)){
b_.ak(l1,r1,r2,dG,dE,aA);ck+=dv;bN=np;if(ck==0&&b_.Z<b3.Z)b3=b_;}
}
}
o=b3;}
vi X[ai],ap[ai];aC*ae=nullptr;inline ll cR(int a,int b){if(!ae)RT 0;int pa=ae->aI[a],qb=ae->aI[b];if(pa<1||qb<1||qb==pa+1)RT 0;if(qb>pa+1){
ll d1=(ae->aj[qb-1]-ae->aj[pa])*O[b]-(ae->am[qb-1]-ae->am[pa])*aB[b];ll d2=(ae->am[qb-1]-ae->am[pa])*aB[a]-(ae->aj[qb-1]-ae->aj[pa])*O[a];
RT max(0LL,min(d1,d2));}
else{ll d1=(ae->am[pa]-ae->am[qb])*aB[b]-(ae->aj[pa]-ae->aj[qb])*O[b];ll d2=(ae->aj[pa-1]-ae->aj[qb-1])*O[a]-(ae->am[pa-1]-ae->am[qb-1])*aB[a];
RT max(0LL,min(d1,d2));}
}
void bn(ll eb){db wR=2e-6*(db)(al+eb);db gn=ae?min(1.2,(db)ae->Z*cv):0.7;db gd=(c7<25000.0&&aW>=0.35)?1.8:((aK<10000.0)?0.5:1.0);db fS=(0.12+0.22*gn)*gd*(db)(al+eb)*cv;
for(int i=1;i<=N;++i)for(int j=1;j<=N;++j)ba[i][j]=D[i][j]-(int)llround(wR*(db)F[i][j]);
for(int i=1;i<=N;++i){X[i].clear();ap[i].clear();V<pair<db,int>>J,a_;for(int j=1;j<=N;++j){if(i==j)CN;if(!dR[i].test(j)){int lo=max(Q[i],Q[j]-1),hi=min(I[i],I[j]-1);
if(lo<=hi){db sc=(db)D[i][j]-wR*(db)F[i][j]-fS*(db)cR(i,j);J.pb({sc,j}
);}
}
if(!dR[j].test(i)){int lo=max(Q[j],Q[i]-1),hi=min(I[j],I[i]-1);if(lo<=hi){db sc=(db)D[j][i]-wR*(db)F[j][i]-fS*(db)cR(j,i);a_.pb({sc,j}
);}
}
}
sort(J.rbegin(),J.rend());sort(a_.rbegin(),a_.rend());int fx=min((aW<0.35?48:32),(int)J.size());for(int k=0;k<fx;++k)X[i].pb(J[k].second);
fx=min((aW<0.35?48:32),(int)a_.size());for(int k=0;k<fx;++k)ap[i].pb(a_[k].second);}
}
void bj(aC&o,du&U,bool go=true){if(N<=1)RT;vi ec(N);iota(ec.begin(),ec.end(),1);int a3[ai],bk[ai];auto an=[&](){for(int u=1;u<=N;++u){
int mp=0;for(int p:a4[u])mp=max(mp,o.aI[p]);a3[u]=mp;int ms=N+1;for(int s:as[u])ms=min(ms,o.aI[s]);bk[u]=ms;}
}
;for(int fy=0;fy<6;++fy){if(ab()>=ao)break;bool by=false;shuffle(ec.begin(),ec.end(),mt19937_64(U.e9()));an();for(int x:ec){if(ab()>=ao)RT;
int p=o.aI[x],bU=p;db ah=o.aX;ll aw=0,ax=0,ay=0;int cr=max(Q[x],a3[x]+1);for(int q=p-1;q>=cr;--q){if(I[o.H[q]]<q+1)break;ll dG,dE,dC;
o.aa(q,p-1,p,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){ah=no;bU=q;aw=dG;ax=dE;ay=dC;}
}
}
int ct=min(I[x],bk[x]-1);for(int q=p+1;q<=ct;++q){if(Q[o.H[q]]>q-1)break;ll dG,dE,dC;o.aa(p,p,q,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);
if(no>ah+1e-12){ah=no;bU=q;aw=dG;ax=dE;ay=dC;}
}
}
if(bU!=p){if(bU<p)o.ak(bU,p-1,p,aw,ax,ay);else o.ak(p,p,bU,aw,ax,ay);an();by=true;}
}
an();for(int p=1;p<N;++p){if(ab()>=ao)RT;int x=o.H[p],hb=min(I[x],bk[x]-1),bU=-1;db ah=o.aX;ll aw=0,ax=0,ay=0;for(int q=p+1;q<=hb;++q){
int y=o.H[q];if(p<Q[y]||p>I[y]||a3[y]>=p)CN;ll dG,dE,dC;o.cg(p,q,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){
ah=no;bU=q;aw=dG;ax=dE;ay=dC;}
}
}
if(bU!=-1){o.cN(p,bU,aw,ax,ay);an();by=true;}
}
for(int L=2;L<=min(6,N-1);++L){if(ab()>=ao)RT;an();for(int a=1;a<=N-L+1;++a){if(ab()>=ao)RT;int b=a+L-1,cr=1,ct=N;for(int k=a;k<=b;++k){
int u=o.H[k];cr=max(cr,max(a-(k-Q[u]),a3[u]+1));ct=min(ct,min(b+(I[u]-k),bk[u]-1));}
int bs=-1,bO=-1,bP=-1;db ah=o.aX;ll aw=0,ax=0,ay=0;for(int q=a-1;q>=cr;--q){if(I[o.H[q]]<q+L)break;ll dG,dE,dC;o.aa(q,a-1,b,dG,dE,dC);
if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){ah=no;bs=q;bO=a-1;bP=b;aw=dG;ax=dE;ay=dC;}
}
}
for(int r=b+1;r<=ct;++r){if(Q[o.H[r]]>r-L)break;ll dG,dE,dC;o.aa(a,b,r,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){
ah=no;bs=a;bO=b;bP=r;aw=dG;ax=dE;ay=dC;}
}
}
if(bs!=-1){o.ak(bs,bO,bP,aw,ax,ay);an();by=true;}
}
}
if(N>=6&&fy<=1){an();db wR=2e-6*(db)(al+o.ag);V<pair<db,int>>dy;dy.reserve(N);for(int k=1;k<N;++k){db sc=(db)D[o.H[k]][o.H[k+1]]-wR*(db)F[o.H[k]][o.H[k+1]];
dy.pb({sc,k}
);}
sort(dy.begin(),dy.end());vi de;de.pb(0);int gp=min(32,(int)dy.size());for(int i=0;i<gp;++i)de.pb(dy[i].second);de.pb(N);sort(de.begin(),de.end());
de.erase(unique(de.begin(),de.end()),de.end());bool fz=((int)de.size()<=14);vi a5;for(int i=0;i+1<(int)de.size();++i){if(ab()>=ao)RT;
int hc=min((int)de.size()-1,i+3);for(int j=i+1;j<=hc;++j){int a=de[i]+1,b=de[j],L=b-a+1;if(L<=6||L>=N)CN;int cr=1,ct=N;for(int k=a;k<=b;++k){
int u=o.H[k];cr=max(cr,max(a-(k-Q[u]),a3[u]+1));ct=min(ct,min(b+(I[u]-k),bk[u]-1));}
int bs=-1,bO=-1,bP=-1;db ah=o.aX;ll aw=0,ax=0,ay=0;auto fA=[&](int q){if(q<cr||q>=a)RT;for(int k=q;k<a;++k)if(I[o.H[k]]<k+L)RT;ll dG,dE,dC;
o.aa(q,a-1,b,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){ah=no;bs=q;bO=a-1;bP=b;aw=dG;ax=dE;ay=dC;}
}
}
;auto fc=[&](int r){if(r>ct||r<=b)RT;for(int k=b+1;k<=r;++k)if(Q[o.H[k]]>k-L)RT;ll dG,dE,dC;o.aa(a,b,r,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);
if(no>ah+1e-12){ah=no;bs=a;bO=b;bP=r;aw=dG;ax=dE;ay=dC;}
}
}
;if(fz){for(int q=a-1;q>=cr;--q){if(I[o.H[q]]<q+L)break;ll dG,dE,dC;o.aa(q,a-1,b,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);
if(no>ah+1e-12){ah=no;bs=q;bO=a-1;bP=b;aw=dG;ax=dE;ay=dC;}
}
}
for(int r=b+1;r<=ct;++r){if(Q[o.H[r]]>r-L)break;ll dG,dE,dC;o.aa(a,b,r,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){
ah=no;bs=a;bO=b;bP=r;aw=dG;ax=dE;ay=dC;}
}
}
}
else{a5.clear();for(int ge:de){if(ge>0&&ge<a)a5.pb(ge+1);EI(ge>b&&ge<N)a5.pb(ge);}
int hd=o.H[a],tl=o.H[b];for(int t=0;t<min(10,(int)ap[hd].size());++t){int qp=o.aI[ap[hd][t]];if(qp<a-1)a5.pb(qp+1);EI(qp>b)a5.pb(qp);
}
for(int t=0;t<min(10,(int)X[tl].size());++t){int qn=o.aI[X[tl][t]];if(qn<=a-1)a5.pb(qn);EI(qn>b+1)a5.pb(qn-1);}
sort(a5.begin(),a5.end());a5.erase(unique(a5.begin(),a5.end()),a5.end());for(int fT:a5){if(fT<a)fA(fT);EI(fT>b)fc(fT);}
}
if(bs!=-1){o.ak(bs,bO,bP,aw,ax,ay);an();by=true;goto ee;}
}
}
ee:;}
if(N>=6){an();for(int a=1;a<=N-5;++a){if(ab()>=ao)RT;int u0=o.H[a],u1=o.H[a+1],u2=o.H[a+2];int cu=min({I[u0],bk[u0]-1,I[u1],bk[u1]-1,I[u2],bk[u2]-1}
)-2;if(cu<a+3)CN;int fd=min(cu,a+60);int a6=-1;db ah=o.aX;ll aw=0,ax=0,ay=0;auto fe=[&](int b){if(b<a+3||b>cu)RT;int v0=o.H[b],v1=o.H[b+1],v2=o.H[b+2];
if(a<Q[v0]||a>I[v0]||a+1<Q[v1]||a+1>I[v1]||a+2<Q[v2]||a+2>I[v2])RT;
if(a3[v0]>=a||a3[v1]>=a||a3[v2]>=a)RT;
ll dG,dE,dC;o.bH(a,b,3,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){ah=no;a6=b;aw=dG;ax=dE;ay=dC;}
}
}
;for(int b=a+3;b<=fd;++b)fe(b);if(a>1){int a_=o.H[a-1];for(int j=0;j<min(10,(int)X[a_].size());++j){int q=o.aI[X[a_][j]];if(q>fd)fe(q);
}
}
if(a6!=-1){o.bI(a,a6,3,aw,ax,ay);an();by=true;}
}
}
if(N>=4){an();for(int a=1;a<=N-3;++a){if(ab()>=ao)RT;int u0=o.H[a],u1=o.H[a+1];int cu=min(min(I[u0],bk[u0]-1)-1,min(I[u1],bk[u1]-1)-1);
if(cu<a+2)CN;
int a6=-1;db ah=o.aX;ll aw=0,ax=0,ay=0;for(int b=a+2;b<=cu;++b){int v0=o.H[b],v1=o.H[b+1];if(a<Q[v0]||a>I[v0]||a+1<Q[v1]||a+1>I[v1])CN;
if(a3[v0]>=a||a3[v1]>=a)CN;
ll dG,dE,dC;o.bH(a,b,2,dG,dE,dC);if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){ah=no;a6=b;aw=dG;ax=dE;ay=dC;}
}
}
if(a6!=-1){o.bI(a,a6,2,aw,ax,ay);an();by=true;}
}
}
if(N>=3){an();int gq=(aW<0.35)?min(N,(M==0)?N:100):((M==0)?min(N,80):min(N,28));for(int a=1;a<=N-2;++a){if(ab()>=ao)RT;ll gr=0,gs=0,gt=0;
int cu=min(N,a+gq-1),a6=-1;db ah=o.aX;ll aw=0,ax=0,ay=0;for(int b=a+1;b<=cu;++b){if(a3[o.H[b]]>=a)break;gr+=D[o.H[b]][o.H[b-1]]-D[o.H[b-1]][o.H[b]];
gs+=F[o.H[b]][o.H[b-1]]-F[o.H[b-1]][o.H[b]];ll he=o.aj[b-1]-o.aj[a-1],hf=o.am[b-1]-o.am[a-1];gt+=O[o.H[b]]*he-aB[o.H[b]]*hf;if(b==a+1)CN;
ll dG=gr,dE=gs,dC=gt;if(a>1){dG+=D[o.H[a-1]][o.H[b]]-D[o.H[a-1]][o.H[a]];dE+=F[o.H[a-1]][o.H[b]]-F[o.H[a-1]][o.H[a]];}
if(b<N){dG+=D[o.H[a]][o.H[b+1]]-D[o.H[b]][o.H[b+1]];dE+=F[o.H[a]][o.H[b+1]]-F[o.H[b]][o.H[b+1]];}
if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>ah+1e-12){bool ok=true;for(int k=a;k<=b;++k){int np=a+b-k,u=o.H[k];if(np<Q[u]||np>I[u]){
ok=false;break;}
}
if(ok){ah=no;a6=b;aw=dG;ax=dE;ay=dC;}
}
}
}
if(a6!=-1){o.d6(a,a6,aw,ax,ay);an();by=true;}
}
}
if(go&&N>=6){an();ST ll ff[ai],fh[ai],fi[ai],fj[ai],fk[ai],fl[ai];auto ca=[&](){ff[0]=fh[0]=fi[0]=fj[0]=fk[0]=fl[0]=0;for(int k=1;k<=N;++k){
int u=o.H[k];fk[k]=fk[k-1]+O[u]*aB[u];fl[k]=fl[k-1]+o.am[k-1]*aB[u];if(k>1){int pr=o.H[k-1];ff[k]=ff[k-1]+D[pr][u];fh[k]=fh[k-1]+F[pr][u];
fi[k]=fi[k-1]+D[u][pr];fj[k]=fj[k-1]+F[u][pr];}
else{ff[k]=fh[k]=fi[k]=fj[k]=0;}
}
}
;ca();auto eQ=[&](int l,int r,bool rv)->ll{ll gX=(fl[r]-fl[l-1])-o.am[l-1]*(o.aj[r]-o.aj[l-1]);if(!rv)RT gX;ll os=o.am[r]-o.am[l-1],ps=o.aj[r]-o.aj[l-1];
RT(os*ps-(fk[r]-fk[l-1]))-gX;}
;int fm=(M==0)?26:18;for(int a=1;a<=N-2;++a){if(ab()>=ao)RT;int hw=min(N-1,a+fm-1);bool fD=true;int cz=-1,a6=-1,dl=-1;db fU=o.aX;ll hx=0,hy=0,hz=0;
for(int b=a;b<=hw;++b){if(b>a&&a3[o.H[b]]>=a)fD=false;bool fn=false;ll oB=o.am[b]-o.am[a-1],pB=o.aj[b]-o.aj[a-1];ll hS=ff[b]-ff[a],hT=fi[b]-fi[a];
ll hU=fh[b]-fh[a],hV=fj[b]-fj[a];ll hA=eQ(a,b,false),hW=eQ(a,b,true);bool fE=true;int hB=min(N,b+fm);for(int c=b+1;c<=hB;++c){int u=o.H[c];
for(int a_:a4[u]){int qp=o.aI[a_];if(qp>=b+1)fE=false;EI(qp>=a)fn=true;}
int ms[3];int nm=0;if(fD&&fE)ms[nm++]=1;if(!fn){if(fD)ms[nm++]=3;if(fE)ms[nm++]=4;}
if(!nm)CN;
ll oC=o.am[c]-o.am[b],pC=o.aj[c]-o.aj[b];ll hX=ff[c]-ff[b+1],hY=fi[c]-fi[b+1];ll hZ=fh[c]-fh[b+1],h0=fj[c]-fj[b+1];ll hC=eQ(b+1,c,false),h1=eQ(b+1,c,true);
ll hg=-D[o.H[b]][o.H[b+1]],hh=-F[o.H[b]][o.H[b+1]];if(a>1){hg-=D[o.H[a-1]][o.H[a]];hh-=F[o.H[a-1]][o.H[a]];}
if(c<N){hg-=D[o.H[c]][o.H[c+1]];hh-=F[o.H[c]][o.H[c+1]];}
ll h2=hA+hC+oB*pC;for(int mi=0;mi<nm;++mi){int m=ms[mi];bool rB=(m==1||m==3),rC=(m==1||m==4),sw=(m>=3);int fB=rB?o.H[b]:o.H[a],lB=rB?o.H[a]:o.H[b];
int fC=rC?o.H[c]:o.H[b+1],lC=rC?o.H[b+1]:o.H[c];int f1=sw?fC:fB,l1=sw?lC:lB,f2=sw?fB:fC,l2=sw?lB:lC;ll dG=hg+(rB?(hT-hS):0)+(rC?(hY-hX):0);
ll dE=hh+(rB?(hV-hU):0)+(rC?(h0-hZ):0);if(a>1){dG+=D[o.H[a-1]][f1];dE+=F[o.H[a-1]][f1];}
dG+=D[l1][f2];dE+=F[l1][f2];if(c<N){dG+=D[l2][o.H[c+1]];dE+=F[l2][o.H[c+1]];}
ll dC=(rB?hW:hA)+(rC?h1:hC)+(sw?(oC*pB):(oB*pC))-h2;if(o.Z+dC<=B){db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no>fU+1e-12){bool ok=true;int hD=c-b,hE=sw?(a+hD):a,hF=sw?a:(b+1);
for(int k=a;k<=b;++k){int np=rB?(hE+(b-k)):(hE+(k-a)),v=o.H[k];if(np<Q[v]||np>I[v]){ok=false;break;}
}
if(!ok)CN;
for(int k=b+1;k<=c;++k){int np=rC?(hF+(c-k)):(hF+(k-(b+1))),v=o.H[k];if(np<Q[v]||np>I[v]){ok=false;break;}
}
if(ok){fU=no;cz=m;a6=b;dl=c;hx=dG;hy=dE;hz=dC;}
}
}
}
}
}
if(cz!=-1){bool rB=(cz==1||cz==3),rC=(cz==1||cz==4),sw=(cz>=3);ST int d4[505];int dx=a;auto push=[&](int l,int r,bool rv){if(!rv)for(int k=l;k<=r;++k)d4[dx++]=o.H[k];
else for(int k=r;k>=l;--k)d4[dx++]=o.H[k];
}
;if(!sw){push(a,a6,rB);push(a6+1,dl,rC);}
else{push(a6+1,dl,rC);push(a,a6,rB);}
for(int k=a;k<=dl;++k)o.H[k]=d4[k];
o.aG(a,dl);o.ag+=hx;o.av+=hy;o.Z+=hz;o.aX=o.Y(o.ag,o.av,o.Z);an();ca();by=true;}
}
}
if(!by)break;
}
}
struct bC{db bg;ll G,E,C;int8_t dm;}
;bool bc(aC&o,CS vi&S){int K=(int)S.size();if(K<2)RT false;int aE=(1<<K)-1;int az[12]={}
;char aS[ai]={}
;for(int i=0;i<K;++i){az[i]=o.H[S[i]];aS[S[i]]=1;}
ll a7=o.ag,a8=o.av;for(int t=0;t<K;++t){int p=S[t],u=az[t];if(p>1&&!aS[p-1]){a7-=D[o.H[p-1]][u];a8-=F[o.H[p-1]][u];}
if(p<N){a7-=D[u][o.H[p+1]];a8-=F[u][o.H[p+1]];}
}
ll bt[ai],bu[ai];bt[0]=0;for(int k=1;k<=N;++k)bt[k]=bt[k-1]+(aS[k]?0:O[o.H[k]]);bu[N+1]=0;for(int k=N;k>=1;--k)bu[k]=bu[k+1]+(aS[k]?0:aB[o.H[k]]);
ll bv=0,cw=0;for(int t=0;t<K;++t){int p=S[t],u=az[t];bv+=aB[u]*bt[p-1]+O[u]*bu[p+1]+cw*aB[u];cw+=O[u];}
ll aL=o.Z-bv;int a0[12];bool bQ[12][12];ll cn[12][12];for(int i=0;i<K;++i){int u=az[i];a0[i]=0;for(int j=0;j<K;++j)if(i!=j&&dR[u].test(az[j]))a0[i]|=(1<<j);
int ef=Q[u],eg=I[u];for(int a:a4[u])if(!aS[o.aI[a]])ef=max(ef,o.aI[a]+1);for(int v:as[u])if(!aS[o.aI[v]])eg=min(eg,o.aI[v]-1);for(int t=0;t<K;++t){
int p=S[t];bQ[i][t]=(ef<=p&&p<=eg);cn[i][t]=aB[u]*bt[p-1]+O[u]*bu[p+1];}
}
ST vi cS[12];ST bool cT=false;if(!cT){for(int m=1;m<(1<<11);++m){int pc=BPC(m);if(pc<12)cS[pc].pb(m);}
cT=true;}
ST ll bp[1<<10];ST bC dp[1<<10][10],aY[1<<10][10];bp[0]=0;for(int m=1;m<=aE;++m){int eR=BCZ(m);bp[m]=bp[m^(1<<eR)]+O[az[eR]];}
CS db bh=-1e18;for(int m=0;m<=aE;++m){for(int l=0;l<K;++l){dp[m][l].bg=bh;aY[m][l].C=B+1;}
}
bool aH=(o.Z>(ll)(0.85*(db)B));{int p0=S[0];bool eS=(p0<N&&!aS[p0+1]);for(int i=0;i<K;++i){if(a0[i]==0&&bQ[i][0]){ll g0=(p0>1)?D[o.H[p0-1]][az[i]]:0;
ll e0=(p0>1)?F[o.H[p0-1]][az[i]]:0;if(eS){g0+=D[az[i]][o.H[p0+1]];e0+=F[az[i]][o.H[p0+1]];}
ll c0=cn[i][0];if(aL+c0<=B){db v0=o.Y(a7+g0,a8+e0,aL+c0);dp[1<<i][i]={v0,g0,e0,c0,-1}
;if(aH)aY[1<<i][i]={v0,g0,e0,c0,-1}
;}
}
}
}
for(int t=1;t<K;++t){int p=S[t];bool cY=(p==S[t-1]+1);bool eS=(p<N&&(t==K-1||!aS[p+1]));for(int m:cS[t]){if(m>aE)break;ll mO=bp[m];
for(int af=0;af<K;++af){if(!((m>>af)&1))CN;CS bC&aJ=dp[m][af];if(aJ.bg>bh*0.5){for(int J=0;J<K;++J){if((m>>J)&1)CN;if(!bQ[J][t]||(a0[J]&m)!=a0[J])CN;
ll nC=aJ.C+cn[J][t]+mO*aB[az[J]];if(aL+nC>B)CN;ll nG=aJ.G+(cY?D[az[af]][az[J]]:D[o.H[p-1]][az[J]]);ll nE=aJ.E+(cY?F[az[af]][az[J]]:F[o.H[p-1]][az[J]]);
if(eS){nG+=D[az[J]][o.H[p+1]];nE+=F[az[J]][o.H[p+1]];}
db nv=o.Y(a7+nG,a8+nE,aL+nC);int nm=m|(1<<J);if(nv>dp[nm][J].bg)dp[nm][J]={nv,nG,nE,nC,(int8_t)af}
;}
}
if(aH){CS bC&bJ=aY[m][af];if(bJ.C<=B){for(int J=0;J<K;++J){if((m>>J)&1)CN;if(!bQ[J][t]||(a0[J]&m)!=a0[J])CN;ll nC=bJ.C+cn[J][t]+mO*aB[az[J]];
if(aL+nC>B)CN;
ll nG=bJ.G+(cY?D[az[af]][az[J]]:D[o.H[p-1]][az[J]]);ll nE=bJ.E+(cY?F[az[af]][az[J]]:F[o.H[p-1]][az[J]]);if(eS){nG+=D[az[J]][o.H[p+1]];
nE+=F[az[J]][o.H[p+1]];}
int nm=m|(1<<J);if(nC<aY[nm][J].C){db nv=o.Y(a7+nG,a8+nE,aL+nC);aY[nm][J]={nv,nG,nE,nC,(int8_t)af}
;}
}
}
}
}
}
}
db aQ=o.aX;int aN=-1;bool bR=false;for(int af=0;af<K;++af){CS bC&cb=dp[aE][af];if(cb.bg>aQ+1e-12&&aL+cb.C<=B){aQ=cb.bg;aN=af;bR=false;
}
if(aH){CS bC&cA=aY[aE][af];if(cA.C<=B&&aL+cA.C<=B&&cA.bg>aQ+1e-12){aQ=cA.bg;aN=af;bR=true;}
}
}
if(aN!=-1){int cc[12];int m=aE,bd=aN;for(int t=K-1;t>=0;--t){cc[t]=az[bd];int dd=bR?aY[m][bd].dm:dp[m][bd].dm;m^=(1<<bd);bd=dd;}
for(int t=0;t<K;++t)o.H[S[t]]=cc[t];
o.aG(S[0],S[K-1]);CS bC&eh=bR?aY[aE][aN]:dp[aE][aN];o.ag=a7+eh.G;o.av=a8+eh.E;o.Z=aL+eh.C;o.aX=aQ;RT true;}
RT false;}
bool dT(aC&o,CS vi&aT){int K=(int)aT.size()-1;if(K<2||K>10)RT false;int L=aT[0]+1,R=aT[K];int c_[12],hd[12],tl[12],ei[12],ej[12];ll eE[12],fV[12];
bitset<ai>dz[12],df[12];for(int i=0;i<K;++i){int a=aT[i]+1,b=aT[i+1];c_[i]=b-a+1;if(c_[i]<=0)RT false;hd[i]=o.H[a];tl[i]=o.H[b];eE[i]=o.am[b]-o.am[a-1];
fV[i]=o.aj[b]-o.aj[a-1];ei[i]=L;ej[i]=R-c_[i]+1;dz[i].reset();df[i].reset();for(int d=0;d<c_[i];++d){int u=o.H[a+d];dz[i].set(u);df[i]|=dR[u];
ei[i]=max(ei[i],Q[u]-d);ej[i]=min(ej[i],I[u]-d);}
if(ei[i]>ej[i])RT false;
}
int a0[12];for(int i=0;i<K;++i){a0[i]=0;for(int j=0;j<K;++j){if(i!=j&&(df[i]&dz[j]).any())a0[i]|=(1<<j);}
}
ll a7=o.ag,a8=o.av;if(L>1){a7-=D[o.H[L-1]][hd[0]];a8-=F[o.H[L-1]][hd[0]];}
for(int i=0;i<K-1;++i){a7-=D[tl[i]][hd[i+1]];a8-=F[tl[i]][hd[i+1]];}
if(R<N){a7-=D[tl[K-1]][o.H[R+1]];a8-=F[tl[K-1]][o.H[R+1]];}
ll dP=0,gY=0;for(int i=0;i<K;++i){dP+=gY*fV[i];gY+=eE[i];}
ll aL=o.Z-dP;ST vi cS[12];ST bool cT=false;if(!cT){for(int m=1;m<(1<<10);++m)cS[BPC(m)].pb(m);cT=true;}
ST ll bp[1<<10];ST int cZ[1<<10];ST bC dp[1<<10][10],aY[1<<10][10];int aE=(1<<K)-1;bp[0]=0;cZ[0]=0;for(int m=1;m<=aE;++m){int eR=BCZ(m);
int pm=m^(1<<eR);bp[m]=bp[pm]+eE[eR];cZ[m]=cZ[pm]+c_[eR];}
CS db bh=-1e18;for(int m=0;m<=aE;++m){for(int l=0;l<K;++l){dp[m][l].bg=bh;aY[m][l].C=B+1;}
}
bool aH=(o.Z>(ll)(0.85*(db)B));for(int i=0;i<K;++i){if(a0[i]==0&&ei[i]<=L&&L<=ej[i]){ll g0=(L>1)?D[o.H[L-1]][hd[i]]:0;ll e0=(L>1)?F[o.H[L-1]][hd[i]]:0;
if(aL<=B){db v0=o.Y(a7+g0,a8+e0,aL);dp[1<<i][i]={v0,g0,e0,0,-1}
;if(aH)aY[1<<i][i]={v0,g0,e0,0,-1}
;}
}
}
for(int t=1;t<K;++t){bool dn=(t==K-1&&R<N);for(int m:cS[t]){if(m>aE)break;ll mO=bp[m];int s=L+cZ[m];for(int af=0;af<K;++af){if(!((m>>af)&1))CN;
CS bC&aJ=dp[m][af];if(aJ.bg>bh*0.5){for(int J=0;J<K;++J){if((m>>J)&1)CN;if(s<ei[J]||s>ej[J]||(a0[J]&m)!=a0[J])CN;ll nC=aJ.C+mO*fV[J];
if(aL+nC>B)CN;
ll nG=aJ.G+D[tl[af]][hd[J]]+(dn?D[tl[J]][o.H[R+1]]:0);ll nE=aJ.E+F[tl[af]][hd[J]]+(dn?F[tl[J]][o.H[R+1]]:0);db nv=o.Y(a7+nG,a8+nE,aL+nC);
int nm=m|(1<<J);if(nv>dp[nm][J].bg)dp[nm][J]={nv,nG,nE,nC,(int8_t)af}
;}
}
if(aH){CS bC&bJ=aY[m][af];if(bJ.C<=B){for(int J=0;J<K;++J){if((m>>J)&1)CN;if(s<ei[J]||s>ej[J]||(a0[J]&m)!=a0[J])CN;ll nC=bJ.C+mO*fV[J];
if(aL+nC>B)CN;
ll nG=bJ.G+D[tl[af]][hd[J]]+(dn?D[tl[J]][o.H[R+1]]:0);ll nE=bJ.E+F[tl[af]][hd[J]]+(dn?F[tl[J]][o.H[R+1]]:0);int nm=m|(1<<J);if(nC<aY[nm][J].C){
db nv=o.Y(a7+nG,a8+nE,aL+nC);aY[nm][J]={nv,nG,nE,nC,(int8_t)af}
;}
}
}
}
}
}
}
db aQ=o.aX;int aN=-1;bool bR=false;for(int af=0;af<K;++af){CS bC&cb=dp[aE][af];if(cb.bg>aQ+1e-12&&aL+cb.C<=B){aQ=cb.bg;aN=af;bR=false;
}
if(aH){CS bC&cA=aY[aE][af];if(cA.C<=B&&aL+cA.C<=B&&cA.bg>aQ+1e-12){aQ=cA.bg;aN=af;bR=true;}
}
}
if(aN!=-1){int fo[12],m=aE,bd=aN;for(int t=K-1;t>=0;--t){fo[t]=bd;int dd=bR?aY[m][bd].dm:dp[m][bd].dm;m^=(1<<bd);bd=dd;}
vi d4;d4.reserve(R-L+1);for(int t=0;t<K;++t){int a=aT[fo[t]]+1,b=aT[fo[t]+1];for(int p=a;p<=b;++p)d4.pb(o.H[p]);}
for(int i=0;i<(int)d4.size();++i)o.H[L+i]=d4[i];
o.aG(L,R);CS bC&eh=bR?aY[aE][aN]:dp[aE][aN];o.ag=a7+eh.G;o.av=a8+eh.E;o.Z=aL+eh.C;o.aX=aQ;RT true;}
RT false;}
bool bw(aC&o,du&U,int b4){if(N<10)RT false;bool any=false;for(int r=0;r<b4;++r){if(ab()>=ao)break;db wR=2e-6*(db)(al+o.ag);int L=1,R=N;
if(r>=2&&N>40){int gZ=(r%3==0)?U.ac(max(40,N/2),N):U.ac(30,min(N,220));L=U.ac(1,N-gZ+1);R=L+gZ-1;}
if(R-L+1<4)CN;
V<pair<db,int>>ed;ed.reserve(R-L);int fF=(r==0)?0:(r%3);db ea=(r==0)?0.0:((fF==1)?max(2000.0,aK*1.5):max(200.0,aK*0.25));for(int k=L;k<R;++k){
db sc=(db)D[o.H[k]][o.H[k+1]]-wR*(db)F[o.H[k]][o.H[k+1]];if(ea>0.0)sc+=U.ar()*ea;ed.pb({sc,k}
);}
sort(ed.begin(),ed.end());int gp=min((fF==2&&(int)ed.size()>=7)?7:9,(int)ed.size());vi aT;aT.reserve(12);aT.pb(L-1);for(int i=0;i<gp;++i)aT.pb(ed[i].second);
aT.pb(R);sort(aT.begin(),aT.end());aT.erase(unique(aT.begin(),aT.end()),aT.end());if(fF==2&&(int)aT.size()<11){int dZ=-1,eF=3;for(int i=0;i+1<(int)aT.size();++i){
int c_=aT[i+1]-aT[i];if(c_>eF){eF=c_;dZ=i;}
}
if(dZ!=-1){int a=aT[dZ]+1,b=aT[dZ+1];aT.pb(U.ac(a,b-1));if((int)aT.size()<11&&b-a>=4)aT.pb(U.ac(a,b-1));sort(aT.begin(),aT.end());
aT.erase(unique(aT.begin(),aT.end()),aT.end());}
}
if(dT(o,aT))any=true;
}
RT any;}
bool bA(aC&o,du&U,int b4){if(N<12)RT false;bool any=false;db wR=2e-6*(db)(al+o.ag);for(int r=0;r<b4;++r){if(ab()>=ao)break;vi S;int cU=r%7;
if(cU==0){V<pair<db,int>>bZ;bZ.reserve(N-1);for(int k=1;k<N;++k){db sc=(db)D[o.H[k]][o.H[k+1]]-wR*(db)F[o.H[k]][o.H[k+1]];bZ.pb({sc+U.ar()*2000.0,k}
);}
sort(bZ.begin(),bZ.end());int k1=bZ[0].second;int a1=max(1,min(N-4,k1-2)),a2=-1;for(int i=1;i<(int)bZ.size();++i){int c2=max(1,min(N-4,bZ[i].second-2));
if(c2>a1+5||a1>c2+5){a2=c2;break;}
}
if(a2==-1)CN;
if(a1>a2)swap(a1,a2);
for(int t=0;t<5;++t)S.pb(a1+t);
for(int t=0;t<5;++t)S.pb(a2+t);
}
EI(cU==1){int a1=U.ac(1,N-10),a2=U.ac(a1+6,N-4);for(int t=0;t<5;++t)S.pb(a1+t);for(int t=0;t<5;++t)S.pb(a2+t);}
EI(cU==2){int p1=U.ac(1,N),u=o.H[p1];if(X[u].empty())CN;int y=X[u][U.aq(min(6,(int)X[u].size()))];int p2=o.aI[y];int a1=max(1,min(N-4,p1-2)),a2=max(1,min(N-4,p2-2));
if(abs(a1-a2)<=5)CN;
if(a1>a2)swap(a1,a2);
for(int t=0;t<5;++t)S.pb(a1+t);
for(int t=0;t<5;++t)S.pb(a2+t);
}
EI(cU==3){char a9[ai]={}
;vi aU;for(int t=0;t<50&&(int)aU.size()<5;++t){int p=U.ac(1,N-1);if(a9[p]||a9[p+1]||(p>1&&a9[p-1])||(p+2<=N&&a9[p+2]))CN;a9[p]=a9[p+1]=1;
aU.pb(p);}
if((int)aU.size()<2)CN;
sort(aU.begin(),aU.end());for(int p:aU){S.pb(p);S.pb(p+1);}
}
EI(cU==4){char a9[ai]={}
;vi aU;for(int t=0;t<50&&(int)aU.size()<3;++t){int a=U.ac(1,N-2);if(a9[a]||a9[a+1]||a9[a+2]||(a>1&&a9[a-1])||(a+3<=N&&a9[a+3]))CN;
a9[a]=a9[a+1]=a9[a+2]=1;aU.pb(a);}
if((int)aU.size()<2)CN;
sort(aU.begin(),aU.end());for(int a:aU){S.pb(a);S.pb(a+1);S.pb(a+2);}
}
EI(cU==5){int fW=1,fX=N;db be=-1e30,bl=-1e30;for(int t=0;t<24;++t){int p=U.ac(1,N),u=o.H[p];db cs=(db)O[u]*b8-da*(db)aB[u];db es=cs*(db)(N-p);
db ls=-cs*(db)(p-1);if(es>be){be=es;fW=p;}
if(ls>bl){bl=ls;fX=p;}
}
int a1=max(1,min(N-4,fW-2)),a2=max(1,min(N-4,fX-2));if(abs(a1-a2)<=5)CN;if(a1>a2)swap(a1,a2);for(int t=0;t<5;++t)S.pb(a1+t);for(int t=0;t<5;++t)S.pb(a2+t);
}
else{int p1=U.ac(1,max(1,N-3));char a9[ai]={}
;for(int t=0;t<4;++t){S.pb(p1+t);a9[p1+t]=1;}
for(int t=0;t<4&&(int)S.size()<10;++t){int u=o.H[p1+t];if(!X[u].empty()){int y=X[u][U.aq(min(5,(int)X[u].size()))];int q=o.aI[y];if(!a9[q]){
S.pb(q);a9[q]=1;}
}
if((int)S.size()<10&&!ap[u].empty()){int y=ap[u][U.aq(min(5,(int)ap[u].size()))];int q=o.aI[y];if(!a9[q]){S.pb(q);a9[q]=1;}
}
}
while((int)S.size()<10&&(int)S.size()<N){int q=U.ac(1,N);if(!a9[q]){S.pb(q);a9[q]=1;}
}
sort(S.begin(),S.end());}
if(bc(o,S)){any=true;wR=2e-6*(db)(al+o.ag);}
}
RT any;}
bool dg(aC&o,du&U,int b4){if(N<12)RT false;bool any=false;aC hj=o;for(int r=0;r<b4;++r){if(ab()>=ao)break;int p=U.ac(1,N),x=o.H[p];
int lo=Q[x],hi=I[x];for(int u:a4[x])lo=max(lo,o.aI[u]+1);for(int v:as[x])hi=min(hi,o.aI[v]-1);if(lo>=hi)CN;int q=p;int bW=r&3;if(bW==0&&!X[x].empty()){
int y=X[x][U.aq(min(6,(int)X[x].size()))];int py=o.aI[y];q=(py>p)?(py-1):py;}
EI(bW==1&&!ap[x].empty()){int y=ap[x][U.aq(min(6,(int)ap[x].size()))];int py=o.aI[y];q=(py<p)?(py+1):py;}
EI(bW==2){db cs=(db)O[x]*b8-da*(db)aB[x];q=(cs>0)?U.ac(max(lo,(p+hi)/2),hi):U.ac(lo,min(hi,(lo+p)/2));}
else{q=U.ac(lo,hi);}
if(q<lo||q>hi||abs(q-p)<=3)CN;
int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;if(!au(o,l1,r1,r2))CN;ll dG,dE,dC;o.aa(l1,r1,r2,dG,dE,dC);o.ak(l1,r1,r2,dG,dE,dC);vi S;
int a1=(q>p)?max(1,min(N-3,p-2)):max(1,min(N-3,p-1));int a2=max(1,min(N-4,q-2));for(int t=0;t<4;++t)S.pb(a1+t);for(int t=0;t<5;++t)S.pb(a2+t);
sort(S.begin(),S.end());S.erase(unique(S.begin(),S.end()),S.end());if(o.Z>B)o.aX=-1e18;bc(o,S);if(o.Z<=B&&o.aX>hj.aX+1e-12){hj=o;any=true;
}
else{o=hj;}
}
RT any;}
bool cJ(aC&o,int hk,int gJ){if(N<2)RT false;bool any=false;int W=min(hk,N);vi aU;for(int a=1;a<=N-W+1;a+=gJ)aU.pb(a);if(!aU.empty()&&aU.back()!=N-W+1)aU.pb(N-W+1);
for(int a:aU){if(ab()>=ao)break;vi S(W);iota(S.begin(),S.end(),a);if(bc(o,S))any=true;}
RT any;}
struct co{db bg;ll G,E,C;int8_t g1;}
;bool cB(aC&o,CS vi&S){int K=(int)S.size();if(K<2)RT false;int aE=(1<<K)-1;int az[16]={}
;char aS[ai]={}
;for(int i=0;i<K;++i){az[i]=o.H[S[i]];aS[S[i]]=1;}
ll a7=o.ag,a8=o.av;for(int t=0;t<K;++t){int p=S[t],u=az[t];if(p>1){a7-=D[o.H[p-1]][u];a8-=F[o.H[p-1]][u];}
if(p<N){a7-=D[u][o.H[p+1]];a8-=F[u][o.H[p+1]];}
}
ll bt[ai],bu[ai];bt[0]=0;for(int k=1;k<=N;++k)bt[k]=bt[k-1]+(aS[k]?0:O[o.H[k]]);bu[N+1]=0;for(int k=N;k>=1;--k)bu[k]=bu[k+1]+(aS[k]?0:aB[o.H[k]]);
ll bv=0,cw=0;for(int t=0;t<K;++t){int p=S[t],u=az[t];bv+=aB[u]*bt[p-1]+O[u]*bu[p+1]+cw*aB[u];cw+=O[u];}
ll aL=o.Z-bv;int a0[16];bool bQ[16][16];ll eT[16][16],eU[16][16],cn[16][16];for(int i=0;i<K;++i){int u=az[i];a0[i]=0;for(int j=0;j<K;++j)if(i!=j&&dR[u].test(az[j]))a0[i]|=(1<<j);
int ef=Q[u],eg=I[u];for(int a:a4[u])if(!aS[o.aI[a]])ef=max(ef,o.aI[a]+1);for(int v:as[u])if(!aS[o.aI[v]])eg=min(eg,o.aI[v]-1);for(int t=0;t<K;++t){
int p=S[t];bQ[i][t]=(ef<=p&&p<=eg);if(bQ[i][t]){ll g=0,e=0;if(p>1){g+=D[o.H[p-1]][u];e+=F[o.H[p-1]][u];}
if(p<N){g+=D[u][o.H[p+1]];e+=F[u][o.H[p+1]];}
eT[i][t]=g;eU[i][t]=e;cn[i][t]=aB[u]*bt[p-1]+O[u]*bu[p+1];}
}
}
ST ll bp[1<<14];ST co dp[1<<14],aY[1<<14];bp[0]=0;for(int m=1;m<=aE;++m){int eR=BCZ(m);bp[m]=bp[m^(1<<eR)]+O[az[eR]];}
CS db bh=-1e18;for(int m=0;m<=aE;++m){dp[m].bg=bh;aY[m].C=B+1;}
dp[0]={o.Y(a7,a8,aL),0,0,0,-1}
;bool aH=(o.Z>(ll)(0.85*(db)B));if(aH)aY[0]={dp[0].bg,0,0,0,-1}
;for(int m=0;m<aE;++m){int t=BPC(m);ll mO=bp[m];if(dp[m].bg>bh*0.5){CS co&aJ=dp[m];for(int J=0;J<K;++J){if((m>>J)&1)CN;if(!bQ[J][t]||(a0[J]&m)!=a0[J])CN;
ll nC=aJ.C+cn[J][t]+mO*aB[az[J]];if(aL+nC>B)CN;ll nG=aJ.G+eT[J][t],nE=aJ.E+eU[J][t];db nv=o.Y(a7+nG,a8+nE,aL+nC);int nm=m|(1<<J);if(nv>dp[nm].bg)dp[nm]={
nv,nG,nE,nC,(int8_t)J}
;}
}
if(aH&&aY[m].C<=B){CS co&bJ=aY[m];for(int J=0;J<K;++J){if((m>>J)&1)CN;if(!bQ[J][t]||(a0[J]&m)!=a0[J])CN;ll nC=bJ.C+cn[J][t]+mO*aB[az[J]];
if(aL+nC>B)CN;
ll nG=bJ.G+eT[J][t],nE=bJ.E+eU[J][t];int nm=m|(1<<J);if(nC<aY[nm].C){db nv=o.Y(a7+nG,a8+nE,aL+nC);aY[nm]={nv,nG,nE,nC,(int8_t)J}
;}
}
}
}
bool bR=false;db b7=o.aX;if(dp[aE].bg>b7+1e-12&&aL+dp[aE].C<=B){b7=dp[aE].bg;bR=false;}
if(aH&&aY[aE].C<=B&&aL+aY[aE].C<=B&&aY[aE].bg>b7+1e-12){b7=aY[aE].bg;bR=true;}
if(b7>o.aX+1e-12){int cc[16],m=aE;for(int t=K-1;t>=0;--t){int pk=bR?aY[m].g1:dp[m].g1;cc[t]=az[pk];m^=(1<<pk);}
for(int t=0;t<K;++t)o.H[S[t]]=cc[t];
o.aG(S[0],S[K-1]);CS co&eh=bR?aY[aE]:dp[aE];o.ag=a7+eh.G;o.av=a8+eh.E;o.Z=aL+eh.C;o.aX=b7;RT true;}
RT false;}
bool bD(aC&o,du&U,int b4,int hl=13){if(N<4)RT false;bool any=false;int K=min(hl,(N+1)/2);if(K<2)RT false;db wR=2e-6*(db)(al+o.ag);
for(int r=0;r<b4;++r){if(ab()>=ao)break;vi S;char dq[ai]={}
;auto bX=[&](int p){if(p<1||p>N||dq[p]||(int)S.size()>=K)RT;S.pb(p);dq[p]=1;if(p>1)dq[p-1]=1;if(p<N)dq[p+1]=1;}
;int cU=r%5;if(cU==0){V<pair<db,int>>bZ;bZ.reserve(N);for(int p=1;p<=N;++p){int u=o.H[p],ga=0;db sc=0.0;if(p>1){sc+=(db)D[o.H[p-1]][u]-wR*(db)F[o.H[p-1]][u];
ga++;}
if(p<N){sc+=(db)D[u][o.H[p+1]]-wR*(db)F[u][o.H[p+1]];ga++;}
bZ.pb({sc/max(1,ga)+U.ar()*500.0,p}
);}
sort(bZ.begin(),bZ.end());for(auto&pr:bZ){bX(pr.second);if((int)S.size()==K)break;}
}
EI(cU==1&&N>=2*K){int hm=U.ac(1,N-2*K+2);for(int t=0;t<K;++t)S.pb(hm+2*t);}
EI(cU==2){int p0=U.ac(1,N),u=o.H[p0];bX(p0);int fx=min(8,(int)X[u].size());for(int j=0;j<fx;++j){int q=o.aI[X[u][j]];if(q>1)bX(q-1);
}
fx=min(8,(int)ap[u].size());for(int j=0;j<fx;++j){int q=o.aI[ap[u][j]];if(q<N)bX(q+1);}
for(int t=0;t<40&&(int)S.size()<K;++t)bX(U.ac(1,N));
for(int p=1;p<=N&&(int)S.size()<K;++p)bX(p);
}
EI(cU==3){vi ek(N);iota(ek.begin(),ek.end(),1);shuffle(ek.begin(),ek.end(),mt19937_64(U.e9()));for(int p:ek){bX(p);if((int)S.size()==K)break;
}
}
else{V<pair<db,int>>em;em.reserve(N);db fG=(db)max(1,N-1);for(int p=1;p<=N;++p){int u=o.H[p];db fH=(db)(p-1)/fG-0.5;db cs=(db)O[u]*b8-da*(db)aB[u];
db gK=-fH*cs*(0.7+0.6*U.ar());em.pb({gK,p}
);}
sort(em.rbegin(),em.rend());for(auto&pr:em){bX(pr.second);if((int)S.size()==K)break;}
}
sort(S.begin(),S.end());if(cB(o,S)){any=true;wR=2e-6*(db)(al+o.ag);}
}
RT any;}
bool dU(aC&o){if(N<6)RT false;bool any=false;db wR=2e-6*(db)(al+o.ag);auto dA=[&](int l1,int r1,int r2)->bool{if(l1<1||l1>r1||r1>=r2||r2>N)RT false;
ll dG,dE,dC;o.aa(l1,r1,r2,dG,dE,dC);if(o.Z+dC>B)RT false;db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no<=o.aX+1e-12)RT false;if(!au(o,l1,r1,r2))RT false;
o.ak(l1,r1,r2,dG,dE,dC);RT true;}
;for(int p1=1;p1<=N-2;++p1){if(ab()>=ao)RT any;int a1=o.H[p1],b1=o.H[p1+1];int fI=min(24,(int)X[a1].size()),hn=min(24,(int)ap[b1].size());
for(int i=0;i<fI;++i){int p2=o.aI[X[a1][i]]-1;if(p2<=p1)CN;for(int j=0;j<hn;++j){int p3=o.aI[ap[b1][j]];if(p3>p2&&dA(p1+1,p2,p3)){
any=true;goto gu;}
}
int gv=o.H[p2];int fJ=min(24,(int)X[gv].size());for(int j=0;j<fJ;++j){int p3=o.aI[X[gv][j]]-1;if(p3>p2&&dA(p1+1,p2,p3)){any=true;goto gu;
}
}
}
gu:;}
for(int p2=2;p2<=N-1;++p2){if(ab()>=ao)RT any;int gv=o.H[p2];int fJ=min(24,(int)X[gv].size());for(int i=0;i<fJ;++i){int p3=o.aI[X[gv][i]]-1;
if(p3<=p2)CN;
int hG=o.H[p3];int cu=min(24,(int)X[hG].size());for(int j=0;j<cu;++j){int p1=o.aI[X[hG][j]]-1;if(p1>=1&&p1<p2&&dA(p1+1,p2,p3)){any=true;
goto ho;}
}
}
ho:;}
db hH=aK*0.30;for(int p1=1;p1<=N-4;++p1){if(ab()>=ao)RT any;int a1=o.H[p1];int fI=min(16,(int)X[a1].size());for(int i=0;i<fI;++i){
int q2=o.aI[X[a1][i]];int p3=q2-1;if(p3<=p1+1||q2>N-1)CN;db h3=(db)D[o.H[p3]][o.H[p1+1]]-wR*(db)F[o.H[p3]][o.H[p1+1]];db h4=(db)D[a1][o.H[p1+1]]-wR*(db)F[a1][o.H[p1+1]];
if(h3<h4-hH)CN;
int gL=min(p3-1,p1+60);for(int p2=p1+1;p2<=gL;++p2){int hp=min(16,(int)ap[o.H[p2+1]].size());for(int j=0;j<hp;++j){int p4=o.aI[ap[o.H[p2+1]][j]];
if(p4<=p3||p4>=N)CN;
ll dG=-D[a1][o.H[p1+1]]-D[o.H[p2]][o.H[p2+1]]-D[o.H[p3]][o.H[p3+1]]-D[o.H[p4]][o.H[p4+1]]+D[a1][o.H[p3+1]]+D[o.H[p4]][o.H[p2+1]]+D[o.H[p3]][o.H[p1+1]]+D[o.H[p2]][o.H[p4+1]];
ll dE=-F[a1][o.H[p1+1]]-F[o.H[p2]][o.H[p2+1]]-F[o.H[p3]][o.H[p3+1]]-F[o.H[p4]][o.H[p4+1]]+F[a1][o.H[p3+1]]+F[o.H[p4]][o.H[p2+1]]+F[o.H[p3]][o.H[p1+1]]+F[o.H[p2]][o.H[p4+1]];
ll PB=o.aj[p2]-o.aj[p1],OB=o.am[p2]-o.am[p1];ll PC=o.aj[p3]-o.aj[p2],OC=o.am[p3]-o.am[p2];ll PD=o.aj[p4]-o.aj[p3],OD=o.am[p4]-o.am[p3];
ll dC=(OD*(PC+PB)+OC*PB)-(OB*(PC+PD)+OC*PD);if(o.Z+dC>B)CN;db no=o.Y(o.ag+dG,o.av+dE,o.Z+dC);if(no<=o.aX+1e-12)CN;int L[3]={p1+1,p2+1,p3+1}
,Rr[3]={p2,p3,p4}
,fo[3]={2,1,0}
;int hI=p1+1;bool ok=true;for(int t=0;t<3&&ok;++t){int b=fo[t];for(int k=L[b];k<=Rr[b];++k){int np=hI+(k-L[b]),v=o.H[k];if(np<Q[v]||np>I[v]){
ok=false;break;}
}
hI+=Rr[b]-L[b]+1;}
if(!ok)CN;
if(M>0){bitset<ai>dM;for(int t=0;t<3&&ok;++t){int b=fo[t];for(int k=L[b];k<=Rr[b];++k)if((cH[o.H[k]]&dM).any()){ok=false;break;}
for(int k=L[b];k<=Rr[b];++k)dM.set(o.H[k]);
}
if(!ok)CN;
}
ST int hJ[ai];int dx=0;for(int t=0;t<3;++t)for(int k=L[fo[t]];k<=Rr[fo[t]];++k)hJ[dx++]=o.H[k];for(int z=0;z<dx;++z)o.H[p1+1+z]=hJ[z];
o.aG(p1+1,p4);o.ag+=dG;o.av+=dE;o.Z+=dC;o.aX=o.Y(o.ag,o.av,o.Z);wR=2e-6*(db)(al+o.ag);any=true;goto hq;}
}
}
hq:;}
RT any;}
void dr(aC&bB,bool&eV){if(N>16)RT;int aE=(1<<N)-1;vi ez(N,0);for(int i=0;i<N;++i)for(int j=0;j<N;++j)if(i!=j&&dR[i+1].test(j+1))ez[i]|=(1<<j);
V<ll>fK(1<<N,0);for(int m=1;m<=aE;++m){int b=BCZ(m);fK[m]=fK[m^(1<<b)]+O[b+1];}
struct EN{db bg;ll G,E,C;int8_t dm;uint8_t pc;}
;V<EN>dp((size_t)(1<<N)*N,{-1e18,0,0,B+1,-1,0}
);V<EN>fp((size_t)(1<<N)*N,{-1e18,0,0,B+1,-1,0}
);auto at=[&](V<EN>&v,int m,int l)->EN&{RT v[(size_t)m*N+l];}
;V<V<int>>cS(N+1);for(int m=1;m<=aE;++m)cS[BPC(m)].pb(m);for(int i=0;i<N;++i){if(ez[i]==0&&Q[i+1]<=1&&1<=I[i+1]&&C0<=B){db v0=bB.Y(0,0,C0);
at(dp,1<<i,i)={v0,0,0,C0,-1,0}
;at(fp,1<<i,i)={v0,0,0,C0,-1,0}
;}
}
for(int t=1;t<N;++t){int fY=t+1;for(int m:cS[t]){ll mO=fK[m];for(int af=0;af<N;++af){if(!((m>>af)&1))CN;EN aJ=at(dp,m,af);if(aJ.C<=B){
for(int J=0;J<N;++J){if((m>>J)&1)CN;if(fY<Q[J+1]||fY>I[J+1]||(ez[J]&m)!=ez[J])CN;ll nC=aJ.C+mO*aB[J+1];if(nC>B)CN;ll nG=aJ.G+D[af+1][J+1],nE=aJ.E+F[af+1][J+1];
db nv=bB.Y(nG,nE,nC);int nm=m|(1<<J);if(nv>at(dp,nm,J).bg)at(dp,nm,J)={nv,nG,nE,nC,(int8_t)af,0}
;if(nC<at(fp,nm,J).C)at(fp,nm,J)={nv,nG,nE,nC,(int8_t)af,0}
;}
}
EN bJ=at(fp,m,af);if(bJ.C<=B&&(bJ.C!=aJ.C||fabs(bJ.bg-aJ.bg)>1e-12)){for(int J=0;J<N;++J){if((m>>J)&1)CN;if(fY<Q[J+1]||fY>I[J+1]||(ez[J]&m)!=ez[J])CN;
ll nC=bJ.C+mO*aB[J+1];if(nC>B)CN;ll nG=bJ.G+D[af+1][J+1],nE=bJ.E+F[af+1][J+1];db nv=bB.Y(nG,nE,nC);int nm=m|(1<<J);if(nv>at(dp,nm,J).bg)at(dp,nm,J)={
nv,nG,nE,nC,(int8_t)af,1}
;if(nC<at(fp,nm,J).C)at(fp,nm,J)={nv,nG,nE,nC,(int8_t)af,1}
;}
}
}
}
}
db bo=-1e18;int bl=-1;bool uc=false;for(int af=0;af<N;++af){EN c1=at(dp,aE,af);if(c1.C<=B&&c1.bg>bo){bo=c1.bg;bl=af;uc=false;}
EN c2=at(fp,aE,af);if(c2.C<=B&&c2.bg>bo){bo=c2.bg;bl=af;uc=true;}
}
if(bl!=-1){eV=true;int m=aE,cl=bl;for(int t=N;t>=1;--t){bB.H[t]=cl+1;EN&nd=uc?at(fp,m,cl):at(dp,m,cl);m^=(1<<cl);cl=nd.dm;uc=(nd.pc!=0);
}
bB.bF();}
}
bool cV(aC&o,CS V<pair<int,int>>&gw,CS vi&eA,bool cC=false){V<pair<int,int>>bi=gw;sort(bi.begin(),bi.end());int K=(int)bi.size();if(K<1||K>7)RT false;
if(cC&&K>5)cC=false;
int en=0;for(auto&sg:bi)en+=sg.second-sg.first+1;int bf=N-en;vi aD;aD.reserve(bf+1);aD.pb(0);V<char>fZ(N+1,0);for(auto&sg:bi)for(int p=sg.first;p<=sg.second;++p)fZ[p]=1;
for(int p=1;p<=N;++p)if(!fZ[p])aD.pb(o.H[p]);
vi cK=eA;sort(cK.begin(),cK.end());cK.erase(unique(cK.begin(),cK.end()),cK.end());int cd=(int)cK.size();if(cd==0||cd>16)RT false;int bY=cC?2:1;
int bz=K*bY;int c3[16],c4[16],cW[8],eW[16],eX[16];bool d0[16];ll gx[8],fL[8],eo[16],ep[16],eq[16];bitset<ai>gy[8],f0[8],gz[8];ll c8=0;
for(int i=0;i<K;++i){int L=bi[i].first,R=bi[i].second;cW[i]=R-L+1;gx[i]=o.aj[R]-o.aj[L-1];fL[i]=o.am[R]-o.am[L-1];gy[i].reset();f0[i].reset();
gz[i].reset();int f=i*bY;c3[f]=o.H[L];c4[f]=o.H[R];d0[f]=true;eo[f]=0;ep[f]=0;eq[f]=0;int lo=1,hi=N;ll gA=0;for(int t=0;t<cW[i];++t){
int u=o.H[L+t];gy[i].set(u);f0[i]|=dR[u];gz[i]|=cH[u];lo=max(lo,Q[u]-t);hi=min(hi,I[u]-t);c8+=aB[u]*L0+eL[u]*O[u];eq[f]+=gA*aB[u];
gA+=O[u];if(t>0){int pu=o.H[L+t-1];eo[f]+=D[pu][u];ep[f]+=F[pu][u];}
}
eW[f]=lo;eX[f]=hi;if(cC){int rv=f+1;if(cW[i]<=1){d0[rv]=false;}
else{bool f3=true;int gM=1,gN=N;ll g2=0;eo[rv]=0;ep[rv]=0;eq[rv]=0;c3[rv]=o.H[R];c4[rv]=o.H[L];bitset<ai>eG;for(int t=0;t<cW[i];++t){
int u=o.H[R-t];if((cH[u]&eG).any()){f3=false;break;}
eG.set(u);gM=max(gM,Q[u]-t);gN=min(gN,I[u]-t);eq[rv]+=g2*aB[u];g2+=O[u];if(t>0){int pu=o.H[R-t+1];eo[rv]+=D[pu][u];ep[rv]+=F[pu][u];
}
}
d0[rv]=f3&&(gM<=gN);eW[rv]=gM;eX[rv]=gN;}
}
}
int ez[8]={}
,er[8],eH[8];for(int i=0;i<K;++i){for(int j=0;j<K;++j)if(i!=j&&(f0[i]&gy[j]).any())ez[i]|=(1<<j);int fg=0,lg=bf;for(int dB=1;dB<=bf;++dB){
int u=aD[dB];if(f0[i].test(u))fg=max(fg,dB);if(gz[i].test(u)&&dB-1<lg)lg=dB-1;}
er[i]=fg;eH[i]=lg;}
ll gO[ai],gP[ai];gO[0]=0;for(int j=1;j<=bf;++j)gO[j]=gO[j-1]+O[aD[j]];gP[bf+1]=0;for(int j=bf;j>=1;--j)gP[j]=gP[j+1]+aB[aD[j]];ll eY=0,eZ=0,e1=c8,gA=0;
for(int j=1;j<=bf;++j){int u=aD[j];e1+=aB[u]*L0+eL[u]*O[u]+gA*aB[u];gA+=O[u];if(j>1){eY+=D[aD[j-1]][u];eZ+=F[aD[j-1]][u];}
}
for(int gi=0;gi<cd;++gi){int g=cK[gi];if(g>0&&g<bf){eY-=D[aD[g]][aD[g+1]];eZ-=F[aD[g]][aD[g+1]];}
}
int aE=(1<<K)-1;int dh[128]={}
;ll fK[128]={}
;for(int m=1;m<=aE;++m){int b=BCZ(m);dh[m]=dh[m^(1<<b)]+cW[b];fK[m]=fK[m^(1<<b)]+fL[b];}
int cp[18],cq[18];for(int s=0;s<=cd;++s){int hK=(s==0)?1:(cK[s-1]+1),hL=(s==cd)?bf:cK[s];int mn=0,mx=en;for(int j=hK;j<=hL;++j){mn=max(mn,Q[aD[j]]-j);
mx=min(mx,I[aD[j]]-j);}
cp[s]=mn;cq[s]=mx;}
CS db bh=-1e18;struct d3{db bg;ll G,E,C;int8_t dm;}
;ST d3 dp[17][128][11];for(int s=0;s<=cd;++s)for(int m=0;m<=aE;++m)for(int l=0;l<=bz;++l)dp[s][m][l]={bh,0,0,B+1,-1}
;if(0<cp[0]||0>cq[0]||e1>B)RT false;dp[0][0][bz]={o.Y(eY,eZ,e1),eY,eZ,e1,-1}
;for(int ce=0;ce<cd;++ce){int g=cK[ce];vi cD;cD.reserve(1<<K);for(int m=0;m<=aE;++m)if(dh[m]>=cp[ce]&&dh[m]<=cq[ce])cD.pb(m);for(int t=0;t<K;++t){
for(int m:cD){if(BPC(m)!=t)CN;ll mO=fK[m];int g3=g+dh[m]+1;for(int af=0;af<=bz;++af){if(af<bz&&!((m>>(af/bY))&1))CN;if(af==bz&&t>0&&ce==0)CN;
CS d3&aJ=dp[ce][m][af];if(aJ.bg<=bh*0.5)CN;for(int J=0;J<K;++J){if((m>>J)&1)CN;if(g<er[J]||g>eH[J]||(ez[J]&m)!=ez[J])CN;ll gQ=aJ.C+gx[J]*(gO[g]+mO)+fL[J]*gP[g+1];
for(int d=0;d<bY;++d){int dV=J*bY+d;if(!d0[dV]||g3<eW[dV]||g3>eX[dV])CN;ll nC=gQ+eq[dV];if(nC>B)CN;ll nG=aJ.G+eo[dV],nE=aJ.E+ep[dV];
if(af<bz){nG+=D[c4[af]][c3[dV]];nE+=F[c4[af]][c3[dV]];}
EI(g>0){nG+=D[aD[g]][c3[dV]];nE+=F[aD[g]][c3[dV]];}
int nm=m|(1<<J);db nv=o.Y(nG,nE,nC);if(nv>dp[ce][nm][dV].bg)dp[ce][nm][dV]={nv,nG,nE,nC,(int8_t)af}
;}
}
}
}
}
int e2=ce+1;for(int m=0;m<=aE;++m){if(dh[m]<cp[e2]||dh[m]>cq[e2])CN;for(int af=0;af<=bz;++af){CS d3&aJ=dp[ce][m][af];if(aJ.bg<=bh*0.5)CN;
ll nG=aJ.G,nE=aJ.E;if(af<bz){if(g<bf){nG+=D[c4[af]][aD[g+1]];nE+=F[c4[af]][aD[g+1]];}
}
EI(g>0&&g<bf){nG+=D[aD[g]][aD[g+1]];nE+=F[aD[g]][aD[g+1]];}
db nv=o.Y(nG,nE,aJ.C);if(nv>dp[e2][m][bz].bg)dp[e2][m][bz]={nv,nG,nE,aJ.C,(int8_t)af}
;}
}
}
CS d3&b3=dp[cd][aE][bz];if(b3.C<=B&&b3.bg>o.aX+1e-12){V<V<int>>f4(cd);int m=aE,et=cd,bd=bz;while(et>0){bd=dp[et][m][bd].dm;et--;vi ds;
while(bd<bz){ds.pb(bd);int pl=dp[et][m][bd].dm;m^=(1<<(bd/bY));bd=pl;}
reverse(ds.begin(),ds.end());f4[et]=move(ds);}
int eu=0,gi=0;ST int ev[ai];for(int p=1;p<=N;++p)ev[p]=o.H[p];for(int j=0;j<=bf;++j){if(j>0)o.H[++eu]=aD[j];if(gi<cd&&cK[gi]==j){for(int id:f4[gi]){
int ci=id/bY,d=id%bY;if(d==0){for(int p=bi[ci].first;p<=bi[ci].second;++p)o.H[++eu]=ev[p];}
else{for(int p=bi[ci].second;p>=bi[ci].first;--p)o.H[++eu]=ev[p];}
}
gi++;}
}
o.bF();RT true;}
RT false;}
bool c9(aC&o,du&U,int b4){if(N<14)RT false;bool any=false;db wR=2e-6*(db)(al+o.ag);for(int r=0;r<b4;++r){if(ab()>=ao)break;int bW=r%5;
bool dt=false;V<pair<int,int>>bi;V<char>aV(N+1,0);if(bW<4){int K=min(7,max(4,N/4));vi rp;if(bW==0){V<pair<db,int>>bZ;bZ.reserve(N-1);
for(int p=1;p<N;++p)bZ.pb({(db)D[o.H[p]][o.H[p+1]]-wR*(db)F[o.H[p]][o.H[p+1]]+U.ar()*2500.0,p}
);sort(bZ.begin(),bZ.end());for(auto&pr:bZ){int p=pr.second+U.aq(2);if(!aV[p]){aV[p]=1;rp.pb(p);}
if((int)rp.size()>=K)break;
}
}
EI(bW==1){V<pair<db,int>>bZ;bZ.reserve(N);for(int p=1;p<=N;++p){int u=o.H[p];db sc=(p>1?(db)D[o.H[p-1]][u]-wR*(db)F[o.H[p-1]][u]:0.0)+(p<N?(db)D[u][o.H[p+1]]-wR*(db)F[u][o.H[p+1]]:0.0)-(p>1&&p<N?(db)D[o.H[p-1]][o.H[p+1]]-wR*(db)F[o.H[p-1]][o.H[p+1]]:0.0);
bZ.pb({sc+U.ar()*2500.0,p}
);}
sort(bZ.begin(),bZ.end());for(auto&pr:bZ){rp.pb(pr.second);if((int)rp.size()>=K)break;}
}
EI(bW==2){int p0=U.ac(1,N);aV[p0]=1;rp.pb(p0);int u=o.H[p0];for(int j=0;j<min(6,(int)X[u].size())&&(int)rp.size()<K;++j){int q=o.aI[X[u][j]];
if(!aV[q]){aV[q]=1;rp.pb(q);}
}
while((int)rp.size()<K){int q=U.ac(1,N);if(!aV[q]){aV[q]=1;rp.pb(q);}
}
}
else{db fG=(db)max(1,N-1);V<pair<db,int>>em;em.reserve(N);for(int p=1;p<=N;++p){int u=o.H[p];db fH=(db)(p-1)/fG-0.5;db cs=(db)O[u]*b8-da*(db)aB[u];
em.pb({-fH*cs*(0.7+0.6*U.ar()),p}
);}
sort(em.rbegin(),em.rend());for(auto&pr:em){rp.pb(pr.second);if((int)rp.size()>=K)break;}
}
sort(rp.begin(),rp.end());for(int p:rp){if(!bi.empty()&&bi.back().second+1==p)bi.back().second=p;else bi.pb({p,p}
);}
}
else{dt=(aW<0.35);int K=dt?min(5,max(3,N/6)):min(6,max(4,N/5));V<pair<db,int>>fq;fq.reserve(N-1);for(int p=1;p<N;++p)fq.pb({(db)D[o.H[p]][o.H[p+1]]-wR*(db)F[o.H[p]][o.H[p+1]]+U.ar()*max(2000.0,aK*0.6),p}
);sort(fq.begin(),fq.end());int fw=0;for(auto&pr:fq){if(++fw>35||(int)bi.size()>=K)break;int hM=pr.second,c_=U.ac(1,min(8,max(1,N/15)));
int L=U.aq(2)?hM+1:max(1,hM-c_+1),R=min(N,L+c_-1);bool ok=true;for(int p=max(1,L-1);p<=min(N,R+1);++p)if(aV[p]){ok=false;break;}
if(!ok)CN;
for(int p=L;p<=R;++p)aV[p]=1;
bi.pb({L,R}
);}
if((int)bi.size()<2)CN;
sort(bi.begin(),bi.end());}
fill(aV.begin(),aV.end(),0);for(auto&sg:bi)for(int p=sg.first;p<=sg.second;++p)aV[p]=1;int bf=0;vi eI(N+2,0),aD(1,0);for(int p=1;p<=N;++p){
if(!aV[p]){bf++;aD.pb(o.H[p]);}
eI[p]=bf;}
vi aZ;V<char>gB(bf+1,0);for(auto&sg:bi){int g=eI[sg.first];if(!gB[g]){gB[g]=1;aZ.pb(g);}
}
V<pair<db,int>>gf;gf.reserve(bf+1);for(int g=0;g<=bf;++g){if(gB[g])CN;db c5=-1e18;int pL=(g>0)?aD[g]:0,pR=(g<bf)?aD[g+1]:0;db g4=(pL&&pR)?((db)D[pL][pR]-wR*(db)F[pL][pR]):0.0;
for(auto&sg:bi){int hd=o.H[sg.first],tl=o.H[sg.second];if((!pL||!cH[pL].test(hd))&&(!pR||!cH[tl].test(pR))){db gC=(pL?((db)D[pL][hd]-wR*(db)F[pL][hd]):0.0)+(pR?((db)D[tl][pR]-wR*(db)F[tl][pR]):0.0)-g4;
if(gC>c5)c5=gC;
}
if(dt&&sg.first<sg.second&&(!pL||!cH[pL].test(tl))&&(!pR||!cH[hd].test(pR))){db gC=(pL?((db)D[pL][tl]-wR*(db)F[pL][tl]):0.0)+(pR?((db)D[hd][pR]-wR*(db)F[hd][pR]):0.0)-g4;
if(gC>c5)c5=gC;
}
}
if(c5>-1e17)gf.pb({c5+U.ar()*2500.0,g}
);}
sort(gf.rbegin(),gf.rend());for(int i=0;i<(int)gf.size()&&(int)aZ.size()<16;++i)aZ.pb(gf[i].second);if(cV(o,bi,aZ,dt)){any=true;wR=2e-6*(db)(al+o.ag);
}
}
RT any;}
void di(aC&bB,bool&eV){int bb[15];char a9[15];int aJ[15];for(int i=1;i<=N;++i){bb[i]=(int)a4[i].size();a9[i]=0;}
ll dz=0;CS ll ew=1500000;function<void(int,int,ll,ll,ll,ll)>dW=[&](int k,int a_,ll g,ll e,ll eE,ll g5){if(++dz>ew)RT;if(k>N){db aX=bB.Y(g,e,g5);
if(!eV||aX>bB.aX){eV=true;for(int i=1;i<=N;++i)bB.H[i]=aJ[i];bB.bF();}
RT;}
for(int u=1;u<=N;++u){if(!a9[u]&&bb[u]==0&&Q[u]<=k&&k<=I[u]){ll nc=g5+eE*aB[u];if(nc>B)CN;a9[u]=1;aJ[k]=u;for(int v:as[u])bb[v]--;
dW(k+1,u,g+(a_?D[a_][u]:0),e+(a_?F[a_][u]:0),eE+O[u],nc);for(int v:as[u])bb[v]++;a9[u]=0;if(dz>ew)RT;}
}
}
;dW(1,0,0,0,0,C0);}
void f5(aC&o,aC&b5,du&U,db eB,db cX,chrono::steady_clock::time_point bx,db fr){if(N<=1)RT;db c6=chrono::duration<db>(chrono::steady_clock::now()-bx).count();
db e3=min(fr,c6+eB);if(e3<=c6+1e-4)RT;V<db>dW;dW.reserve(400);for(int t=0;t<400;++t){int p=U.ac(1,N),q=U.ac(max(1,p-16),min(N,p+16));
if(p==q)CN;
if(p>q)swap(p,q);
if(ch(o,p,q)){ll dG,dE,dC;o.cg(p,q,dG,dE,dC);dW.pb(fabs(o.Y(o.ag+dG,o.av+dE,o.Z+dC)-o.aX));}
}
db f6=0.005;if(!dW.empty()){nth_element(dW.begin(),dW.begin()+dW.size()/2,dW.end());f6=dW[dW.size()/2];}
db gR=(N>280)?(cX*0.30):((N>100)?(cX*0.34):cX);db T0=max(5e-5,min(0.08,f6*1.5*gR));db T1=(N>100)?min(T0*0.25,2.2e-5):min(1e-5,T0*3.5e-3);
db T=T0;auto ex=[&](CS aC&s,ll g,ll e,ll c,db eC)->db{db v=s.Y(g,e,c);if(c>B)v-=eC*((db)(c-B)*cv);RT v;}
;db eC=25.0;db bN=ex(o,o.ag,o.av,o.Z,eC);ll aO=al+o.ag;db e4=(aO>0)?1.0/(db)aO:1.0;db bS=(o.Z>B)?eC*(db)(o.Z-B)*cv:0.0;db f7=2e-6*(db)aO;
int cx=0;db fM=0;for(int i=1;i<=N;++i)fM+=(I[i]-Q[i]+1);fM/=N;bool bE=(fM<90.0||cL>=0.35);db dD=0.0;auto b6=[&](int sz)->int{uint32_t a=(uint32_t)(U.e9()>>32);
uint32_t u2=(uint32_t)(((uint64_t)a*a)>>32);RT(int)(((uint64_t)u2*(uint32_t)sz)>>32);}
;auto cE=[&](ll dG,ll dE,ll dC,db&aP)->bool{ll eJ=o.Z+dC;if(bS==0.0&&aO>0&&aO+dG>0){db h5=(db)dG*e4-(db)dC*cv-2e-6*(db)dE-((eJ>B)?eC*(db)(eJ-B)*cv:0.0);
if(h5<=-18.0*T)RT false;
}
aP=(eJ>B)?eC*(db)(eJ-B)*cv:0.0;db eK;if(aO>0&&aO+dG>0){db x=(db)dG*e4;if(fabs(x)<0.05){db hN=x*(1.0-x*(0.5-x*((1.0/3.0)-0.25*x)));
eK=hN-(db)dC*cv-2e-6*(db)dE+bS-aP;}
else{eK=ex(o,o.ag+dG,o.av+dE,eJ,eC)-bN;}
}
else{eK=ex(o,o.ag+dG,o.av+dE,eJ,eC)-bN;}
if(eK>=0.0)RT true;
if(eK<=-18.0*T)RT false;
db z=-eK/T;db u=U.ar();db hO=1.0+z*(1.0+z*(0.5+z*((1.0/6.0)+z*(1.0/24.0))));if(u*hO>=1.0)RT false;RT u<exp(-z);}
;auto cF=[&](db aP){aO=al+o.ag;e4=(aO>0)?1.0/(db)aO:1.0;bS=aP;bN=o.aX-bS;f7=2e-6*(db)aO;if(o.Z<=B&&o.aX>b5.aX)b5=o;}
;auto aF=[&](int l1,int r1,int r2){ll dG,dE,dC;o.aa(l1,r1,r2,dG,dE,dC);db aP;if(!cE(dG,dE,dC,aP))RT;if(!au(o,l1,r1,r2))RT;o.ak(l1,r1,r2,dG,dE,dC);
cF(aP);}
;auto e5=[&](int a,int b){if(a>b)swap(a,b);if(a==b)RT;int x=o.H[a],y=o.H[b];if(b<Q[x]||b>I[x]||a<Q[y]||a>I[y])RT;ll dG,dE,dC;o.cg(a,b,dG,dE,dC);
db aP;if(!cE(dG,dE,dC,aP))RT;for(int v:as[x])if(o.aI[v]<=b)RT;for(int u:a4[y])if(o.aI[u]>=a)RT;o.cN(a,b,dG,dE,dC);cF(aP);}
;auto e6=[&](int a,int b){if(!dw(o,a,b))RT;ll dG,dE,dC;o.fs(a,b,dG,dE,dC);db aP;if(!cE(dG,dE,dC,aP))RT;o.d6(a,b,dG,dE,dC);cF(aP);}
;for(ll b2=0;;++b2){if((b2&511)==0){db now=chrono::duration<db>(chrono::steady_clock::now()-bx).count();if(now>=e3)break;db dQ=(now-c6)/(e3-c6);
dD=dQ;T=T0*pow(T1/T0,(N>100)?pow(dQ,0.68):dQ);eC=20.0+100.0*dQ;aO=al+o.ag;e4=(aO>0)?1.0/(db)aO:1.0;bS=(o.Z>B)?eC*(db)(o.Z-B)*cv:0.0;
bN=o.aX-bS;f7=2e-6*(db)aO;if(N>=20&&((cx==0&&dQ>=0.25)||(cx==1&&dQ>=0.50)||(cx==2&&dQ>=0.72)||(cx==3&&dQ>=0.88))){{ae=&b5;bn(b5.ag);
}
cx++;}
}
int mv=U.aq(100);int c1=bE?20:16;int hr=bE?(34-(int)(8.0*dD)):(22-(int)(4.0*dD));if(mv<c1){int p=U.ac(1,N),x=o.H[p];int lo=Q[x],hi=I[x];
for(int u:a4[x])lo=max(lo,o.aI[u]+1);
for(int v:as[x])hi=min(hi,o.aI[v]-1);
if(lo>=hi)CN;
int q=U.aq(2)?U.ac(max(lo,p-20),min(hi,p+20)):U.ac(lo,hi);if(q==p)CN;if(q<p)aF(q,p-1,p);else aF(p,p,q);}
EI(mv<hr){int p=U.ac(1,N);int q=U.aq(2)?U.ac(max(1,p-16),min(N,p+16)):U.ac(1,N);e5(p,q);}
EI(mv<(aW<0.35?90:94)){int p=U.ac(1,N),x=o.H[p];if(U.aq(2)&&!X[x].empty()){int y=X[x][b6((int)X[x].size())],q=o.aI[y];if(q==p+1)CN;
int dF=U.aq(16);if(bE&&dF>=9)dF=U.aq(12);if(dF<4){if(q>p+1){if(p+1>=Q[y]&&p+1<=I[y])aF(p+1,q-1,q);}
else aF(q,q,p);
}
EI(dF==4&&p<N){e5(p+1,q);}
EI(dF<8){if(q>p+1&&q-(p+1)<=(aW<0.35?160:24))e6(p+1,q);EI(q>p+1)aF(p,p,q-1);EI(q<p)aF(q,p-1,p);}
EI(dF==8&&p<N&&q>p+1&&!ap[o.H[p+1]].empty()){int b1=o.H[p+1];int z=ap[b1][b6(min(16,(int)ap[b1].size()))],r=o.aI[z];if(r>=q&&r<=min(N,q+35))aF(p+1,q-1,r);
}
EI(N>=4){int cm=U.aq(8);if(cm<4){int cf=(p<N)?ba[x][o.H[p+1]]:0;int cG=max(cf,(int)(0.35*ba[x][y]));int dH=q;int ha=(q>p+1)?min(N,q+30):min(p-1,q+30);
while(dH<ha){if(ba[o.H[dH]][o.H[dH+1]]<=cG)break;dH++;}
if(q>p+1)aF(p+1,q-1,dH);
EI(q<p)aF(q,min(dH,p-1),p);
}
EI(cm<7){int cf=(q>1)?ba[o.H[q-1]][y]:0;int cG=max(cf,(int)(0.35*ba[x][y]));int dI=p;int e7=(q>p+1)?max(1,p-30):max(q+1,p-30);while(dI>e7){
if(ba[o.H[dI-1]][o.H[dI]]<=cG)break;
dI--;}
if(q>p+1)aF(dI,p,q-1);
EI(q<p)aF(q,max(q+1,dI)-1,p);
}
else{int L=U.ac(2,min(5,N-1));if(q>p+1&&q+L-1<=N)aF(p+1,q-1,q+L-1);EI(q+L-1<p)aF(q,q+L-1,p);}
}
}
EI(!ap[x].empty()){int y=ap[x][b6((int)ap[x].size())],q=o.aI[y];if(q==p-1)CN;int dF=U.aq(16);if(bE&&dF>=9)dF=U.aq(12);if(dF<4){if(q<p-1)aF(q,q,p-1);
else aF(p,q-1,q);
}
EI(dF==4&&p>1){e5(q,p-1);}
EI(dF<8){if(q<p-1&&(p-1)-q<=(aW<0.35?160:24))e6(q,p-1);EI(q<p-1)aF(q+1,p-1,p);EI(q>p)aF(p,p,q);}
EI(dF==8&&p>1&&q<p-1&&!X[o.H[p-1]].empty()){int a1=o.H[p-1];int z=X[a1][b6(min(16,(int)X[a1].size()))],l1=o.aI[z];if(l1<=q&&l1>=max(1,q-35))aF(l1,q,p-1);
}
EI(N>=4){int cm=U.aq(8);if(cm<4){int cf=(p>1)?ba[o.H[p-1]][x]:0;int cG=max(cf,(int)(0.35*ba[y][x]));int dJ=q;int e7=(q<p-1)?max(1,q-30):max(p+1,q-30);
while(dJ>e7){if(ba[o.H[dJ-1]][o.H[dJ]]<=cG)break;dJ--;}
if(q<p-1)aF(dJ,q,p-1);
EI(q>p)aF(p,max(p+1,dJ)-1,q);
}
EI(cm<7){int cf=(q<N)?ba[y][o.H[q+1]]:0;int cG=max(cf,(int)(0.35*ba[y][x]));int dK=p;int gS=(q<p-1)?min(N,p+30):min(q-1,p+30);while(dK<gS){
if(ba[o.H[dK]][o.H[dK+1]]<=cG)break;
dK++;}
if(q<p-1)aF(q+1,p-1,dK);
EI(q>p)aF(p,min(dK,q-1),q);
}
else{int L=U.ac(2,min(5,N-1));if(q<p-1&&q-L+1>=1)aF(q-L+1,q,p-1);EI(q-L+1>p)aF(p,q-L,q);}
}
}
}
EI(mv<(aW<0.35?93:98)){if(N<3)CN;int L=U.ac(2,min(6,N-1)),a=U.ac(1,N-L+1),b=a+L-1;if(U.aq(2)&&a>1){int q=U.aq(2)?U.ac(max(1,a-30),a-1):U.ac(1,a-1);
aF(q,a-1,b);}
EI(b<N){int r=U.aq(2)?U.ac(b+1,min(N,b+30)):U.ac(b+1,N);aF(a,b,r);}
}
else{if(N<3)CN;int L=U.ac(2,min((aW<0.35)?60:5,N)),a=U.ac(1,N-L+1);e6(a,a+L-1);}
}
}
void gD(aC&o,du&U,int hs){if(N<=2)RT;for(int k=0;k<hs;++k){if(U.aq(2)){int p=U.ac(1,N),x=o.H[p];int lo=Q[x],hi=I[x];for(int u:a4[x])lo=max(lo,o.aI[u]+1);
for(int v:as[x])hi=min(hi,o.aI[v]-1);
if(lo>=hi)CN;
int q=U.ac(lo,hi);if(q==p)CN;int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;if(au(o,l1,r1,r2)){ll dG,dE,dC;o.aa(l1,r1,r2,dG,dE,dC);
o.ak(l1,r1,r2,dG,dE,dC);}
}
else{int L=U.ac(2,min(10,N-1)),a=U.ac(1,N-L+1),b=a+L-1;int l1,r1,r2;if(U.aq(2)&&a>1){l1=U.ac(1,a-1);r1=a-1;r2=b;}
EI(b<N){l1=a;r1=b;r2=U.ac(b+1,N);}
else CN;
if(au(o,l1,r1,r2)){ll dG,dE,dC;o.aa(l1,r1,r2,dG,dE,dC);o.ak(l1,r1,r2,dG,dE,dC);}
}
}
}
int main(){cM=chrono::steady_clock::now();auto bx=cM;gI in;N=(int)in.bq();L0=in.bq();B=in.bq();cv=1.0/(db)B;for(int i=1;i<=N;++i){
gg[i]=in.d5();O[i]=in.bq();aB[i]=in.bq();eL[i]=in.bq();al+=gg[i];C0+=aB[i]*L0+eL[i]*O[i];da+=(db)O[i];b8+=(db)aB[i];}
da/=(db)N;b8/=(db)N;db gE=0.0;for(int i=1;i<=N;++i){for(int j=1;j<=N;++j){D[i][j]=(int)in.d5();if(i!=j){gE+=(db)D[i][j];}
}
}
aK=(N>1)?gE/(db)((ll)N*(N-1)):0.0;{db f8=0.0;ll e8=0;for(int i=1;i<=N;++i)for(int j=1;j<=N;++j)if(i!=j&&D[i][j]>0){f8+=(db)D[i][j];
e8++;}
c7=(e8>0)?(f8/(db)e8):aK;}
if(N>1&&aK>1.0){db g6=0.0;for(int i=1;i<=N;++i)for(int j=i+1;j<=N;++j)g6+=fabs((db)(D[i][j]-D[j][i]));aW=(g6/(db)((ll)N*(N-1)/2))/aK;
}
for(int i=1;i<=N;++i)for(int j=1;j<=N;++j){F[i][j]=(int)in.d5();
SR[i][j]=((uint32_t)D[i][j]<<12)|(uint32_t)F[i][j];}
M=(int)in.bq();for(int i=0;i<M;++i){int u=(int)in.bq(),v=(int)in.bq();as[u].pb(v);a4[v].pb(u);}
for(int i=1;i<=N;++i){eM[i]=(int)in.bq();eN[i]=(int)in.bq();}
dc();{int tc=0;int h6=max(20,N/6);for(int i=1;i<=N;++i)if(I[i]-Q[i]+1<=h6)tc++;cL=(db)tc/(db)N;}
du U(133742069ULL^(uint64_t)(N*1000003LL+M*9176LL+L0));aC A;bool bG=false;aC aR;bool bm=false;if(N<=9){di(A,bG);}
EI(N<=16){dr(A,bG);}
if(N<=16&&bG){for(int i=1;i<=N;++i)cout<<A.H[i]<<(i==N?'\n':' ');RT 0;}
auto bT=[&](CS aC&cb){if(!bm||cb.Z<aR.Z||(cb.Z==aR.Z&&cb.aX>aR.aX)){aR=cb;bm=true;}
if(cb.Z<=B){if(!bG||cb.aX>A.aX){A=cb;bG=true;}
}
}
;aC dX;if(br(0,0.0,0.0,U,dX))bT(dX);if(br(1,0.0,0.0,U,dX))bT(dX);db fN=(N>1)?max(aK*1.3,aK+10000.0)*(N-1):0.0;db f9=(db)al+fN;db f_=2e-6*f9;
db ey=f9*cv*max(1.0,0.30*(db)N);db hP[2]={f_*0.6,f_*1.4}
;db hQ[4]={0.0,0.3*ey,1.0*ey,3.0*ey}
;for(int a=0;a<2;++a)for(int b=0;b<4;++b)if(br(2,hP[a],hQ[b],U,dX))bT(dX);for(int t=0;t<6;++t)if(br(4,hP[t&1],hQ[t%4],U,dX))bT(dX);
for(int t=0;t<10;++t)if(br(3,0.0,0.0,U,dX))bT(dX);
if(!bm&&cQ(dX,U))bT(dX);
if(!bG&&bm){aC gF=aR;dj(gF,U,1.8,bx);bT(gF);}
if(!bG){if(bm)A=aR;else{for(int i=1;i<=N;++i)A.H[i]=dL[i-1];A.bF();}
}
{ae=&A;bn(A.ag);}
bj(A,U,false);if(N>=10&&N<=120){cJ(A,9,3);bD(A,U,14);bA(A,U,18);bw(A,U,12);bj(A,U,true);}
{ae=&A;bn(A.ag);}
CS db bK=4.16;aC aJ=A;db hR=ab();db gG=max(0.0,bK-hR);if(N>=10&&gG>0.2){db fO=(N>100)?gG:(gG*0.42);f5(aJ,A,U,fO,0.40,bx,bK);if(aJ.Z>B)aJ=A;
bj(aJ,U,true);if(aJ.Z<=B&&aJ.aX>A.aX)A=aJ;{ae=&A;bn(A.ag);}
if(N<=100){int gH=0;while(true){db now=ab();if(now>=bK)break;db h7=bK-now;db ht=min(h7,max(0.16,0.35));aJ=A;gD(aJ,U,max(3,N/12));db gT=(gH%2==0)?0.22:0.10;
f5(aJ,A,U,ht,gT,bx,bK);if(aJ.Z>B)aJ=A;bj(aJ,U,true);if(aJ.Z<=B&&aJ.aX>A.aX)A=aJ;if(ab()+0.05<bK){bw(A,U,10);bA(A,U,15);bD(A,U,15);
c9(A,U,15);bj(A,U,true);}
gH++;}
}
}
if(N>=10){for(int e=0;e<3&&ab()<ao;++e){db gU=A.aX;if(ab()<ao)dU(A);if(ab()<ao-0.02)c9(A,U,(e==0)?55:30);bw(A,U,42);dg(A,U,48);bA(A,U,64);
bD(A,U,22,14);bD(A,U,48,13);cJ(A,10,(e==0)?(cL>=0.35?2:4):6);bj(A,U,true);if(A.aX<=gU+1e-12)break;}
}
if(!A.cO()){if(bm&&aR.cO())A=aR;}
for(int i=1;i<=N;++i)cout<<A.H[i]<<(i==N?'\n':' ');
RT 0;}