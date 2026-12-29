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
ll Check(vll &m, ll x, ll n){
    ll k = 0;
    for(ll i = 1; x*i <= n; i++){
        if(m[x*i] == 1){
            m[x*i] = -1;
            k += x;
        }else if(m[x*i] == 0) return k;
    }
    return k;
}

void Rohit_Adhikari(){
    ll n; cin >> n; string s; cin >> s;
    vll m(n + 1, 0);
    FOR(i, 0, n){
        if(s[i] == '0'){
            m[i + 1] = 1;
        }
    }
    ll k = 0;
    FOR(i, 1, n + 1){
        if(m[i] != 0){
            k += Check(m, i, n);
        }
    }

    cout << k << nl;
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