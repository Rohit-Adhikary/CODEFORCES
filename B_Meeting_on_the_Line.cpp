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
using ld = long double;
ld getMin(const vll &X, const vll &T, ll &n, ld x){
    ld ans = 0.0;
    FOR(i,0,n){
        ans = max(ans, (ld)T[i] + (ld)fabsl((ld)X[i] - x));
    }
    return ans;
}
void Rohit_Adhikari(){
    ll n; cin >> n; vll X(n,0), T(n,0);
    FOR(i,0,n) cin >> X[i];
    FOR(i,0,n) cin >> T[i];

    ld steps = 1e17;
    ld x = 1.0;
    const ld ASIM = 1e-17;
    while(ASIM < steps){
        ld curr = getMin(X,T,n,x);
        ld rightError = getMin(X,T,n,x+steps);
        ld leftError = getMin(X,T,n,x-steps);

        if(rightError < curr and rightError <= leftError) x += steps;
        else if(leftError < curr) x -= steps;
        else steps /= 2.0;
    }
    printf("%.8Lf\n",abs(x));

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