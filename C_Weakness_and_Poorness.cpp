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
#define vsum(x) (ld)accumulate(all(x),0.0)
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

ld Check(const vll &a, ld x) {
    ld pref = 0.0, max_pref = 0.0, min_pref = 0.0;
    for (ll val : a) {
        pref += (ld)val - x;
        if (pref > max_pref) max_pref = pref;
        if (pref < min_pref) min_pref = pref;
    }
    return max_pref - min_pref;
}

void Rohit_Adhikari(){
    ll n; cin >> n; vll a(n,0);
    FOR(i,0,n) cin >> a[i];
    ld step = 1e18;
    ld x = 0.0;

    while(1e-18 < step){
        ld curr = Check(a,x);
        ld rightError = Check(a, x+step);
        ld leftError = Check(a, x-step);

        if(rightError < curr and rightError <= leftError) x += step;
        else if(leftError < curr) x -= step;
        else step /= 2.0;
    }
    ld ans = -1e18;
    ans = Check(a,x);
    cout << fixed << setprecision(15) << ans << nl;
}
int main(){
    fast
    auto suru = clock();
    Rohit_Adhikari();
    auto ses = clock();
    TIME
    
    return 0;
}