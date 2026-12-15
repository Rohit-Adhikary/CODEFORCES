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
int need[1001];
void precompute(){
    fill(need, need+1001, INT_MAX);
    need[1] = 0;
    for(int x = 1; x <= 1000; x++){
        if(need[x] == INT_MAX) continue;
        for(int i = 1; i <= x; i++){
            int nx = x + x/i;
            if(nx <= 1000) need[nx] = min(need[nx], need[x]+1);
        }
    }
}
ll operationCnt(ll x, ll y){
    return need[y];
}
ll getMax(vll &op, vll &c, ll k, ll n, vector<vll> &dp){
    if(n == 0) return 0;

    if(dp[n][k] != -1) return dp[n][k];
    ll coin = c[n-1], cost = op[n-1];

    if( cost <= k){
        ll include = coin + getMax(op,c,k-cost,n-1,dp);
        ll exclude = getMax(op,c,k,n-1,dp);
        dp[n][k] = max(include, exclude);
    }else dp[n][k] = getMax(op,c,k,n-1,dp);

    return dp[n][k];
}
void Rohit_Adhikari(){
    ll n,k; cin >> n >> k;
    vll b(n,0), c(n,0);
    FOR(i,0,n) cin >> b[i];
    FOR(i,0,n) cin >> c[i];
    vll op(n,0);
    FOR(i,0,n)op[i] = operationCnt(1,b[i]);

    ll total = 0;
    FOR(i,0,n) total += op[i];
    k = min(k, total);
    ll w = 60005;

    if(k <= w){
        vector<vll> dp(n+1, vll (k+1,-1));
        cout << getMax(op,c,k,n,dp) <<"\n";
    }else{
        ll sum = 0;
        FOR(i,0,n) sum += c[i];
        cout << sum << endl;
    }
}
int main(){
    fast
    precompute();
    auto suru = clock();
    int t; cin >> t;
    while(t--) Rohit_Adhikari();
    auto ses = clock();
    //TIME
    
    return 0;
}