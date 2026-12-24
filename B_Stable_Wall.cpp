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
const ll MOD = 1e9 + 7;
const ll INF = LLONG_MAX;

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
bool segmentCnt(string s, ll n){
    FOR(i,1,n){
        if(s[i-1] != s[i] and s[i-1] == '#') return false;
    }
    return true;
}
void Rohit_Adhikari(){
    ll n, m; cin >> n >> m;
    vector<string> s(n); vector<pll> hash_cnt(n);
    FOR(i,0,n){
        cin >> s[i];
        hash_cnt[i].fi = count(all(s[i]),'#');
        hash_cnt[i].se = i;
    }
    sort(all(hash_cnt));
    vector<string> x;
    FOR(i,0,n){
        x.pb(s[hash_cnt[i].se]);
    }

    FOR(i,0,n) cerr << x[i] << nl;
    vector<string> y;
FOR(j,0,m){
    string z;
    FOR(i,0,n){
        z.pb(x[i][j]);
    }
    y.pb(z);
}

    FOR(i,0,m){
        bool b = segmentCnt(y[i],n);
        if(!b){
            na return;
        }
    }
    ya

}
int main(){
    fast
    auto suru = clock();
    int t; cin >> t;
    while(t--) Rohit_Adhikari();
    auto ses = clock();
    TIME
    
    return 0;
}