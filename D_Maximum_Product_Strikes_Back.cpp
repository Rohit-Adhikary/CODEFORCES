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
#define vsum(x) (ll)accumulate(all(x),0ll)
#define ceil_div(a,b) (((a)+(b)-1)/(b))
#define TIME cerr << "Time: " << 1.0*(ses-suru)/CLOCKS_PER_SEC<< "s\n";
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define sz(x) (int)(x).size()
#define ya cout <<"YES" << endl;
#define na cout <<"NO" << endl;
#define nl "\n"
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
vll divisor(ll n){
    vll d;
    for(ll i = 2; i*i<= n; i++){
        if(n % i == 0){
            d.pb(i);
            if(i != n/i){
                d.pb(n/i);
            }
        }
    }
    return d;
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
vll v;
void Check(ll suru, ll ses, vll &a){
    pll neg(-1,-1); unordered_map<ll,ll> m, left,right;
    ll negCnt = 0; bool b = true;
    FOR(i,suru+1,ses){
        if(a[i] < 0 and b){
            neg.fi = i;
            b = false;
        }
        if(a[i] < 0){
            neg.se = i;
            negCnt++;
        }
        m[a[i]]++;
    }
    if(negCnt % 2 == 0){
        p.emplace_back(suru+1,sz(a)-ses);
        v.pb(m[2]+m[-2]);
        return;
    }

    FOR(i,suru+1,neg.fi+1) left[a[i]]++;
    FOR(i,neg.se,ses) right[a[i]]++;

    ll rem1 = (m[2]+m[-2]) - (left[2]+left[-2]);
    ll rem2 = (m[2]+m[-2]) - (right[2]+right[-2]);

    if(rem1 > rem2){ p.emplace_back(neg.fi+1,sz(a)-ses); v.pb(rem1);}
    else {p.emplace_back(suru+1,sz(a)-neg.se); v.pb(rem2);}
    
}
void Rohit_Adhikari(){
    p.clear(); v.clear();
    ll n; cin >> n; vll a(n); vll z;
    z.pb(-1);
    FOR(i,0,n){
        cin >> a[i];
        if(a[i] == 0) z.pb(i);
    }
    z.pb(n);

    FOR(i,1,sz(z)){
        Check(z[i-1], z[i], a);
    }
    ll val = v[0], idx = 0;
    FOR(i,0,sz(v)){
        if(v[i] > val){
            idx = i;
            val = v[i];
        }
    }

    cout << p[idx].fi <<" " << p[idx].se << nl;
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