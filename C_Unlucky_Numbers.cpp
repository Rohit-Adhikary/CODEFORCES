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
pll suruNumber(ll n){
    ll suru = 0, c = 0;
    while(n){
        suru = n % 10;
        n /= 10;
        c++;
    }
    return {suru,c};
}
ll Difference(ll n){
    ll mx = 0, mn = INF;
    while(n){
        mx = max(mx, n%10);
        mn = min(mn, n%10);
        n /= 10;
    }
    return mx - mn;
}
void UnluckY(ll l, ll r){
    ll pd = INF, ans = INF;
    ll n = min(r+1, l+10LL);
    FOR(i,l,n){
        ll d = Difference(i);
        cerr << d <<" ";
        if(d == 1){
            return void(cout << i << nl);
        }
        if(d < pd){
            pd = d;
            ans = i;
        }
    }
    cout << ans << nl;
}
ll generateNumber(ll digit, ll power){
    ll number = 0;
    while(power--){
        number += digit* (ll)pow(10,power);
    }
    return number;
}
bool b = true;
void Check(ll l, ll r, ll digit, ll power){
    vll v; FOR(i,0,10){
        if(digit > 9){
            digit = digit % 10;
            if(digit == 0) digit ++;
            power++;
        }
        ll g = generateNumber(digit, power);
        v.pb(g);
        if(g >= l and g <= r) return void(cout << g << nl);
        digit++;
    }
    return void(b = false);
}
void Rohit_Adhikari(){
    ll l = 0, r = 0; cin >> l >> r;
    pll p = suruNumber(l);
    Check(l,r,p.fi,p.se);
    if(!b){
        UnluckY(l,r);
        b = true;
    }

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