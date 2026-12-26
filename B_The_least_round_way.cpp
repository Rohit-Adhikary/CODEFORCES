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
ll Power(ll n, ll p){
    ll c = 0;
    while(n % p == 0 and n > 0){
        c++;
        n /= p;
    }
    return c;
}
ll Path(vector<vll> &dp, vector<vll> &g, vector<vector<char>> &rasta, ll r, ll c){
    if(r < 1 or c < 1) return INF;
    if(r == 1 and c == 1) return dp[r][c] = g[r][c];
    if(dp[r][c] != INF) return dp[r][c];

    ll left = Path(dp, g, rasta, r, c-1);
    ll up  = Path(dp, g, rasta, r-1, c);

    if(left < up){
        rasta[r][c] = 'R';
        return dp[r][c] = g[r][c] + left;
    }else{
        rasta[r][c] = 'D';
        return dp[r][c] = g[r][c] + up;
    }
}
void Rohit_Adhikari(){
    ll n; cin >> n;
    vector<vll> g2(n+1, vll (n+1,-1));
    vector<vll> g5(n+1, vll (n+1,-1));
    vector<vll> dp2(n+1, vll (n+1, INF));
    vector<vll> dp5(n+1, vll (n+1, INF));
    vector<vector<char>> rasta2(n+1, vector<char> (n+1,'#'));
    vector<vector<char>> rasta5(n+1, vector<char> (n+1,'#'));
    ll zr = -1, zc = -1;
    FOR(i,1,n+1)FOR(j,1,n+1){
        ll val; cin >> val;
        if(val == 0){
            zr = i; zc = j;
            g2[i][j] = 1;
            g5[i][j] = 1;
        }else{
            g2[i][j] = Power(val,2);
            g5[i][j] = Power(val,5);
        }
    }
    ll ans2 = Path(dp2, g2, rasta2, n, n);
    ll ans5 = Path(dp5, g5, rasta5, n, n);
    ll ans = min(ans2,ans5);
    if(zr != -1 && ans > 1){
        cout << 1 << nl;
        FOR(i,1,zr) cout << 'D';
        FOR(j,1,n)  cout << 'R';
        FOR(i,zr,n) cout << 'D';
        cout << nl;
        return;
    }

    auto &rasta = (ans2 < ans5) ? rasta2 : rasta5;
    vector<char> path;
    ll r = n, c = n;
    while(r > 1 or c > 1){
        path.push_back(rasta[r][c]);
        if(rasta[r][c] == 'D') r--;
        else c--;
    }
    reverse(all(path));
    cout << ans << nl;
    for(auto &i:path) cout << i;
    cout << endl;
}
int main(){
    fast
    auto suru = clock();
    Rohit_Adhikari();
    auto ses = clock();
    TIME
    
    return 0;
}