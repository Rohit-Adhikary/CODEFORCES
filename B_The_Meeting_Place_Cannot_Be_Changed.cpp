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
using ld = long double;
ld check(const vll &X, const vll &V, ll &n, ld x){
    ld ans = 0;
    FOR(i,0,n){
        ans = max(ans,fabsl(x - (ld)X[i])/ (ld)V[i]);
    }
    return ans;
}
void Rohit_Adhikari(){
    ll n; cin >> n;
    vll X(n,0); FOR(i,0,n) cin >> X[i];
    vll V(n,0); FOR(i,0,n) cin >> V[i];
    
    ld step = 1e9;
    ld x = 1.0;
    while(1e-18 < step){
        ld currVal = check(X,V,n,x);
        ld rightError = check(X,V,n,x+step);
        ld leftError = check(X,V,n,x-step);

        if(rightError < currVal and rightError <= leftError){
            x += step;
        }else if(leftError < currVal){
            x -= step;
        }else step /= 2.0;
    }
    ld ans = check(X,V,n,x);
    cout << fixed << setprecision(12) << ans << nl;
}
int main(){
    fast
    auto suru = clock();
    Rohit_Adhikari();
    auto ses = clock();
    TIME
    
    return 0;
}