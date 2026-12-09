#include <bits/stdc++.h>
using namespace std;using ll=long long;struct FastIn{static const int SZ=1<<20;char buf[SZ];int p=0,len=0;
inline int gc(){if(p>=len){len=fread(buf,1,SZ,stdin);p=0;if(!len)return EOF;}
return(unsigned char)buf[p++];}
ll read_ll(){int c=gc();while(c!=EOF&&c<=' ')c=gc();ll x=0;while(c>='0'&&c<='9'){x=x*10+(c-'0');c=gc();}
return x;}
ll read_s3(){int c=gc();while(c!=EOF&&c<=' ')c=gc();ll x=0;while(c>='0'&&c<='9'){x=x*10+(c-'0');c=gc();}
x*=1000;if(c=='.'){c=gc();ll m=100;while(c>='0'&&c<='9'){x+=(c-'0')*m;m/=10;c=gc();}}
return x;}};struct RNG{uint64_t s;RNG(uint64_t seed=88172645463325252ULL):s(seed){}
inline uint64_t next(){s^=s<<7;s^=s>>9;return s;}
inline int next_int(int n){return(int)(next()%(uint64_t)n);}
inline int range(int l,int r){return l+next_int(r-l+1);}
inline double next_double(){return(next()>>11)*(1.0/9007199254740992.0);}};const int MAXN=505;int N,M;ll L0,B;
ll Q_int[MAXN],O[MAXN],p_in[MAXN],p_out[MAXN];int S_int[MAXN][MAXN],R_int[MAXN][MAXN];
int l_orig[MAXN],r_orig[MAXN];int l_bnd[MAXN],r_bnd[MAXN];vector<int>out_nbr[MAXN],in_nbr[MAXN];
bitset<MAXN>anc[MAXN],desc[MAXN];vector<int>topo;ll C0=0,Q_total_int=0;
double invB=0.0,avg_O=0.0,avg_pin=0.0,est_S_mean=50000.0;chrono::steady_clock::time_point g_start_tp;
const double HARD_STOP=4.44;inline double elapsed_sec(){
return chrono::duration<double>(chrono::steady_clock::now()-g_start_tp).count();}
struct State{int pi[MAXN];int pos[MAXN];ll prefP[MAXN],prefO[MAXN];ll G_int,E_int,Cost;double obj;
inline double eval_obj(ll g,ll e,ll c)const{ll qg=Q_total_int+g;
if(qg>0)return log((double)qg)-(double)c*invB-2e-6*(double)e;
return-1e9-(double)c*invB-2e-6*(double)e;}
void recompute(){prefP[0]=0;prefO[0]=0;G_int=0;E_int=0;Cost=C0;for(int k=1;k<=N;++k){int u=pi[k];pos[u]=k;
Cost+=prefO[k-1]*p_in[u];prefP[k]=prefP[k-1]+p_in[u];prefO[k]=prefO[k-1]+O[u];if(k>1){G_int+=S_int[pi[k-1]][u];
E_int+=R_int[pi[k-1]][u];}}
obj=eval_obj(G_int,E_int,Cost);}
void update_range(int L,int R){for(int k=L;k<=R;++k){int u=pi[k];pos[u]=k;prefP[k]=prefP[k-1]+p_in[u];
prefO[k]=prefO[k-1]+O[u];}}
inline void delta_swap(int p,int q,ll&dG,ll&dE,ll&dCost)const{int x=pi[p],y=pi[q];dG=0;dE=0;if(q==p+1){if(p>1){
int prv=pi[p-1];dG+=S_int[prv][y]-S_int[prv][x];dE+=R_int[prv][y]-R_int[prv][x];}
dG+=S_int[y][x]-S_int[x][y];dE+=R_int[y][x]-R_int[x][y];if(q<N){int nxt=pi[q+1];dG+=S_int[x][nxt]-S_int[y][nxt];
dE+=R_int[x][nxt]-R_int[y][nxt];}
dCost=O[y]*p_in[x]-O[x]*p_in[y];}else{if(p>1){int prv=pi[p-1];dG+=S_int[prv][y]-S_int[prv][x];
dE+=R_int[prv][y]-R_int[prv][x];}
{int nxt=pi[p+1];dG+=S_int[y][nxt]-S_int[x][nxt];dE+=R_int[y][nxt]-R_int[x][nxt];}
{int prv=pi[q-1];dG+=S_int[prv][x]-S_int[prv][y];dE+=R_int[prv][x]-R_int[prv][y];}
if(q<N){int nxt=pi[q+1];
dG+=S_int[x][nxt]-S_int[y][nxt];dE+=R_int[x][nxt]-R_int[y][nxt];}
ll PM=prefP[q-1]-prefP[p];ll OM=prefO[q-1]-prefO[p];
dCost=(O[y]-O[x])*PM-(p_in[y]-p_in[x])*OM+(O[y]*p_in[x]-O[x]*p_in[y]);}}
void apply_swap(int p,int q,ll dG,ll dE,ll dCost){std::swap(pi[p],pi[q]);update_range(p,q);G_int+=dG;E_int+=dE;
Cost+=dCost;obj=eval_obj(G_int,E_int,Cost);}
inline void delta_equal_block_swap(int a,int b,int L,ll&dG,ll&dE,ll&dCost)const{if(b==a+L){
delta_block_swap(a,a+L-1,b+L-1,dG,dE,dCost);return;}
int xa=pi[a],xb=pi[a+L-1];int ya=pi[b],yb=pi[b+L-1];dG=0;dE=0;if(a>1){int prv=pi[a-1];
dG+=S_int[prv][ya]-S_int[prv][xa];dE+=R_int[prv][ya]-R_int[prv][xa];}
{int nxt=pi[a+L];dG+=S_int[yb][nxt]-S_int[xb][nxt];dE+=R_int[yb][nxt]-R_int[xb][nxt];}
{int prv=pi[b-1];dG+=S_int[prv][xa]-S_int[prv][ya];dE+=R_int[prv][xa]-R_int[prv][ya];}
if(b+L-1<N){int nxt=pi[b+L];
dG+=S_int[xb][nxt]-S_int[yb][nxt];dE+=R_int[xb][nxt]-R_int[yb][nxt];}
ll PX=prefP[a+L-1]-prefP[a-1];ll OX=prefO[a+L-1]-prefO[a-1];ll PY=prefP[b+L-1]-prefP[b-1];
ll OY=prefO[b+L-1]-prefO[b-1];ll PM=prefP[b-1]-prefP[a+L-1];ll OM=prefO[b-1]-prefO[a+L-1];
dCost=(OY-OX)*PM-(PY-PX)*OM+(OY*PX-OX*PY);}
void apply_equal_block_swap(int a,int b,int L,ll dG,ll dE,ll dCost){for(int i=0;i<L;++i)std::swap(pi[a+i],pi[b+i]);
update_range(a,b+L-1);G_int+=dG;E_int+=dE;Cost+=dCost;obj=eval_obj(G_int,E_int,Cost);}
inline void delta_block_swap(int l1,int r1,int r2,ll&dG,ll&dE,ll&dCost)const{int l2=r1+1;dG=0;dE=0;if(l1>1){
int prv=pi[l1-1];dG+=S_int[prv][pi[l2]]-S_int[prv][pi[l1]];dE+=R_int[prv][pi[l2]]-R_int[prv][pi[l1]];}
dG+=S_int[pi[r2]][pi[l1]]-S_int[pi[r1]][pi[l2]];dE+=R_int[pi[r2]][pi[l1]]-R_int[pi[r1]][pi[l2]];if(r2<N){
int nxt=pi[r2+1];dG+=S_int[pi[r1]][nxt]-S_int[pi[r2]][nxt];dE+=R_int[pi[r1]][nxt]-R_int[pi[r2]][nxt];}
ll PX=prefP[r1]-prefP[l1-1];ll OX=prefO[r1]-prefO[l1-1];ll PY=prefP[r2]-prefP[r1];ll OY=prefO[r2]-prefO[r1];
dCost=OY*PX-PY*OX;}
void apply_block_swap(int l1,int r1,int r2,ll dG,ll dE,ll dCost){std::rotate(pi+l1,pi+r1+1,pi+r2+1);
update_range(l1,r2);G_int+=dG;E_int+=dE;Cost+=dCost;obj=eval_obj(G_int,E_int,Cost);}
void delta_rev(int a,int b,ll&dG,ll&dE,ll&dCost)const{dG=0;dE=0;if(a>1){int prv=pi[a-1];
dG+=S_int[prv][pi[b]]-S_int[prv][pi[a]];dE+=R_int[prv][pi[b]]-R_int[prv][pi[a]];}
if(b<N){int nxt=pi[b+1];
dG+=S_int[pi[a]][nxt]-S_int[pi[b]][nxt];dE+=R_int[pi[a]][nxt]-R_int[pi[b]][nxt];}
dCost=0;for(int k=a;k<=b;++k){if(k<b){dG+=S_int[pi[k+1]][pi[k]]-S_int[pi[k]][pi[k+1]];
dE+=R_int[pi[k+1]][pi[k]]-R_int[pi[k]][pi[k+1]];}
ll p_bef=prefP[k-1]-prefP[a-1];ll p_aft=prefP[b]-prefP[k];dCost+=O[pi[k]]*(p_bef-p_aft);}}
void apply_rev(int a,int b,ll dG,ll dE,ll dCost){std::reverse(pi+a,pi+b+1);update_range(a,b);G_int+=dG;E_int+=dE;
Cost+=dCost;obj=eval_obj(G_int,E_int,Cost);}
bool is_valid_hard()const{static int seen[MAXN];for(int i=1;i<=N;++i)seen[i]=0;for(int k=1;k<=N;++k){int u=pi[k];
if(u<1||u>N||seen[u])return false;
seen[u]=k;if(k<l_orig[u]||k>r_orig[u])return false;}
for(int u=1;u<=N;++u){for(int v:out_nbr[u]){if(seen[u]>=seen[v])return false;}}
return Cost<=B;}};bool check_swap_valid(const State&st,int p,int q){int x=st.pi[p],y=st.pi[q];
if(q<l_bnd[x]||q>r_bnd[x]||p<l_bnd[y]||p>r_bnd[y])return false;
for(int v:out_nbr[x])if(st.pos[v]<=q)return false;
for(int u:in_nbr[y])if(st.pos[u]>=p)return false;
return true;}
bool check_equal_block_swap_valid(const State&st,int a,int b,int L){for(int i=0;i<L;++i){
int u=st.pi[a+i],v=st.pi[b+i];if(b+i<l_bnd[u]||b+i>r_bnd[u]||a+i<l_bnd[v]||a+i>r_bnd[v])return false;}
int b_end=b+L-1;for(int i=0;i<L;++i){int u=st.pi[a+i];for(int v:out_nbr[u])if(st.pos[v]<=b_end)return false;
int w=st.pi[b+i];for(int z:in_nbr[w])if(st.pos[z]>=a)return false;}
return true;}
bool check_block_swap_valid(const State&st,int l1,int r1,int r2){int l2=r1+1,lx=r1-l1+1,ly=r2-l2+1;if(lx<=ly){
for(int k=l1;k<=r1;++k){int u=st.pi[k];
if(k+ly>r_bnd[u]||k+ly<l_bnd[u])return false;
for(int v:out_nbr[u])if(st.pos[v]<=r2)return false;}
for(int k=l2;k<=r2;++k){int v=st.pi[k];
if(k-lx<l_bnd[v]||k-lx>r_bnd[v])return false;}
}else{for(int k=l2;k<=r2;++k){int v=st.pi[k];if(k-lx<l_bnd[v]||k-lx>r_bnd[v])return false;
for(int u:in_nbr[v])if(st.pos[u]>=l1)return false;}
for(int k=l1;k<=r1;++k){int u=st.pi[k];
if(k+ly>r_bnd[u]||k+ly<l_bnd[u])return false;}}
return true;}
bool check_rev_valid(const State&st,int a,int b){for(int k=a;k<=b;++k){int u=st.pi[k],np=a+b-k;
if(np<l_bnd[u]||np>r_bnd[u])return false;
for(int v:out_nbr[u])if(st.pos[v]<=b)return false;}
return true;}
void tighten_intervals(){for(int i=1;i<=N;++i){l_bnd[i]=l_orig[i];r_bnd[i]=r_orig[i];}
vector<int>indeg(N+1,0);for(int u=1;u<=N;++u)for(int v:out_nbr[u])indeg[v]++;queue<int>q;
for(int i=1;i<=N;++i)if(indeg[i]==0)q.push(i);
topo.clear();while(!q.empty()){int u=q.front();q.pop();topo.push_back(u);
for(int v:out_nbr[u])if(--indeg[v]==0)q.push(v);}
for(int u:topo){for(int v:out_nbr[u]){anc[v]|=anc[u];
anc[v].set(u);}}
for(int idx=N-1;idx>=0;--idx){int u=topo[idx];
for(int v:out_nbr[u]){desc[u]|=desc[v];
desc[u].set(v);}}
bitset<MAXN>all_nodes;for(int i=1;i<=N;++i)all_nodes.set(i);for(int pass=0;pass<20;++pass){bool changed=false;
for(int u:topo){for(int v:out_nbr[u]){if(l_bnd[v]<l_bnd[u]+1){l_bnd[v]=l_bnd[u]+1;changed=true;}}}
for(int idx=N-1;idx>=0;--idx){int u=topo[idx];
for(int v:out_nbr[u]){if(r_bnd[u]>r_bnd[v]-1){r_bnd[u]=r_bnd[v]-1;changed=true;}}}
vector<int>vals;for(int u=1;u<=N;++u){vals.clear();
for(int w=1;w<=N;++w)if(desc[u].test(w))vals.push_back(r_bnd[w]);
if(!vals.empty()){sort(vals.begin(),vals.end());
for(int k=0;k<(int)vals.size();++k){if(r_bnd[u]>vals[k]-(k+1)){r_bnd[u]=vals[k]-(k+1);changed=true;}}}
vals.clear();for(int w=1;w<=N;++w)if(anc[u].test(w))vals.push_back(l_bnd[w]);if(!vals.empty()){
sort(vals.rbegin(),vals.rend());for(int k=0;k<(int)vals.size();++k){
if(l_bnd[u]<vals[k]+(k+1)){l_bnd[u]=vals[k]+(k+1);changed=true;}}}}
vector<bitset<MAXN>>r_le(N+1),r_ge(N+1),l_le(N+1),l_ge(N+1);vector<vector<int>>by_r(N+1);for(int i=1;i<=N;++i){
by_r[r_bnd[i]].push_back(i);for(int d=r_bnd[i];d<=N;++d)r_le[d].set(i);for(int a=1;a<=r_bnd[i];++a)r_ge[a].set(i);
for(int d=l_bnd[i];d<=N;++d)l_le[d].set(i);
for(int a=1;a<=l_bnd[i];++a)l_ge[a].set(i);}
for(int a=1;a<=N;++a){bitset<MAXN>in_win,anc_in,desc_in;
int cnt=0;for(int d=a;d<=N;++d){for(int w:by_r[d]){if(l_bnd[w]>=a){in_win.set(w);cnt++;anc_in|=anc[w];
desc_in|=desc[w];}}
if(cnt==d-a+1){bitset<MAXN>out_win=(~in_win)&all_nodes;
bitset<MAXN>must_left=(anc_in|r_le[d])&out_win&r_ge[a];if(must_left.any()){for(int u=1;u<=N;++u){
if(must_left.test(u)){int old_r=r_bnd[u],new_r=a-1;
if(new_r<old_r){r_bnd[u]=new_r;
for(int k=new_r+1;k<=old_r;++k)r_ge[k].reset(u);
for(int k=new_r;k<old_r;++k)r_le[k].set(u);
changed=true;}}}}
bitset<MAXN>must_right=(desc_in|l_ge[a])&out_win&l_le[d];if(must_right.any()){for(int u=1;u<=N;++u){
if(must_right.test(u)){int old_l=l_bnd[u],new_l=d+1;
if(new_l>old_l){l_bnd[u]=new_l;
for(int k=old_l;k<new_l;++k)l_le[k].reset(u);
for(int k=old_l+1;k<=new_l;++k)l_ge[k].set(u);
changed=true;}}}}}}}
if(!changed)break;}}
bool can_edf_finish(int start_k,const int*base_indeg,const char*base_done){static int indeg[MAXN];
static char pushed[MAXN];static int by_l[MAXN],nxt_l[MAXN];int n_rem=N-start_k+1;if(n_rem<=0)return true;
for(int i=1;i<=N;++i){indeg[i]=base_indeg[i];
pushed[i]=base_done[i];by_l[i]=0;}
typedef pair<int,int>P;priority_queue<P,vector<P>,greater<P>>pq;for(int u=1;u<=N;++u){if(!pushed[u]&&indeg[u]==0){
if(l_bnd[u]<=start_k){pq.push({r_bnd[u],u});pushed[u]=1;}
else{nxt_l[u]=by_l[l_bnd[u]];by_l[l_bnd[u]]=u;}}}
for(int k=start_k;k<=N;++k){int cur=by_l[k];
while(cur){int nx=nxt_l[cur];
if(!pushed[cur]){pq.push({r_bnd[cur],cur});pushed[cur]=1;}
cur=nx;}
if(pq.empty())return false;
auto[ru,u]=pq.top();pq.pop();if(ru<k)return false;for(int v:out_nbr[u]){if(--indeg[v]==0&&!pushed[v]){
if(l_bnd[v]<=k){pq.push({r_bnd[v],v});pushed[v]=1;}
else{nxt_l[v]=by_l[l_bnd[v]];by_l[l_bnd[v]]=v;}}}}
return true;}
bool edf_construct(int mode,double wR,double wC,RNG&rng,State&st){int indeg[MAXN];char done[MAXN];
for(int i=1;i<=N;++i){indeg[i]=(int)in_nbr[i].size();
done[i]=0;}
int prev_u=0;for(int k=1;k<=N;++k){vector<int>cands;for(int u=1;u<=N;++u){if(!done[u]&&indeg[u]==0&&l_bnd[u]<=k){
if(r_bnd[u]<k)return false;
cands.push_back(u);}}
if(cands.empty())return false;
if(mode==0){sort(cands.begin(),cands.end(),[&](int a,int b){if(r_bnd[a]!=r_bnd[b])return r_bnd[a]<r_bnd[b];
return O[a]*p_in[b]<O[b]*p_in[a];});}else if(mode==1){sort(cands.begin(),cands.end(),[&](int a,int b){
return O[a]*p_in[b]<O[b]*p_in[a];});}else if(mode==2||mode==4){double noise=(mode==4)?(est_S_mean*0.35+1000.0):0.0;
vector<pair<double,int>>sc;sc.reserve(cands.size());for(int u:cands){
double v=(prev_u?(S_int[prev_u][u]-wR*R_int[prev_u][u]):0.0)-wC*((double)O[u]*avg_pin-avg_O*(double)p_in[u]);
if(noise>0.0)v+=rng.next_double()*noise;
sc.push_back({v,u});}
sort(sc.rbegin(),sc.rend());for(int i=0;i<(int)cands.size();++i)cands[i]=sc[i].second;}else{
vector<pair<double,int>>sc;sc.reserve(cands.size());
for(int u:cands)sc.push_back({(double)r_bnd[u]+rng.next_double()*2.5,u});
sort(sc.begin(),sc.end());for(int i=0;i<(int)cands.size();++i)cands[i]=sc[i].second;}
int picked=-1;if(mode==0||mode==3){picked=cands[0];}else{int cap=(mode==1)?48:32;int tries=0;for(int u:cands){
if(++tries>cap){int min_r=N+1,best_u=-1;
for(int w:cands)if(r_bnd[w]<min_r){min_r=r_bnd[w];best_u=w;}
picked=best_u;break;}
done[u]=1;for(int v:out_nbr[u])indeg[v]--;if(can_edf_finish(k+1,indeg,done)){picked=u;
for(int v:out_nbr[u])indeg[v]++;
done[u]=0;break;}
for(int v:out_nbr[u])indeg[v]++;
done[u]=0;}
if(picked==-1)return false;}
st.pi[k]=picked;done[picked]=1;for(int v:out_nbr[picked])indeg[v]--;prev_u=picked;}
st.recompute();return true;}
ll calc_int_viol(const State&st){ll viol=0;for(int k=1;k<=N;++k){int u=st.pi[k];if(k<l_bnd[u])viol+=l_bnd[u]-k;
else if(k>r_bnd[u])viol+=k-r_bnd[u];}
return viol;}
bool repair_intervals_sa(State&st,RNG&rng){for(int i=1;i<=N;++i)st.pi[i]=topo[i-1];st.recompute();
ll viol=calc_int_viol(st);if(viol==0)return true;double T=2.0;for(int iter=0;iter<500000&&viol>0;++iter){
if((iter&4095)==0)T=max(0.05,T*0.96);
int p=rng.range(1,N),x=st.pi[p];int min_p=1,max_p=N;for(int u:in_nbr[x])min_p=max(min_p,st.pos[u]+1);
for(int v:out_nbr[x])max_p=min(max_p,st.pos[v]-1);
if(min_p>=max_p)continue;
int q=rng.range(min_p,max_p);if(q==p)continue;ll dv=0;auto item_viol=[&](int u,int k)->ll{
if(k<l_bnd[u])return l_bnd[u]-k;
if(k>r_bnd[u])return k-r_bnd[u];
return 0;};dv+=item_viol(x,q)-item_viol(x,p);if(q<p){
for(int k=q;k<p;++k)dv+=item_viol(st.pi[k],k+1)-item_viol(st.pi[k],k);
}else{for(int k=p+1;k<=q;++k)dv+=item_viol(st.pi[k],k-1)-item_viol(st.pi[k],k);}
if(dv<=0||rng.next_double()<exp(-(double)dv/T)){if(q<p){rotate(st.pi+q,st.pi+p,st.pi+p+1);
st.update_range(q,p);}else{rotate(st.pi+p,st.pi+p+1,st.pi+q+1);st.update_range(p,q);}
viol+=dv;}}
st.recompute();return viol==0;}
void minimize_cost_sa(State&st,RNG&rng,double time_limit_sec,chrono::steady_clock::time_point start_tp){
State best=st;double T=max(1.0,(double)B*0.02);for(int iter=0;iter<500000;++iter){if((iter&2047)==0){
if(best.Cost<=B&&iter>10000)break;
double el=chrono::duration<double>(chrono::steady_clock::now()-start_tp).count();if(el>time_limit_sec*0.6)break;
T=max(1.0,T*0.97);}
int mv=rng.next_int(100);if(mv<55){int p=rng.range(1,N),x=st.pi[p];int min_p=l_bnd[x],max_p=r_bnd[x];
for(int u:in_nbr[x])min_p=max(min_p,st.pos[u]+1);
for(int v:out_nbr[x])max_p=min(max_p,st.pos[v]-1);
if(min_p>=max_p)continue;
int q=rng.range(min_p,max_p);if(q==p)continue;int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;
if(!check_block_swap_valid(st,l1,r1,r2))continue;
ll dG,dE,dCost;st.delta_block_swap(l1,r1,r2,dG,dE,dCost);if(dCost<=0||rng.next_double()<exp(-(double)dCost/T)){
st.apply_block_swap(l1,r1,r2,dG,dE,dCost);if(st.Cost<best.Cost)best=st;}
}else if(mv<85&&N>=2){int p=rng.range(1,N),q=rng.range(1,N);if(p==q)continue;if(p>q)swap(p,q);
if(!check_swap_valid(st,p,q))continue;
ll dG,dE,dCost;st.delta_swap(p,q,dG,dE,dCost);if(dCost<=0||rng.next_double()<exp(-(double)dCost/T)){
st.apply_swap(p,q,dG,dE,dCost);if(st.Cost<best.Cost)best=st;}
}else if(N>=3){int L=rng.range(2,min(8,N-1)),a=rng.range(1,N-L+1),b=a+L-1;int l1,r1,r2;
if(rng.next_int(2)&&a>1){l1=rng.range(1,a-1);r1=a-1;r2=b;}
else if(b<N){l1=a;r1=b;r2=rng.range(b+1,N);}
else continue;
if(!check_block_swap_valid(st,l1,r1,r2))continue;
ll dG,dE,dCost;st.delta_block_swap(l1,r1,r2,dG,dE,dCost);if(dCost<=0||rng.next_double()<exp(-(double)dCost/T)){
st.apply_block_swap(l1,r1,r2,dG,dE,dCost);if(st.Cost<best.Cost)best=st;}}}
if(best.Cost>B){State soft=best;
ll viol=calc_int_viol(soft);double W_viol=max(1.0,(double)B*0.05);
double cur_pen=(double)soft.Cost+W_viol*(double)viol;T=max(1.0,(double)B*0.02);auto item_viol=[&](int u,int k)->ll{
if(k<l_bnd[u])return l_bnd[u]-k;
if(k>r_bnd[u])return k-r_bnd[u];
return 0;};for(int iter=0;iter<500000;++iter){if((iter&2047)==0){if(best.Cost<=B)break;
double el=chrono::duration<double>(chrono::steady_clock::now()-start_tp).count();if(el>time_limit_sec)break;
T=max(1.0,T*0.97);if(iter>150000)W_viol=max(W_viol,(double)B*0.25);cur_pen=(double)soft.Cost+W_viol*(double)viol;}
int p=rng.range(1,N),x=soft.pi[p];int min_p=1,max_p=N;for(int u:in_nbr[x])min_p=max(min_p,soft.pos[u]+1);
for(int v:out_nbr[x])max_p=min(max_p,soft.pos[v]-1);
if(min_p>=max_p)continue;
int q=rng.range(min_p,max_p);if(q==p)continue;ll dv=item_viol(x,q)-item_viol(x,p);
if(q<p)for(int k=q;k<p;++k)dv+=item_viol(soft.pi[k],k+1)-item_viol(soft.pi[k],k);
else for(int k=p+1;k<=q;++k)dv+=item_viol(soft.pi[k],k-1)-item_viol(soft.pi[k],k);
int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;ll dG,dE,dCost;soft.delta_block_swap(l1,r1,r2,dG,dE,dCost);
double np=(double)(soft.Cost+dCost)+W_viol*(double)(viol+dv);
if(np<=cur_pen||rng.next_double()<exp((cur_pen-np)/T)){soft.apply_block_swap(l1,r1,r2,dG,dE,dCost);
viol+=dv;cur_pen=np;if(viol==0&&soft.Cost<best.Cost)best=soft;}}}
st=best;}
vector<int>cand_next[MAXN],cand_prev[MAXN];void build_candidates(ll cur_G_int){
double wR=2e-6*(double)(Q_total_int+cur_G_int);for(int i=1;i<=N;++i){cand_next[i].clear();cand_prev[i].clear();
vector<pair<double,int>>nxt,prv;for(int j=1;j<=N;++j){if(i==j)continue;if(!anc[i].test(j)){
int lo=max(l_bnd[i],l_bnd[j]-1),hi=min(r_bnd[i],r_bnd[j]-1);if(lo<=hi){
double sc=(double)S_int[i][j]-wR*(double)R_int[i][j];nxt.push_back({sc,j});}}
if(!anc[j].test(i)){int lo=max(l_bnd[j],l_bnd[i]-1),hi=min(r_bnd[j],r_bnd[i]-1);
if(lo<=hi){double sc=(double)S_int[j][i]-wR*(double)R_int[j][i];
prv.push_back({sc,j});}}}
sort(nxt.rbegin(),nxt.rend());sort(prv.rbegin(),prv.rend());int lim=min(32,(int)nxt.size());
for(int k=0;k<lim;++k)cand_next[i].push_back(nxt[k].second);
lim=min(32,(int)prv.size());for(int k=0;k<lim;++k)cand_prev[i].push_back(prv[k].second);}}
void local_polish(State&st,RNG&rng){if(N<=1)return;vector<int>order(N);iota(order.begin(),order.end(),1);
int min_pred[MAXN],max_succ[MAXN];auto recompute_pm=[&](){for(int u=1;u<=N;++u){int mp=0;
for(int p:in_nbr[u])mp=max(mp,st.pos[p]);
min_pred[u]=mp;int ms=N+1;for(int s:out_nbr[u])ms=min(ms,st.pos[s]);max_succ[u]=ms;}};
for(int round=0;round<6;++round){if(elapsed_sec()>=HARD_STOP)break;
bool improved=false;shuffle(order.begin(),order.end(),mt19937_64(rng.next()));recompute_pm();for(int x:order){
if(elapsed_sec()>=HARD_STOP)return;
int p=st.pos[x],best_q=p;double best_obj=st.obj;ll best_dG=0,best_dE=0,best_dC=0;
int lim_l=max(l_bnd[x],min_pred[x]+1);for(int q=p-1;q>=lim_l;--q){if(r_bnd[st.pi[q]]<q+1)break;ll dG,dE,dC;
st.delta_block_swap(q,p-1,p,dG,dE,dC);if(st.Cost+dC<=B){double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);
if(no>best_obj+1e-12){best_obj=no;best_q=q;
best_dG=dG;best_dE=dE;best_dC=dC;}}}
int lim_r=min(r_bnd[x],max_succ[x]-1);for(int q=p+1;q<=lim_r;++q){if(l_bnd[st.pi[q]]>q-1)break;ll dG,dE,dC;
st.delta_block_swap(p,p,q,dG,dE,dC);if(st.Cost+dC<=B){double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);
if(no>best_obj+1e-12){best_obj=no;best_q=q;
best_dG=dG;best_dE=dE;best_dC=dC;}}}
if(best_q!=p){if(best_q<p)st.apply_block_swap(best_q,p-1,p,best_dG,best_dE,best_dC);
else st.apply_block_swap(p,p,best_q,best_dG,best_dE,best_dC);
recompute_pm();improved=true;}}
recompute_pm();for(int p=1;p<N;++p){if(elapsed_sec()>=HARD_STOP)return;
int x=st.pi[p],lim_q=min(r_bnd[x],max_succ[x]-1),best_q=-1;double best_obj=st.obj;ll best_dG=0,best_dE=0,best_dC=0;
for(int q=p+1;q<=lim_q;++q){int y=st.pi[q];
if(p<l_bnd[y]||p>r_bnd[y]||min_pred[y]>=p)continue;
ll dG,dE,dC;st.delta_swap(p,q,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){best_obj=no;best_q=q;
best_dG=dG;best_dE=dE;best_dC=dC;}}}
if(best_q!=-1){st.apply_swap(p,best_q,best_dG,best_dE,best_dC);
recompute_pm();improved=true;}}
for(int L=2;L<=min(6,N-1);++L){if(elapsed_sec()>=HARD_STOP)return;
recompute_pm();for(int a=1;a<=N-L+1;++a){if(elapsed_sec()>=HARD_STOP)return;int b=a+L-1,lim_l=1,lim_r=N;
for(int k=a;k<=b;++k){int u=st.pi[k];
lim_l=max(lim_l,max(a-(k-l_bnd[u]),min_pred[u]+1));lim_r=min(lim_r,min(b+(r_bnd[u]-k),max_succ[u]-1));}
int best_l1=-1,best_r1=-1,best_r2=-1;double best_obj=st.obj;ll best_dG=0,best_dE=0,best_dC=0;
for(int q=a-1;q>=lim_l;--q){if(r_bnd[st.pi[q]]<q+L)break;
ll dG,dE,dC;st.delta_block_swap(q,a-1,b,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){
best_obj=no;best_l1=q;best_r1=a-1;best_r2=b;best_dG=dG;best_dE=dE;best_dC=dC;}}}
for(int r=b+1;r<=lim_r;++r){if(l_bnd[st.pi[r]]>r-L)break;
ll dG,dE,dC;st.delta_block_swap(a,b,r,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){
best_obj=no;best_l1=a;best_r1=b;best_r2=r;best_dG=dG;best_dE=dE;best_dC=dC;}}}
if(best_l1!=-1){st.apply_block_swap(best_l1,best_r1,best_r2,best_dG,best_dE,best_dC);
recompute_pm();improved=true;}}}
if(N>=6&&round<=1){recompute_pm();
double wR=2e-6*(double)(Q_total_int+st.G_int);vector<pair<double,int>>edges;edges.reserve(N);for(int k=1;k<N;++k){
double sc=(double)S_int[st.pi[k]][st.pi[k+1]]-wR*(double)R_int[st.pi[k]][st.pi[k+1]];edges.push_back({sc,k});}
sort(edges.begin(),edges.end());vector<int>bps;bps.push_back(0);int take=min(32,(int)edges.size());
for(int i=0;i<take;++i)bps.push_back(edges[i].second);
bps.push_back(N);sort(bps.begin(),bps.end());bps.erase(unique(bps.begin(),bps.end()),bps.end());
bool full_scan=((int)bps.size()<=14);vector<int>targets;for(int i=0;i+1<(int)bps.size();++i){
if(elapsed_sec()>=HARD_STOP)return;
int max_j=min((int)bps.size()-1,i+3);for(int j=i+1;j<=max_j;++j){int a=bps[i]+1,b=bps[j],L=b-a+1;
if(L<=6||L>=N)continue;
int lim_l=1,lim_r=N;for(int k=a;k<=b;++k){int u=st.pi[k];lim_l=max(lim_l,max(a-(k-l_bnd[u]),min_pred[u]+1));
lim_r=min(lim_r,min(b+(r_bnd[u]-k),max_succ[u]-1));}
int best_l1=-1,best_r1=-1,best_r2=-1;double best_obj=st.obj;ll best_dG=0,best_dE=0,best_dC=0;
auto eval_left=[&](int q){if(q<lim_l||q>=a)return;for(int k=q;k<a;++k)if(r_bnd[st.pi[k]]<k+L)return;ll dG,dE,dC;
st.delta_block_swap(q,a-1,b,dG,dE,dC);if(st.Cost+dC<=B){double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);
if(no>best_obj+1e-12){best_obj=no;best_l1=q;best_r1=a-1;best_r2=b;
best_dG=dG;best_dE=dE;best_dC=dC;}}};auto eval_right=[&](int r){if(r>lim_r||r<=b)return;
for(int k=b+1;k<=r;++k)if(l_bnd[st.pi[k]]>k-L)return;
ll dG,dE,dC;st.delta_block_swap(a,b,r,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){
best_obj=no;best_l1=a;best_r1=b;best_r2=r;best_dG=dG;best_dE=dE;best_dC=dC;}}};if(full_scan){
for(int q=a-1;q>=lim_l;--q){if(r_bnd[st.pi[q]]<q+L)break;
ll dG,dE,dC;st.delta_block_swap(q,a-1,b,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){
best_obj=no;best_l1=q;best_r1=a-1;best_r2=b;best_dG=dG;best_dE=dE;best_dC=dC;}}}
for(int r=b+1;r<=lim_r;++r){if(l_bnd[st.pi[r]]>r-L)break;
ll dG,dE,dC;st.delta_block_swap(a,b,r,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){
best_obj=no;best_l1=a;best_r1=b;best_r2=r;best_dG=dG;best_dE=dE;best_dC=dC;}}}
}else{targets.clear();for(int xbp:bps){if(xbp>0&&xbp<a)targets.push_back(xbp+1);
else if(xbp>b&&xbp<N)targets.push_back(xbp);}
int hd=st.pi[a],tl=st.pi[b];for(int t=0;t<min(10,(int)cand_prev[hd].size());++t){int qp=st.pos[cand_prev[hd][t]];
if(qp<a-1)targets.push_back(qp+1);
else if(qp>b)targets.push_back(qp);}
for(int t=0;t<min(10,(int)cand_next[tl].size());++t){int qn=st.pos[cand_next[tl][t]];
if(qn<=a-1)targets.push_back(qn);
else if(qn>b+1)targets.push_back(qn-1);}
sort(targets.begin(),targets.end());targets.erase(unique(targets.begin(),targets.end()),targets.end());
for(int tpos:targets){if(tpos<a)eval_left(tpos);
else if(tpos>b)eval_right(tpos);}}
if(best_l1!=-1){st.apply_block_swap(best_l1,best_r1,best_r2,best_dG,best_dE,best_dC);
recompute_pm();improved=true;goto next_bp_round;}}}
next_bp_round:;}
if(N>=6){recompute_pm();
for(int a=1;a<=N-5;++a){if(elapsed_sec()>=HARD_STOP)return;
int u0=st.pi[a],u1=st.pi[a+1],u2=st.pi[a+2];
int lim_b=min({r_bnd[u0],max_succ[u0]-1,r_bnd[u1],max_succ[u1]-1,r_bnd[u2],max_succ[u2]-1})-2;
if(lim_b<a+3)continue;
int near_hi=min(lim_b,a+60);int best_b=-1;double best_obj=st.obj;ll best_dG=0,best_dE=0,best_dC=0;
auto try_eb3=[&](int b){if(b<a+3||b>lim_b)return;int v0=st.pi[b],v1=st.pi[b+1],v2=st.pi[b+2];
if(a<l_bnd[v0]||a>r_bnd[v0]||a+1<l_bnd[v1]||a+1>r_bnd[v1]||a+2<l_bnd[v2]||a+2>r_bnd[v2])return;
if(min_pred[v0]>=a||min_pred[v1]>=a||min_pred[v2]>=a)return;
ll dG,dE,dC;st.delta_equal_block_swap(a,b,3,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){
best_obj=no;best_b=b;best_dG=dG;best_dE=dE;best_dC=dC;}}};for(int b=a+3;b<=near_hi;++b)try_eb3(b);if(a>1){
int prv=st.pi[a-1];for(int j=0;j<min(10,(int)cand_next[prv].size());++j){int q=st.pos[cand_next[prv][j]];
if(q>near_hi)try_eb3(q);}}
if(best_b!=-1){st.apply_equal_block_swap(a,best_b,3,best_dG,best_dE,best_dC);
recompute_pm();improved=true;}}}
if(N>=4){recompute_pm();
for(int a=1;a<=N-3;++a){if(elapsed_sec()>=HARD_STOP)return;
int u0=st.pi[a],u1=st.pi[a+1];int lim_b=min(min(r_bnd[u0],max_succ[u0]-1)-1,min(r_bnd[u1],max_succ[u1]-1)-1);
if(lim_b<a+2)continue;
int best_b=-1;double best_obj=st.obj;ll best_dG=0,best_dE=0,best_dC=0;for(int b=a+2;b<=lim_b;++b){
int v0=st.pi[b],v1=st.pi[b+1];if(a<l_bnd[v0]||a>r_bnd[v0]||a+1<l_bnd[v1]||a+1>r_bnd[v1])continue;
if(min_pred[v0]>=a||min_pred[v1]>=a)continue;
ll dG,dE,dC;st.delta_equal_block_swap(a,b,2,dG,dE,dC);if(st.Cost+dC<=B){
double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);if(no>best_obj+1e-12){best_obj=no;best_b=b;
best_dG=dG;best_dE=dE;best_dC=dC;}}}
if(best_b!=-1){st.apply_equal_block_swap(a,best_b,2,best_dG,best_dE,best_dC);
recompute_pm();improved=true;}}}
if(N>=3){recompute_pm();
int max_rev=(M==0)?min(N,80):min(N,28);for(int a=1;a<=N-2;++a){if(elapsed_sec()>=HARD_STOP)return;
ll rev_G=0,rev_E=0,rev_C=0;int lim_b=min(N,a+max_rev-1),best_b=-1;double best_obj=st.obj;
ll best_dG=0,best_dE=0,best_dC=0;for(int b=a+1;b<=lim_b;++b){if(min_pred[st.pi[b]]>=a)break;
rev_G+=S_int[st.pi[b]][st.pi[b-1]]-S_int[st.pi[b-1]][st.pi[b]];
rev_E+=R_int[st.pi[b]][st.pi[b-1]]-R_int[st.pi[b-1]][st.pi[b]];
ll p_sub=st.prefP[b-1]-st.prefP[a-1],o_sub=st.prefO[b-1]-st.prefO[a-1];
rev_C+=O[st.pi[b]]*p_sub-p_in[st.pi[b]]*o_sub;if(b==a+1)continue;ll dG=rev_G,dE=rev_E,dC=rev_C;if(a>1){
dG+=S_int[st.pi[a-1]][st.pi[b]]-S_int[st.pi[a-1]][st.pi[a]];
dE+=R_int[st.pi[a-1]][st.pi[b]]-R_int[st.pi[a-1]][st.pi[a]];}
if(b<N){dG+=S_int[st.pi[a]][st.pi[b+1]]-S_int[st.pi[b]][st.pi[b+1]];
dE+=R_int[st.pi[a]][st.pi[b+1]]-R_int[st.pi[b]][st.pi[b+1]];}
if(st.Cost+dC<=B){double no=st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC);
if(no>best_obj+1e-12){bool ok=true;
for(int k=a;k<=b;++k){int np=a+b-k,u=st.pi[k];
if(np<l_bnd[u]||np>r_bnd[u]){ok=false;break;}}
if(ok){best_obj=no;best_b=b;
best_dG=dG;best_dE=dE;best_dC=dC;}}}}
if(best_b!=-1){st.apply_rev(a,best_b,best_dG,best_dE,best_dC);
recompute_pm();improved=true;}}}
if(!improved)break;}}
struct DPNode{double val;ll G,E,C;int8_t prev;};bool general_dp_solve_slots(State&st,const vector<int>&slots){
int K=(int)slots.size();if(K<2)return false;int full=(1<<K)-1;int items[12]={};char in_slots[MAXN]={};
for(int i=0;i<K;++i){items[i]=st.pi[slots[i]];
in_slots[slots[i]]=1;}
ll G_out=st.G_int,E_out=st.E_int;for(int t=0;t<K;++t){int p=slots[t],u=items[t];if(p>1&&!in_slots[p-1]){
G_out-=S_int[st.pi[p-1]][u];E_out-=R_int[st.pi[p-1]][u];}
if(p<N){G_out-=S_int[u][st.pi[p+1]];
E_out-=R_int[u][st.pi[p+1]];}}
ll F_prefO[MAXN],F_suffP[MAXN];F_prefO[0]=0;
for(int k=1;k<=N;++k)F_prefO[k]=F_prefO[k-1]+(in_slots[k]?0:O[st.pi[k]]);
F_suffP[N+1]=0;for(int k=N;k>=1;--k)F_suffP[k]=F_suffP[k+1]+(in_slots[k]?0:p_in[st.pi[k]]);
ll orig_cost_var=0,cur_subO=0;for(int t=0;t<K;++t){int p=slots[t],u=items[t];
orig_cost_var+=p_in[u]*F_prefO[p-1]+O[u]*F_suffP[p+1]+cur_subO*p_in[u];cur_subO+=O[u];}
ll C_out=st.Cost-orig_cost_var;int ipred[12];bool slot_ok[12][12];ll slot_C[12][12];for(int i=0;i<K;++i){
int u=items[i];ipred[i]=0;for(int j=0;j<K;++j)if(i!=j&&anc[u].test(items[j]))ipred[i]|=(1<<j);
int f_lo=l_bnd[u],f_hi=r_bnd[u];for(int a:in_nbr[u])if(!in_slots[st.pos[a]])f_lo=max(f_lo,st.pos[a]+1);
for(int v:out_nbr[u])if(!in_slots[st.pos[v]])f_hi=min(f_hi,st.pos[v]-1);
for(int t=0;t<K;++t){int p=slots[t];
slot_ok[i][t]=(f_lo<=p&&p<=f_hi);slot_C[i][t]=p_in[u]*F_prefO[p-1]+O[u]*F_suffP[p+1];}}
static vector<int>by_pc[12];static bool pc_init=false;if(!pc_init){for(int m=1;m<(1<<11);++m){
int pc=__builtin_popcount(m);if(pc<12)by_pc[pc].push_back(m);}
pc_init=true;}
static ll mask_O[1<<10];static DPNode dp[1<<10][10],dp_c[1<<10][10];mask_O[0]=0;for(int m=1;m<=full;++m){
int lsb=__builtin_ctz(m);mask_O[m]=mask_O[m^(1<<lsb)]+O[items[lsb]];}
const double NEG_INF=-1e18;for(int m=0;m<=full;++m){for(int l=0;l<K;++l){dp[m][l].val=NEG_INF;dp_c[m][l].C=B+1;}}
bool tight_budget=(st.Cost>(ll)(0.85*(double)B));{int p0=slots[0];bool fix_r=(p0<N&&!in_slots[p0+1]);
for(int i=0;i<K;++i){if(ipred[i]==0&&slot_ok[i][0]){ll g0=(p0>1)?S_int[st.pi[p0-1]][items[i]]:0;
ll e0=(p0>1)?R_int[st.pi[p0-1]][items[i]]:0;if(fix_r){g0+=S_int[items[i]][st.pi[p0+1]];
e0+=R_int[items[i]][st.pi[p0+1]];}
ll c0=slot_C[i][0];if(C_out+c0<=B){double v0=st.eval_obj(G_out+g0,E_out+e0,C_out+c0);dp[1<<i][i]={v0,g0,e0,c0,-1};
if(tight_budget)dp_c[1<<i][i]={v0,g0,e0,c0,-1};}}}}
for(int t=1;t<K;++t){int p=slots[t];
bool adj_prev=(p==slots[t-1]+1);bool fix_r=(p<N&&(t==K-1||!in_slots[p+1]));for(int m:by_pc[t]){if(m>full)break;
ll mO=mask_O[m];for(int last=0;last<K;++last){if(!((m>>last)&1))continue;const DPNode&cur=dp[m][last];
if(cur.val>NEG_INF*0.5){for(int nxt=0;nxt<K;++nxt){if((m>>nxt)&1)continue;
if(!slot_ok[nxt][t]||(ipred[nxt]&m)!=ipred[nxt])continue;
ll nC=cur.C+slot_C[nxt][t]+mO*p_in[items[nxt]];if(C_out+nC>B)continue;
ll nG=cur.G+(adj_prev?S_int[items[last]][items[nxt]]:S_int[st.pi[p-1]][items[nxt]]);
ll nE=cur.E+(adj_prev?R_int[items[last]][items[nxt]]:R_int[st.pi[p-1]][items[nxt]]);if(fix_r){
nG+=S_int[items[nxt]][st.pi[p+1]];nE+=R_int[items[nxt]][st.pi[p+1]];}
double nv=st.eval_obj(G_out+nG,E_out+nE,C_out+nC);int nm=m|(1<<nxt);
if(nv>dp[nm][nxt].val)dp[nm][nxt]={nv,nG,nE,nC,(int8_t)last};}}
if(tight_budget){const DPNode&curc=dp_c[m][last];
if(curc.C<=B){for(int nxt=0;nxt<K;++nxt){if((m>>nxt)&1)continue;
if(!slot_ok[nxt][t]||(ipred[nxt]&m)!=ipred[nxt])continue;
ll nC=curc.C+slot_C[nxt][t]+mO*p_in[items[nxt]];if(C_out+nC>B)continue;
ll nG=curc.G+(adj_prev?S_int[items[last]][items[nxt]]:S_int[st.pi[p-1]][items[nxt]]);
ll nE=curc.E+(adj_prev?R_int[items[last]][items[nxt]]:R_int[st.pi[p-1]][items[nxt]]);if(fix_r){
nG+=S_int[items[nxt]][st.pi[p+1]];nE+=R_int[items[nxt]][st.pi[p+1]];}
int nm=m|(1<<nxt);if(nC<dp_c[nm][nxt].C){double nv=st.eval_obj(G_out+nG,E_out+nE,C_out+nC);
dp_c[nm][nxt]={nv,nG,nE,nC,(int8_t)last};}}}}}}}
double best_exact=st.obj;int best_last=-1;bool use_c=false;for(int last=0;last<K;++last){
const DPNode&cand=dp[full][last];if(cand.val>best_exact+1e-12&&C_out+cand.C<=B){
best_exact=cand.val;best_last=last;use_c=false;}
if(tight_budget){const DPNode&candc=dp_c[full][last];
if(candc.C<=B&&C_out+candc.C<=B&&candc.val>best_exact+1e-12){best_exact=candc.val;best_last=last;use_c=true;}}}
if(best_last!=-1){int new_order[12];
int m=full,cur_l=best_last;for(int t=K-1;t>=0;--t){new_order[t]=items[cur_l];
int nxt_l=use_c?dp_c[m][cur_l].prev:dp[m][cur_l].prev;m^=(1<<cur_l);cur_l=nxt_l;}
for(int t=0;t<K;++t)st.pi[slots[t]]=new_order[t];
st.update_range(slots[0],slots[K-1]);const DPNode&res=use_c?dp_c[full][best_last]:dp[full][best_last];
st.G_int=G_out+res.G;st.E_int=E_out+res.E;st.Cost=C_out+res.C;st.obj=best_exact;return true;}
return false;}
bool macro_block_dp(State&st,const vector<int>&cuts){int K=(int)cuts.size()-1;if(K<2||K>10)return false;
int L=cuts[0]+1,R=cuts[K];int len[12],hd[12],tl[12],b_lo[12],b_hi[12];ll sumO[12],sumP[12];
bitset<MAXN>nodes[12],anc_union[12];for(int i=0;i<K;++i){int a=cuts[i]+1,b=cuts[i+1];len[i]=b-a+1;
if(len[i]<=0)return false;
hd[i]=st.pi[a];tl[i]=st.pi[b];sumO[i]=st.prefO[b]-st.prefO[a-1];sumP[i]=st.prefP[b]-st.prefP[a-1];b_lo[i]=L;
b_hi[i]=R-len[i]+1;nodes[i].reset();anc_union[i].reset();for(int d=0;d<len[i];++d){int u=st.pi[a+d];
nodes[i].set(u);anc_union[i]|=anc[u];b_lo[i]=max(b_lo[i],l_bnd[u]-d);b_hi[i]=min(b_hi[i],r_bnd[u]-d);}
if(b_lo[i]>b_hi[i])return false;}
int ipred[12];for(int i=0;i<K;++i){ipred[i]=0;for(int j=0;j<K;++j){
if(i!=j&&(anc_union[i]&nodes[j]).any())ipred[i]|=(1<<j);}}
ll G_out=st.G_int,E_out=st.E_int;if(L>1){G_out-=S_int[st.pi[L-1]][hd[0]];E_out-=R_int[st.pi[L-1]][hd[0]];}
for(int i=0;i<K-1;++i){G_out-=S_int[tl[i]][hd[i+1]];
E_out-=R_int[tl[i]][hd[i+1]];}
if(R<N){G_out-=S_int[tl[K-1]][st.pi[R+1]];
E_out-=R_int[tl[K-1]][st.pi[R+1]];}
ll orig_var_C=0,curO=0;for(int i=0;i<K;++i){orig_var_C+=curO*sumP[i];curO+=sumO[i];}
ll C_out=st.Cost-orig_var_C;static vector<int>by_pc[12];static bool pc_init=false;if(!pc_init){
for(int m=1;m<(1<<10);++m)by_pc[__builtin_popcount(m)].push_back(m);
pc_init=true;}
static ll mask_O[1<<10];static int mask_len[1<<10];static DPNode dp[1<<10][10],dp_c[1<<10][10];int full=(1<<K)-1;
mask_O[0]=0;mask_len[0]=0;for(int m=1;m<=full;++m){int lsb=__builtin_ctz(m);int pm=m^(1<<lsb);
mask_O[m]=mask_O[pm]+sumO[lsb];mask_len[m]=mask_len[pm]+len[lsb];}
const double NEG_INF=-1e18;for(int m=0;m<=full;++m){for(int l=0;l<K;++l){dp[m][l].val=NEG_INF;dp_c[m][l].C=B+1;}}
bool tight_budget=(st.Cost>(ll)(0.85*(double)B));for(int i=0;i<K;++i){if(ipred[i]==0&&b_lo[i]<=L&&L<=b_hi[i]){
ll g0=(L>1)?S_int[st.pi[L-1]][hd[i]]:0;ll e0=(L>1)?R_int[st.pi[L-1]][hd[i]]:0;if(C_out<=B){
double v0=st.eval_obj(G_out+g0,E_out+e0,C_out);dp[1<<i][i]={v0,g0,e0,0,-1};
if(tight_budget)dp_c[1<<i][i]={v0,g0,e0,0,-1};}}}
for(int t=1;t<K;++t){bool is_last=(t==K-1&&R<N);
for(int m:by_pc[t]){if(m>full)break;
ll mO=mask_O[m];int s=L+mask_len[m];for(int last=0;last<K;++last){if(!((m>>last)&1))continue;
const DPNode&cur=dp[m][last];if(cur.val>NEG_INF*0.5){for(int nxt=0;nxt<K;++nxt){if((m>>nxt)&1)continue;
if(s<b_lo[nxt]||s>b_hi[nxt]||(ipred[nxt]&m)!=ipred[nxt])continue;
ll nC=cur.C+mO*sumP[nxt];if(C_out+nC>B)continue;
ll nG=cur.G+S_int[tl[last]][hd[nxt]]+(is_last?S_int[tl[nxt]][st.pi[R+1]]:0);
ll nE=cur.E+R_int[tl[last]][hd[nxt]]+(is_last?R_int[tl[nxt]][st.pi[R+1]]:0);
double nv=st.eval_obj(G_out+nG,E_out+nE,C_out+nC);int nm=m|(1<<nxt);
if(nv>dp[nm][nxt].val)dp[nm][nxt]={nv,nG,nE,nC,(int8_t)last};}}
if(tight_budget){const DPNode&curc=dp_c[m][last];
if(curc.C<=B){for(int nxt=0;nxt<K;++nxt){if((m>>nxt)&1)continue;
if(s<b_lo[nxt]||s>b_hi[nxt]||(ipred[nxt]&m)!=ipred[nxt])continue;
ll nC=curc.C+mO*sumP[nxt];if(C_out+nC>B)continue;
ll nG=curc.G+S_int[tl[last]][hd[nxt]]+(is_last?S_int[tl[nxt]][st.pi[R+1]]:0);
ll nE=curc.E+R_int[tl[last]][hd[nxt]]+(is_last?R_int[tl[nxt]][st.pi[R+1]]:0);int nm=m|(1<<nxt);
if(nC<dp_c[nm][nxt].C){double nv=st.eval_obj(G_out+nG,E_out+nE,C_out+nC);
dp_c[nm][nxt]={nv,nG,nE,nC,(int8_t)last};}}}}}}}
double best_exact=st.obj;int best_last=-1;bool use_c=false;for(int last=0;last<K;++last){
const DPNode&cand=dp[full][last];if(cand.val>best_exact+1e-12&&C_out+cand.C<=B){
best_exact=cand.val;best_last=last;use_c=false;}
if(tight_budget){const DPNode&candc=dp_c[full][last];
if(candc.C<=B&&C_out+candc.C<=B&&candc.val>best_exact+1e-12){best_exact=candc.val;best_last=last;use_c=true;}}}
if(best_last!=-1){int ord[12],m=full,cur_l=best_last;
for(int t=K-1;t>=0;--t){ord[t]=cur_l;
int nxt_l=use_c?dp_c[m][cur_l].prev:dp[m][cur_l].prev;m^=(1<<cur_l);cur_l=nxt_l;}
vector<int>buf;buf.reserve(R-L+1);for(int t=0;t<K;++t){int a=cuts[ord[t]]+1,b=cuts[ord[t]+1];
for(int p=a;p<=b;++p)buf.push_back(st.pi[p]);}
for(int i=0;i<(int)buf.size();++i)st.pi[L+i]=buf[i];
st.update_range(L,R);const DPNode&res=use_c?dp_c[full][best_last]:dp[full][best_last];st.G_int=G_out+res.G;
st.E_int=E_out+res.E;st.Cost=C_out+res.C;st.obj=best_exact;return true;}
return false;}
bool macro_block_dp_pass(State&st,RNG&rng,int rounds){if(N<10)return false;bool any=false;
for(int r=0;r<rounds;++r){if(elapsed_sec()>=HARD_STOP)break;
double wR=2e-6*(double)(Q_total_int+st.G_int);int L=1,R=N;if(r>=2&&N>40){
int span=(r%3==0)?rng.range(max(40,N/2),N):rng.range(30,min(N,220));L=rng.range(1,N-span+1);R=L+span-1;}
if(R-L+1<4)continue;
vector<pair<double,int>>ed;ed.reserve(R-L);int mtype=(r==0)?0:(r%3);
double noise=(r==0)?0.0:((mtype==1)?max(2000.0,est_S_mean*1.5):max(200.0,est_S_mean*0.25));for(int k=L;k<R;++k){
double sc=(double)S_int[st.pi[k]][st.pi[k+1]]-wR*(double)R_int[st.pi[k]][st.pi[k+1]];
if(noise>0.0)sc+=rng.next_double()*noise;
ed.push_back({sc,k});}
sort(ed.begin(),ed.end());int take=min((mtype==2&&(int)ed.size()>=7)?7:9,(int)ed.size());vector<int>cuts;
cuts.reserve(12);cuts.push_back(L-1);for(int i=0;i<take;++i)cuts.push_back(ed[i].second);cuts.push_back(R);
sort(cuts.begin(),cuts.end());cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());
if(mtype==2&&(int)cuts.size()<11){int best_i=-1,best_len=3;
for(int i=0;i+1<(int)cuts.size();++i){int len=cuts[i+1]-cuts[i];
if(len>best_len){best_len=len;best_i=i;}}
if(best_i!=-1){int a=cuts[best_i]+1,b=cuts[best_i+1];
cuts.push_back(rng.range(a,b-1));if((int)cuts.size()<11&&b-a>=4)cuts.push_back(rng.range(a,b-1));
sort(cuts.begin(),cuts.end());cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());}}
if(macro_block_dp(st,cuts))any=true;}
return any;}
bool two_window_dp_pass(State&st,RNG&rng,int rounds){if(N<12)return false;bool any=false;
double wR=2e-6*(double)(Q_total_int+st.G_int);for(int r=0;r<rounds;++r){if(elapsed_sec()>=HARD_STOP)break;
vector<int>slots;int kind=r%7;if(kind==0){vector<pair<double,int>>bad;bad.reserve(N-1);for(int k=1;k<N;++k){
double sc=(double)S_int[st.pi[k]][st.pi[k+1]]-wR*(double)R_int[st.pi[k]][st.pi[k+1]];
bad.push_back({sc+rng.next_double()*2000.0,k});}
sort(bad.begin(),bad.end());int k1=bad[0].second;int a1=max(1,min(N-4,k1-2)),a2=-1;
for(int i=1;i<(int)bad.size();++i){int c2=max(1,min(N-4,bad[i].second-2));
if(c2>a1+5||a1>c2+5){a2=c2;break;}}
if(a2==-1)continue;
if(a1>a2)swap(a1,a2);
for(int t=0;t<5;++t)slots.push_back(a1+t);
for(int t=0;t<5;++t)slots.push_back(a2+t);
}else if(kind==1){int a1=rng.range(1,N-10),a2=rng.range(a1+6,N-4);for(int t=0;t<5;++t)slots.push_back(a1+t);
for(int t=0;t<5;++t)slots.push_back(a2+t);
}else if(kind==2){int p1=rng.range(1,N),u=st.pi[p1];if(cand_next[u].empty())continue;
int y=cand_next[u][rng.next_int(min(6,(int)cand_next[u].size()))];int p2=st.pos[y];
int a1=max(1,min(N-4,p1-2)),a2=max(1,min(N-4,p2-2));if(abs(a1-a2)<=5)continue;if(a1>a2)swap(a1,a2);
for(int t=0;t<5;++t)slots.push_back(a1+t);
for(int t=0;t<5;++t)slots.push_back(a2+t);
}else if(kind==3){char used[MAXN]={};vector<int>starts;for(int t=0;t<50&&(int)starts.size()<5;++t){
int p=rng.range(1,N-1);if(used[p]||used[p+1]||(p>1&&used[p-1])||(p+2<=N&&used[p+2]))continue;used[p]=used[p+1]=1;
starts.push_back(p);}
if((int)starts.size()<2)continue;
sort(starts.begin(),starts.end());for(int p:starts){slots.push_back(p);slots.push_back(p+1);}
}else if(kind==4){char used[MAXN]={};vector<int>starts;for(int t=0;t<50&&(int)starts.size()<3;++t){
int a=rng.range(1,N-2);if(used[a]||used[a+1]||used[a+2]||(a>1&&used[a-1])||(a+3<=N&&used[a+3]))continue;
used[a]=used[a+1]=used[a+2]=1;starts.push_back(a);}
if((int)starts.size()<2)continue;
sort(starts.begin(),starts.end());for(int a:starts){slots.push_back(a);slots.push_back(a+1);slots.push_back(a+2);}
}else if(kind==5){int best_e=1,best_l=N;double be=-1e30,bl=-1e30;for(int t=0;t<24;++t){
int p=rng.range(1,N),u=st.pi[p];double cs=(double)O[u]*avg_pin-avg_O*(double)p_in[u];double es=cs*(double)(N-p);
double ls=-cs*(double)(p-1);if(es>be){be=es;best_e=p;}
if(ls>bl){bl=ls;best_l=p;}}
int a1=max(1,min(N-4,best_e-2)),a2=max(1,min(N-4,best_l-2));if(abs(a1-a2)<=5)continue;if(a1>a2)swap(a1,a2);
for(int t=0;t<5;++t)slots.push_back(a1+t);
for(int t=0;t<5;++t)slots.push_back(a2+t);
}else{int p1=rng.range(1,max(1,N-3));char used[MAXN]={};for(int t=0;t<4;++t){slots.push_back(p1+t);used[p1+t]=1;}
for(int t=0;t<4&&(int)slots.size()<10;++t){int u=st.pi[p1+t];
if(!cand_next[u].empty()){int y=cand_next[u][rng.next_int(min(5,(int)cand_next[u].size()))];
int q=st.pos[y];if(!used[q]){slots.push_back(q);used[q]=1;}}
if((int)slots.size()<10&&!cand_prev[u].empty()){int y=cand_prev[u][rng.next_int(min(5,(int)cand_prev[u].size()))];
int q=st.pos[y];if(!used[q]){slots.push_back(q);used[q]=1;}}}
while((int)slots.size()<10&&(int)slots.size()<N){int q=rng.range(1,N);
if(!used[q]){slots.push_back(q);used[q]=1;}}
sort(slots.begin(),slots.end());}
if(general_dp_solve_slots(st,slots)){any=true;
wR=2e-6*(double)(Q_total_int+st.G_int);}}
return any;}
bool shift_and_dp_pass(State&st,RNG&rng,int rounds){if(N<12)return false;bool any=false;State bak=st;
for(int r=0;r<rounds;++r){if(elapsed_sec()>=HARD_STOP)break;
int p=rng.range(1,N),x=st.pi[p];int lo=l_bnd[x],hi=r_bnd[x];for(int u:in_nbr[x])lo=max(lo,st.pos[u]+1);
for(int v:out_nbr[x])hi=min(hi,st.pos[v]-1);
if(lo>=hi)continue;
int q=p;int mode=r&3;if(mode==0&&!cand_next[x].empty()){
int y=cand_next[x][rng.next_int(min(6,(int)cand_next[x].size()))];int py=st.pos[y];q=(py>p)?(py-1):py;
}else if(mode==1&&!cand_prev[x].empty()){int y=cand_prev[x][rng.next_int(min(6,(int)cand_prev[x].size()))];
int py=st.pos[y];q=(py<p)?(py+1):py;}else if(mode==2){double cs=(double)O[x]*avg_pin-avg_O*(double)p_in[x];
q=(cs>0)?rng.range(max(lo,(p+hi)/2),hi):rng.range(lo,min(hi,(lo+p)/2));}else{q=rng.range(lo,hi);}
if(q<lo||q>hi||abs(q-p)<=3)continue;
int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;if(!check_block_swap_valid(st,l1,r1,r2))continue;ll dG,dE,dC;
st.delta_block_swap(l1,r1,r2,dG,dE,dC);st.apply_block_swap(l1,r1,r2,dG,dE,dC);vector<int>slots;
int a1=(q>p)?max(1,min(N-3,p-2)):max(1,min(N-3,p-1));int a2=max(1,min(N-4,q-2));
for(int t=0;t<4;++t)slots.push_back(a1+t);
for(int t=0;t<5;++t)slots.push_back(a2+t);
sort(slots.begin(),slots.end());slots.erase(unique(slots.begin(),slots.end()),slots.end());
if(st.Cost>B)st.obj=-1e18;
general_dp_solve_slots(st,slots);if(st.Cost<=B&&st.obj>bak.obj+1e-12){bak=st;any=true;}else{st=bak;}}
return any;}
bool window_dp_pass(State&st,int W_max,int stride){if(N<2)return false;bool any=false;int W=min(W_max,N);
vector<int>starts;for(int a=1;a<=N-W+1;a+=stride)starts.push_back(a);
if(!starts.empty()&&starts.back()!=N-W+1)starts.push_back(N-W+1);
for(int a:starts){if(elapsed_sec()>=HARD_STOP)break;
vector<int>slots(W);iota(slots.begin(),slots.end(),a);if(general_dp_solve_slots(st,slots))any=true;}
return any;}
struct NonAdjNode{double val;ll G,E,C;int8_t pick;};bool nonadj_dp_solve_slots(State&st,const vector<int>&slots){
int K=(int)slots.size();if(K<2)return false;int full=(1<<K)-1;int items[16]={};char in_slots[MAXN]={};
for(int i=0;i<K;++i){items[i]=st.pi[slots[i]];
in_slots[slots[i]]=1;}
ll G_out=st.G_int,E_out=st.E_int;for(int t=0;t<K;++t){int p=slots[t],u=items[t];
if(p>1){G_out-=S_int[st.pi[p-1]][u];E_out-=R_int[st.pi[p-1]][u];}
if(p<N){G_out-=S_int[u][st.pi[p+1]];E_out-=R_int[u][st.pi[p+1]];}}
ll F_prefO[MAXN],F_suffP[MAXN];F_prefO[0]=0;
for(int k=1;k<=N;++k)F_prefO[k]=F_prefO[k-1]+(in_slots[k]?0:O[st.pi[k]]);
F_suffP[N+1]=0;for(int k=N;k>=1;--k)F_suffP[k]=F_suffP[k+1]+(in_slots[k]?0:p_in[st.pi[k]]);
ll orig_cost_var=0,cur_subO=0;for(int t=0;t<K;++t){int p=slots[t],u=items[t];
orig_cost_var+=p_in[u]*F_prefO[p-1]+O[u]*F_suffP[p+1]+cur_subO*p_in[u];cur_subO+=O[u];}
ll C_out=st.Cost-orig_cost_var;int ipred[16];bool slot_ok[16][16];ll slot_G[16][16],slot_E[16][16],slot_C[16][16];
for(int i=0;i<K;++i){int u=items[i];
ipred[i]=0;for(int j=0;j<K;++j)if(i!=j&&anc[u].test(items[j]))ipred[i]|=(1<<j);int f_lo=l_bnd[u],f_hi=r_bnd[u];
for(int a:in_nbr[u])if(!in_slots[st.pos[a]])f_lo=max(f_lo,st.pos[a]+1);
for(int v:out_nbr[u])if(!in_slots[st.pos[v]])f_hi=min(f_hi,st.pos[v]-1);
for(int t=0;t<K;++t){int p=slots[t];
slot_ok[i][t]=(f_lo<=p&&p<=f_hi);if(slot_ok[i][t]){ll g=0,e=0;
if(p>1){g+=S_int[st.pi[p-1]][u];e+=R_int[st.pi[p-1]][u];}
if(p<N){g+=S_int[u][st.pi[p+1]];e+=R_int[u][st.pi[p+1]];}
slot_G[i][t]=g;slot_E[i][t]=e;slot_C[i][t]=p_in[u]*F_prefO[p-1]+O[u]*F_suffP[p+1];}}}
static ll mask_O[1<<14];static NonAdjNode dp[1<<14],dp_c[1<<14];mask_O[0]=0;for(int m=1;m<=full;++m){
int lsb=__builtin_ctz(m);mask_O[m]=mask_O[m^(1<<lsb)]+O[items[lsb]];}
const double NEG_INF=-1e18;for(int m=0;m<=full;++m){dp[m].val=NEG_INF;dp_c[m].C=B+1;}
dp[0]={st.eval_obj(G_out,E_out,C_out),0,0,0,-1};bool tight_budget=(st.Cost>(ll)(0.85*(double)B));
if(tight_budget)dp_c[0]={dp[0].val,0,0,0,-1};
for(int m=0;m<full;++m){int t=__builtin_popcount(m);
ll mO=mask_O[m];if(dp[m].val>NEG_INF*0.5){const NonAdjNode&cur=dp[m];for(int nxt=0;nxt<K;++nxt){
if((m>>nxt)&1)continue;
if(!slot_ok[nxt][t]||(ipred[nxt]&m)!=ipred[nxt])continue;
ll nC=cur.C+slot_C[nxt][t]+mO*p_in[items[nxt]];if(C_out+nC>B)continue;
ll nG=cur.G+slot_G[nxt][t],nE=cur.E+slot_E[nxt][t];double nv=st.eval_obj(G_out+nG,E_out+nE,C_out+nC);
int nm=m|(1<<nxt);if(nv>dp[nm].val)dp[nm]={nv,nG,nE,nC,(int8_t)nxt};}}
if(tight_budget&&dp_c[m].C<=B){const NonAdjNode&curc=dp_c[m];
for(int nxt=0;nxt<K;++nxt){if((m>>nxt)&1)continue;
if(!slot_ok[nxt][t]||(ipred[nxt]&m)!=ipred[nxt])continue;
ll nC=curc.C+slot_C[nxt][t]+mO*p_in[items[nxt]];if(C_out+nC>B)continue;
ll nG=curc.G+slot_G[nxt][t],nE=curc.E+slot_E[nxt][t];int nm=m|(1<<nxt);if(nC<dp_c[nm].C){
double nv=st.eval_obj(G_out+nG,E_out+nE,C_out+nC);dp_c[nm]={nv,nG,nE,nC,(int8_t)nxt};}}}}
bool use_c=false;double best_val=st.obj;
if(dp[full].val>best_val+1e-12&&C_out+dp[full].C<=B){best_val=dp[full].val;use_c=false;}
if(tight_budget&&dp_c[full].C<=B&&C_out+dp_c[full].C<=B&&dp_c[full].val>best_val+1e-12){
best_val=dp_c[full].val;use_c=true;}
if(best_val>st.obj+1e-12){int new_order[16],m=full;
for(int t=K-1;t>=0;--t){int pk=use_c?dp_c[m].pick:dp[m].pick;
new_order[t]=items[pk];m^=(1<<pk);}
for(int t=0;t<K;++t)st.pi[slots[t]]=new_order[t];
st.update_range(slots[0],slots[K-1]);const NonAdjNode&res=use_c?dp_c[full]:dp[full];st.G_int=G_out+res.G;
st.E_int=E_out+res.E;st.Cost=C_out+res.C;st.obj=best_val;return true;}
return false;}
bool nonadj_dp_pass(State&st,RNG&rng,int rounds,int K_max=13){if(N<4)return false;bool any=false;
int K=min(K_max,(N+1)/2);if(K<2)return false;double wR=2e-6*(double)(Q_total_int+st.G_int);
for(int r=0;r<rounds;++r){if(elapsed_sec()>=HARD_STOP)break;
vector<int>slots;char blocked[MAXN]={};auto try_add=[&](int p){
if(p<1||p>N||blocked[p]||(int)slots.size()>=K)return;
slots.push_back(p);blocked[p]=1;if(p>1)blocked[p-1]=1;if(p<N)blocked[p+1]=1;};int kind=r%5;if(kind==0){
vector<pair<double,int>>bad;bad.reserve(N);for(int p=1;p<=N;++p){int u=st.pi[p],cnt=0;double sc=0.0;
if(p>1){sc+=(double)S_int[st.pi[p-1]][u]-wR*(double)R_int[st.pi[p-1]][u];cnt++;}
if(p<N){sc+=(double)S_int[u][st.pi[p+1]]-wR*(double)R_int[u][st.pi[p+1]];cnt++;}
bad.push_back({sc/max(1,cnt)+rng.next_double()*500.0,p});}
sort(bad.begin(),bad.end());for(auto&pr:bad){try_add(pr.second);if((int)slots.size()==K)break;}
}else if(kind==1&&N>=2*K){int start=rng.range(1,N-2*K+2);for(int t=0;t<K;++t)slots.push_back(start+2*t);
}else if(kind==2){int p0=rng.range(1,N),u=st.pi[p0];try_add(p0);int lim=min(8,(int)cand_next[u].size());
for(int j=0;j<lim;++j){int q=st.pos[cand_next[u][j]];if(q>1)try_add(q-1);}
lim=min(8,(int)cand_prev[u].size());for(int j=0;j<lim;++j){int q=st.pos[cand_prev[u][j]];if(q<N)try_add(q+1);}
for(int t=0;t<40&&(int)slots.size()<K;++t)try_add(rng.range(1,N));
for(int p=1;p<=N&&(int)slots.size()<K;++p)try_add(p);
}else if(kind==3){vector<int>avail(N);iota(avail.begin(),avail.end(),1);
shuffle(avail.begin(),avail.end(),mt19937_64(rng.next()));
for(int p:avail){try_add(p);if((int)slots.size()==K)break;}
}else{vector<pair<double,int>>mis;mis.reserve(N);double denom=(double)max(1,N-1);for(int p=1;p<=N;++p){
int u=st.pi[p];double rel_p=(double)(p-1)/denom-0.5;double cs=(double)O[u]*avg_pin-avg_O*(double)p_in[u];
double mscore=-rel_p*cs*(0.7+0.6*rng.next_double());mis.push_back({mscore,p});}
sort(mis.rbegin(),mis.rend());for(auto&pr:mis){try_add(pr.second);if((int)slots.size()==K)break;}}
sort(slots.begin(),slots.end());if(nonadj_dp_solve_slots(st,slots)){any=true;
wR=2e-6*(double)(Q_total_int+st.G_int);}}
return any;}
void exact_small_solve(State&best_st,bool&found){int indeg[15];char used[15];int cur[15];
for(int i=1;i<=N;++i){indeg[i]=(int)in_nbr[i].size();used[i]=0;}
ll nodes=0;const ll MAX_NODES=1500000;
function<void(int,int,ll,ll,ll,ll)>dfs=[&](int k,int prv,ll g,ll e,ll sumO,ll cost){if(++nodes>MAX_NODES)return;
if(k>N){double obj=best_st.eval_obj(g,e,cost);
if(!found||obj>best_st.obj){found=true;
for(int i=1;i<=N;++i)best_st.pi[i]=cur[i];
best_st.recompute();}
return;}
for(int u=1;u<=N;++u){if(!used[u]&&indeg[u]==0&&l_bnd[u]<=k&&k<=r_bnd[u]){ll nc=cost+sumO*p_in[u];
if(nc>B)continue;
used[u]=1;cur[k]=u;for(int v:out_nbr[u])indeg[v]--;
dfs(k+1,u,g+(prv?S_int[prv][u]:0),e+(prv?R_int[prv][u]:0),sumO+O[u],nc);for(int v:out_nbr[u])indeg[v]++;used[u]=0;
if(nodes>MAX_NODES)return;}}};
dfs(1,0,0,0,0,C0);}
void run_sa(State&st,State&global_best,RNG&rng,double duration_sec,double temp_scale,chrono::steady_clock::time_point start_tp,double hard_limit){
if(N<=1)return;
double sa_start=chrono::duration<double>(chrono::steady_clock::now()-start_tp).count();
double sa_end=min(hard_limit,sa_start+duration_sec);if(sa_end<=sa_start+1e-4)return;vector<double>dfs;
dfs.reserve(400);for(int t=0;t<400;++t){int p=rng.range(1,N),q=rng.range(max(1,p-16),min(N,p+16));if(p==q)continue;
if(p>q)swap(p,q);
if(check_swap_valid(st,p,q)){ll dG,dE,dC;
st.delta_swap(p,q,dG,dE,dC);dfs.push_back(fabs(st.eval_obj(st.G_int+dG,st.E_int+dE,st.Cost+dC)-st.obj));}}
double med_df=0.005;if(!dfs.empty()){nth_element(dfs.begin(),dfs.begin()+dfs.size()/2,dfs.end());
med_df=dfs[dfs.size()/2];}
double T0=max(5e-5,min(0.08,med_df*1.5*temp_scale));double T1=min(1e-5,T0*3.5e-3);double T=T0;
auto pen_obj=[&](const State&s,ll g,ll e,ll c,double lam)->double{double v=s.eval_obj(g,e,c);
if(c>B)v-=lam*((double)(c-B)*invB);
return v;};double lam=25.0;double cur_pen=pen_obj(st,st.G_int,st.E_int,st.Cost,lam);
ll cur_QG_i=Q_total_int+st.G_int;double invQG=(cur_QG_i>0)?1.0/(double)cur_QG_i:1.0;
double cur_pen_C=(st.Cost>B)?lam*(double)(st.Cost-B)*invB:0.0;double wR_cur=2e-6*(double)cur_QG_i;
bool cand_refreshed=false;int rev_prob=(M==0)?9:4;auto pick_skewed=[&](int sz)->int{double u=rng.next_double();
return min(sz-1,(int)(sz*u*u));};auto fast_accept=[&](ll dG,ll dE,ll dC,double&new_pen_C)->bool{ll newC=st.Cost+dC;
new_pen_C=(newC>B)?lam*(double)(newC-B)*invB:0.0;double diff;if(cur_QG_i>0&&cur_QG_i+dG>0){
double x=(double)dG*invQG;if(fabs(x)<0.05){double dlog=x*(1.0-x*(0.5-x*((1.0/3.0)-0.25*x)));
diff=dlog-(double)dC*invB-2e-6*(double)dE+cur_pen_C-new_pen_C;}else{
diff=pen_obj(st,st.G_int+dG,st.E_int+dE,newC,lam)-cur_pen;}
}else{diff=pen_obj(st,st.G_int+dG,st.E_int+dE,newC,lam)-cur_pen;}
if(diff>=0.0)return true;
if(diff<=-18.0*T)return false;
double z=-diff/T;double u=rng.next_double();double poly=1.0+z*(1.0+z*(0.5+z*((1.0/6.0)+z*(1.0/24.0))));
if(u*poly>=1.0)return false;
return u<exp(-z);};auto sync_accept=[&](double new_pen_C){cur_QG_i=Q_total_int+st.G_int;
invQG=(cur_QG_i>0)?1.0/(double)cur_QG_i:1.0;cur_pen_C=new_pen_C;cur_pen=st.obj-cur_pen_C;
wR_cur=2e-6*(double)cur_QG_i;if(st.Cost<=B&&st.obj>global_best.obj)global_best=st;};
auto try_bs=[&](int l1,int r1,int r2){ll dG,dE,dC;st.delta_block_swap(l1,r1,r2,dG,dE,dC);double new_pen_C;
if(!fast_accept(dG,dE,dC,new_pen_C))return;
if(!check_block_swap_valid(st,l1,r1,r2))return;
st.apply_block_swap(l1,r1,r2,dG,dE,dC);sync_accept(new_pen_C);};auto try_sw=[&](int a,int b){if(a>b)swap(a,b);
if(a==b)return;
int x=st.pi[a],y=st.pi[b];if(b<l_bnd[x]||b>r_bnd[x]||a<l_bnd[y]||a>r_bnd[y])return;ll dG,dE,dC;
st.delta_swap(a,b,dG,dE,dC);double new_pen_C;if(!fast_accept(dG,dE,dC,new_pen_C))return;
for(int v:out_nbr[x])if(st.pos[v]<=b)return;
for(int u:in_nbr[y])if(st.pos[u]>=a)return;
st.apply_swap(a,b,dG,dE,dC);sync_accept(new_pen_C);};auto try_rv=[&](int a,int b){
if(!check_rev_valid(st,a,b))return;
ll dG,dE,dC;st.delta_rev(a,b,dG,dE,dC);double new_pen_C;if(!fast_accept(dG,dE,dC,new_pen_C))return;
st.apply_rev(a,b,dG,dE,dC);sync_accept(new_pen_C);};for(ll iter=0;;++iter){if((iter&511)==0){
double now=chrono::duration<double>(chrono::steady_clock::now()-start_tp).count();if(now>=sa_end)break;
double frac=(now-sa_start)/(sa_end-sa_start);T=T0*pow(T1/T0,frac);lam=20.0+100.0*frac;
cur_QG_i=Q_total_int+st.G_int;invQG=(cur_QG_i>0)?1.0/(double)cur_QG_i:1.0;
cur_pen_C=(st.Cost>B)?lam*(double)(st.Cost-B)*invB:0.0;cur_pen=st.obj-cur_pen_C;wR_cur=2e-6*(double)cur_QG_i;
if(!cand_refreshed&&frac>=0.35&&N>=20){build_candidates(global_best.G_int);
cand_refreshed=true;}}
int mv=rng.next_int(100);if(mv<21){int p=rng.range(1,N),x=st.pi[p];int lo=l_bnd[x],hi=r_bnd[x];
for(int u:in_nbr[x])lo=max(lo,st.pos[u]+1);
for(int v:out_nbr[x])hi=min(hi,st.pos[v]-1);
if(lo>=hi)continue;
int q=rng.next_int(2)?rng.range(max(lo,p-20),min(hi,p+20)):rng.range(lo,hi);if(q==p)continue;
if(q<p)try_bs(q,p-1,p);
else try_bs(p,p,q);
}else if(mv<41){int p=rng.range(1,N);int q=rng.next_int(2)?rng.range(max(1,p-24),min(N,p+24)):rng.range(1,N);
try_sw(p,q);}else if(mv<82){int p=rng.range(1,N),x=st.pi[p];if(rng.next_int(2)&&!cand_next[x].empty()){
int y=cand_next[x][pick_skewed((int)cand_next[x].size())],q=st.pos[y];if(q==p+1)continue;int sub=rng.next_int(4);
if(sub==0){if(q>p+1)try_bs(p+1,q-1,q);
else try_bs(q,q,p);
}else if(sub==1&&p<N){try_sw(p+1,q);}else if(sub==2&&q>p+1&&q-(p+1)<=24){try_rv(p+1,q);}else if(N>=4){
if(rng.next_int(4)>0){double base_sc=(p<N)?((double)S_int[x][st.pi[p+1]]-wR_cur*(double)R_int[x][st.pi[p+1]]):0.0;
double edge_xy=(double)S_int[x][y]-wR_cur*(double)R_int[x][y];double thresh=max(base_sc,0.35*edge_xy);int end_q=q;
int cap=(q>p+1)?min(N,q+30):min(p-1,q+30);while(end_q<cap){
double sc=(double)S_int[st.pi[end_q]][st.pi[end_q+1]]-wR_cur*(double)R_int[st.pi[end_q]][st.pi[end_q+1]];
if(sc<=thresh)break;
end_q++;}
if(q>p+1)try_bs(p+1,q-1,end_q);
else if(end_q<p)try_bs(q,end_q,p);
}else{int L=rng.range(2,min(5,N-1));if(q>p+1&&q+L-1<=N)try_bs(p+1,q-1,q+L-1);
else if(q+L-1<p)try_bs(q,q+L-1,p);}}
}else if(!cand_prev[x].empty()){int y=cand_prev[x][pick_skewed((int)cand_prev[x].size())],q=st.pos[y];
if(q==p-1)continue;
int sub=rng.next_int(4);if(sub==0){if(q<p-1)try_bs(q,q,p-1);
else try_bs(p,q-1,q);
}else if(sub==1&&p>1){try_sw(q,p-1);}else if(sub==2&&q<p-1&&(p-1)-q<=24){try_rv(q,p-1);}else if(N>=4){
if(rng.next_int(4)>0){double base_sc=(p>1)?((double)S_int[st.pi[p-1]][x]-wR_cur*(double)R_int[st.pi[p-1]][x]):0.0;
double edge_yx=(double)S_int[y][x]-wR_cur*(double)R_int[y][x];double thresh=max(base_sc,0.35*edge_yx);int beg_q=q;
int lo_cap=(q<p-1)?max(1,q-30):max(p+1,q-30);while(beg_q>lo_cap){
double sc=(double)S_int[st.pi[beg_q-1]][st.pi[beg_q]]-wR_cur*(double)R_int[st.pi[beg_q-1]][st.pi[beg_q]];
if(sc<=thresh)break;
beg_q--;}
if(q<p-1)try_bs(beg_q,q,p-1);
else if(beg_q>p)try_bs(p,beg_q-1,q);
}else{int L=rng.range(2,min(5,N-1));if(q<p-1&&q-L+1>=1)try_bs(q-L+1,q,p-1);
else if(q-L+1>p)try_bs(p,q-L,q);}}}
}else if(mv<100-rev_prob){if(N<3)continue;if(N>=4&&rng.next_int(3)==0){int L=rng.range(2,min(3,N/2));
int a=rng.range(1,N-2*L+1),b=rng.range(a+L,N-L+1);ll dG,dE,dC;st.delta_equal_block_swap(a,b,L,dG,dE,dC);
double new_pen_C;if(!fast_accept(dG,dE,dC,new_pen_C))continue;if(!check_equal_block_swap_valid(st,a,b,L))continue;
st.apply_equal_block_swap(a,b,L,dG,dE,dC);sync_accept(new_pen_C);}else{
int L=rng.range(2,min(10,N-1)),a=rng.range(1,N-L+1),b=a+L-1;if(rng.next_int(2)&&a>1){
int q=rng.next_int(2)?rng.range(max(1,a-30),a-1):rng.range(1,a-1);try_bs(q,a-1,b);}else if(b<N){
int r=rng.next_int(2)?rng.range(b+1,min(N,b+30)):rng.range(b+1,N);try_bs(a,b,r);}}
}else{if(N<3)continue;int L=rng.range(2,min(20,N)),a=rng.range(1,N-L+1);try_rv(a,a+L-1);}}}
void perturb(State&st,RNG&rng,int kicks){if(N<=2)return;for(int k=0;k<kicks;++k){if(rng.next_int(2)){
int p=rng.range(1,N),x=st.pi[p];int lo=l_bnd[x],hi=r_bnd[x];for(int u:in_nbr[x])lo=max(lo,st.pos[u]+1);
for(int v:out_nbr[x])hi=min(hi,st.pos[v]-1);
if(lo>=hi)continue;
int q=rng.range(lo,hi);if(q==p)continue;int l1=(q<p)?q:p,r1=(q<p)?(p-1):p,r2=(q<p)?p:q;
if(check_block_swap_valid(st,l1,r1,r2)){ll dG,dE,dC;
st.delta_block_swap(l1,r1,r2,dG,dE,dC);st.apply_block_swap(l1,r1,r2,dG,dE,dC);}
}else{int L=rng.range(2,min(10,N-1)),a=rng.range(1,N-L+1),b=a+L-1;int l1,r1,r2;
if(rng.next_int(2)&&a>1){l1=rng.range(1,a-1);r1=a-1;r2=b;}
else if(b<N){l1=a;r1=b;r2=rng.range(b+1,N);}
else continue;
if(check_block_swap_valid(st,l1,r1,r2)){ll dG,dE,dC;
st.delta_block_swap(l1,r1,r2,dG,dE,dC);st.apply_block_swap(l1,r1,r2,dG,dE,dC);}}}}
int main(){g_start_tp=chrono::steady_clock::now();auto start_tp=g_start_tp;FastIn in;N=(int)in.read_ll();
L0=in.read_ll();B=in.read_ll();invB=1.0/(double)B;for(int i=1;i<=N;++i){Q_int[i]=in.read_s3();O[i]=in.read_ll();
p_in[i]=in.read_ll();p_out[i]=in.read_ll();Q_total_int+=Q_int[i];C0+=p_in[i]*L0+p_out[i]*O[i];avg_O+=(double)O[i];
avg_pin+=(double)p_in[i];}
avg_O/=(double)N;avg_pin/=(double)N;double sum_S=0.0;for(int i=1;i<=N;++i){for(int j=1;j<=N;++j){
S_int[i][j]=(int)in.read_s3();if(i!=j)sum_S+=(double)S_int[i][j];}}
est_S_mean=(N>1)?sum_S/(double)((ll)N*(N-1)):0.0;
for(int i=1;i<=N;++i)for(int j=1;j<=N;++j)R_int[i][j]=(int)in.read_s3();
M=(int)in.read_ll();for(int i=0;i<M;++i){int u=(int)in.read_ll(),v=(int)in.read_ll();out_nbr[u].push_back(v);
in_nbr[v].push_back(u);}
for(int i=1;i<=N;++i){l_orig[i]=(int)in.read_ll();
r_orig[i]=(int)in.read_ll();}
tighten_intervals();RNG rng(133742069ULL^(uint64_t)(N*1000003LL+M*9176LL+L0));State best_valid;
bool has_valid=false;State best_int_only;bool has_int_only=false;if(N<=9){exact_small_solve(best_valid,has_valid);
if(has_valid){for(int i=1;i<=N;++i)cout<<best_valid.pi[i]<<(i==N?'\n':' ');
return 0;}}
auto consider=[&](const State&cand){
if(!has_int_only||cand.Cost<best_int_only.Cost||(cand.Cost==best_int_only.Cost&&cand.obj>best_int_only.obj)){
best_int_only=cand;has_int_only=true;}
if(cand.Cost<=B){if(!has_valid||cand.obj>best_valid.obj){best_valid=cand;
has_valid=true;}}};State tmp;if(edf_construct(0,0.0,0.0,rng,tmp))consider(tmp);
if(edf_construct(1,0.0,0.0,rng,tmp))consider(tmp);
double est_S_sum=(N>1)?max(est_S_mean*1.3,est_S_mean+10000.0)*(N-1):0.0;
double est_QG=(double)Q_total_int+est_S_sum;double est_wR=2e-6*est_QG;
double wC_base=est_QG*invB*max(1.0,0.30*(double)N);double wRs[2]={est_wR*0.6,est_wR*1.4};
double wCs[4]={0.0,0.3*wC_base,1.0*wC_base,3.0*wC_base};
for(int a=0;a<2;++a)for(int b=0;b<4;++b)if(edf_construct(2,wRs[a],wCs[b],rng,tmp))consider(tmp);
for(int t=0;t<6;++t)if(edf_construct(4,wRs[t&1],wCs[t%4],rng,tmp))consider(tmp);
for(int t=0;t<10;++t)if(edf_construct(3,0.0,0.0,rng,tmp))consider(tmp);
if(!has_int_only&&repair_intervals_sa(tmp,rng))consider(tmp);
if(!has_valid&&has_int_only){State fixer=best_int_only;
minimize_cost_sa(fixer,rng,1.8,start_tp);consider(fixer);}
if(!has_valid){if(has_int_only)best_valid=best_int_only;
else{for(int i=1;i<=N;++i)best_valid.pi[i]=topo[i-1];
best_valid.recompute();}}
build_candidates(best_valid.G_int);local_polish(best_valid,rng);if(N>=10){window_dp_pass(best_valid,9,3);
nonadj_dp_pass(best_valid,rng,14);two_window_dp_pass(best_valid,rng,18);macro_block_dp_pass(best_valid,rng,12);
local_polish(best_valid,rng);}
build_candidates(best_valid.G_int);const double HARD_LIMIT=4.16;State cur=best_valid;double now0=elapsed_sec();
double rem0=max(0.0,HARD_LIMIT-now0);if(N>=10&&rem0>0.2){double first_dur=(N>100)?rem0:(rem0*0.42);
run_sa(cur,best_valid,rng,first_dur,0.40,start_tp,HARD_LIMIT);if(cur.Cost>B)cur=best_valid;local_polish(cur,rng);
if(cur.Cost<=B&&cur.obj>best_valid.obj)best_valid=cur;
build_candidates(best_valid.G_int);if(N<=100){int cycle=0;while(true){double now=elapsed_sec();
if(now>=HARD_LIMIT)break;
double rem=HARD_LIMIT-now;double chunk=min(rem,max(0.16,0.35));cur=best_valid;perturb(cur,rng,max(3,N/12));
double tscale=(cycle%2==0)?0.22:0.10;run_sa(cur,best_valid,rng,chunk,tscale,start_tp,HARD_LIMIT);
if(cur.Cost>B)cur=best_valid;
local_polish(cur,rng);if(cur.Cost<=B&&cur.obj>best_valid.obj)best_valid=cur;if(elapsed_sec()+0.05<HARD_LIMIT){
macro_block_dp_pass(best_valid,rng,10);two_window_dp_pass(best_valid,rng,15);nonadj_dp_pass(best_valid,rng,15);
local_polish(best_valid,rng);}
cycle++;}}}
if(N>=10){for(int e=0;e<3&&elapsed_sec()<HARD_STOP;++e){double before=best_valid.obj;
macro_block_dp_pass(best_valid,rng,36);window_dp_pass(best_valid,10,(e==0)?2:5);
shift_and_dp_pass(best_valid,rng,40);nonadj_dp_pass(best_valid,rng,20,14);nonadj_dp_pass(best_valid,rng,48,13);
two_window_dp_pass(best_valid,rng,64);local_polish(best_valid,rng);if(best_valid.obj<=before+1e-12)break;}}
if(!best_valid.is_valid_hard()){if(has_int_only&&best_int_only.is_valid_hard())best_valid=best_int_only;}
for(int i=1;i<=N;++i)cout<<best_valid.pi[i]<<(i==N?'\n':' ');
return 0;}