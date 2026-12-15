#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
using pll = pair<ll,ll>;
#define FOR(i,a,b) for(ll i=(a);i<(b);i++)
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define vmax(x) *(max_element(all(x)))
#define vmin(x) *(min_element(all(x)))
#define ceil_div(a,b) (a+b-1)/b
#define TIME cerr << "Time: " << 1.0*(ses-suru)/CLOCKS_PER_SEC<< "s\n";
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define sz(x) (int)(x).size()
#define ya cout <<"YES" << endl;
#define na cout <<"NO" << endl;
#define fast ios::sync_with_stdio(false);cin.tie(nullptr);
const int MOD = 1e9 + 7;
const int INF = 1e9;

vll seive(ll n){
    if(n<2)return{};
    vector<bool> i_p(n+1,true);
    i_p[0]=i_p[1]=false;
    for(ll i=2;i*i<=n;i++){
        if(i_p[i]){
            for(ll j=i*i;j<=n;j+=i)i_p[j]=false;
        }
    }
    vll p;FOR(i,2,n+1)if(i_p[i])p.pb(i);
    return p;
}
vll prime_divisor(ll n){
    vll d;
    for(ll i=2;i*i<=n;i++){
        if(n%i==0){
            d.pb(i);while(n%i==0)n/=i;
        }
    }
    if(n>1)d.pb(n);
    return d;
}
vector<pll> p;
vll r;
void Check(ll suru, ll ses, vll &a){
    map<ll,ll> m,x,y; bool flag = false; ll idxBegin= 0, idxEnd = 0;
    ll negCnt = 0;
    FOR(i,suru+1,ses){
        m[a[i]]++;
        if(a[i] < 0){
            flag = true;
            const ll index = i;
            idxBegin = index;
            negCnt++;
        }
        if(!flag){
            x[a[i]]++;
        }
        if(a[i] < 0) idxEnd = i;
    }
    FOR(i,idxEnd+1,ses) y[a[i]]++;
    cerr <<"suru: " << suru << "  ses: " << ses << endl;
    cerr <<"idx begin: " << idxBegin <<"\nidx end: " <<  idxEnd << endl; 
    cerr <<"--------------------------\n";
    cerr << x[-2] <<" " << x[2] << endl;
    cerr << y[-2] <<" " << y[2] << endl;
    cerr <<"--------------------------\n";

    if((m[-2]+m[-1]) % 2 == 1){
        if(x[2]+x[-2] > y[2]+y[-2]){
            p.emplace_back(0,(ses-1)-idxEnd+1);
            r.pb(x[2]+x[-2]);
        }else if(x[2]+x[-2] == y[2]+y[-2]){
            if(abs(a[idxBegin]) < abs(a[idxEnd])){
                p.emplace_back()
            }
        }
        else{
            p.emplace_back(idxBegin-(suru+1)+1,0);
            r.pb(y[2]+ y[-2]);
        }
    }else{
        p.emplace_back(suru+1, sz(a)-(ses));
        r.pb(m[2]+m[-2]);
    }
}
void vprint(vll &v){
    FOR(i,0,sz(v)) cout << v[i] <<" ";
    cout << endl;
}
void Rohit_Adhikari(){
    ll n; cin >> n; vll a(n,0);
    vll zero, neg, pos;
    zero.pb(-1); 
    FOR(i,0,n){
        cin >> a[i];
        if(a[i] == 0) zero.pb(i);
        else if(a[i] < 0) neg.pb(i);
        else pos.pb(i);
    }
    vll x = a, y = a;
    zero.pb(n);
    FOR(i,1,sz(zero)){
        Check(zero[i-1], zero[i], a);
    }
    ll before = 0, idx = -1;
    FOR(i,0,sz(r)){
        if(r[i] > before){
            idx = i;
        }
    }
    cout << p[idx].fi <<" "<< p[idx].se << "\n";



    




}
int main(){
    fast
    auto suru = clock();
    int t; cin >> t;
    while(t--) Rohit_Adhikari();
    auto ses = clock();
    //TIME
    
    return 0;
}