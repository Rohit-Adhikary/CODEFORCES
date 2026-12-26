#include<bits/stdc++.h>
using namespace std;
using ll = int;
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
const ll INF = INT32_MAX;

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
ll getMax(vector<vll> &dp, vector<vll> &grid, ll r, ll c){
    if(r < 1 or c < 1) return -INF;
    if(r == 1 and c == 1) return grid[r][c];
    if(dp[r][c] != INF) return dp[r][c];

    ll left = getMax(dp,grid, r, c-1);
    ll up = getMax(dp,grid,r-1,c);

    return dp[r][c] = grid[r][c] + max(left, up);

}
ll getMin(vector<vll> &dp, vector<vll> &grid, ll r, ll c){
    if(r < 1 or c < 1) return INF;
    if(r == 1 and c == 1) return grid[r][c];
    if(dp[r][c] != INF) return dp[r][c];

    ll left = getMin(dp,grid,r,c-1);
    ll up = getMin(dp,grid,r-1,c);

    return dp[r][c] = grid[r][c] + min(left,up);
}
void Rohit_Adhikari(){
    ll n, m; cin >> n >> m;
    vector<vll> grid(n+1, vll (m+1,0));
    vector<vll>  maxdp(n+1,vll (m+1,INF));
    vector<vll>  mindp(n+1,vll (m+1,INF));
    FOR(i,1,n+1) FOR(j,1,m+1) cin >> grid[i][j];

    if((n+m) % 2 == 0) return void(cout << "NO" << nl);

    ll minVal = getMin(mindp, grid, n, m);
    ll maxVal = getMax(maxdp, grid, n, m);

    if(maxVal >= 0 and minVal <= 0) ya
    else na
    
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