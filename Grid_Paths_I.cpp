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
ll Path(vector<vector<ll>> &dp, vector<vector<char>> &grid, ll r, ll d, ll n){
    if(dp[r][d] != -1) return dp[r][d];
    if(r == 1 and d == 1) return 1;
    if(r < 1 or d < 1) return 0;
    if(grid[r][d] == '*') return 0;
    ll right = Path(dp,grid,r,d-1,n);
    ll down =  Path(dp,grid,r-1,d,n);
    dp[r][d] =( right + down) % MOD;
    return dp[r][d];
}
void Rohit_Adhikari(){
    ll n; cin >> n; vector<vector<char>> grid(n+1, vector<char> (n+1,'0'));
    vector<vector<ll>> dp(n+1,vector<ll>(n+1,-1));
    FOR(i,1,n+1){
        FOR(j,1,n+1) cin >> grid[i][j];
    }
    ll ans = Path(dp, grid, n, n, n);
    if(grid[1][1] == '*' or grid[n][n] == '*') ans = 0;
    cout << ans << nl;
}
int main(){
    fast
    auto suru = clock();
    Rohit_Adhikari();
    auto ses = clock();
    TIME
    
    return 0;
}