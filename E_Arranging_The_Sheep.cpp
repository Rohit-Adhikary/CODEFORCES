#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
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
ld Check(const vll &a, ld x){
    ld cost = 0.0;
    FOR(i,0,sz(a)){
        cost += abs(((ld)a[i] - (ld)i)-x);
    }
    // cerr << "cost: " << cost << nl;
    return cost;
}
void Rohit_Adhikari(){
    ll n; cin >> n;
    string s; cin >> s;
    vll a;
    FOR(i,0,n) if(s[i] == '*') a.pb(i);
    if(a.empty()) return void(cout << 0 << nl);

    ld step = ld(n);
    ld x = 0.0;
    while(1e-6 < step){
        ld currError = Check(a,x);
        ld rightError = (x+step <= (ld)n) ? Check(a, x+step): 1e6;
        ld leftError = (x-step >= 0.0)? Check(a,x-step):1e6;
        if(rightError < currError and rightError <= leftError) x += step;
        else if(leftError < currError) x -= step;
        else step /= 2.0;
    }
    // cerr <<"y: " << x << nl;

    ll best_x = llround(x);
    ll ans = 0;
    FOR(i,0,sz(a)) ans += abs((a[i]-i)-best_x);
    cout << ans << nl;


    
    //ld cost = Check(a,x)-(ld)a.size();
    //cerr << fixed << setprecision(8) << cost-1.00 << nl;
    //cout << fixed << setprecision(10) << cost << nl;

}
int main(){
    fast
    auto suru = clock();
    int t; cin >> t;
    while(t--) Rohit_Adhikari();
    auto ses = clock();
    // TIME
    
    return 0;
}