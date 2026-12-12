#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
using pll = pair<ll,ll>;
#define FOR(i,a,b) for(ll i=(a);i<(b);i++)
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.end()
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

void Rohit_Adhikari(){
    ll n; cin >> n;
    ll maxX = 0, maxY= 0;
    vector<pll> p(n);
    FOR(i,0,n){
        ll x, y; cin >> x >> y;
        p[i].fi = x, p[i].se = y;
        maxX = max(x, maxX);
        maxY = max(y, maxY);
    }
    vector<vll> cnt(maxX+1, vll(maxY+1,0));
    vector<vll> dp(maxX+1, vll(maxY+1,0));
    FOR(i,0,n){
        cnt[p[i].fi][p[i].se]++;
    }
    FOR(i,1,maxX+1){
        FOR(j,1,maxY+1){
            dp[i][j] = cnt[i][j] + max(dp[i-1][j],dp[i][j-1]);
        }
    }
    cout << dp[maxX][maxY] << '\n';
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