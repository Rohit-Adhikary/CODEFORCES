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
long double Check(const vll &a, long double x){
    long double cost = 0.0;
    for(auto &i : a){
        long double newCost = abs((long double)i-x);
        if(newCost > 1.0) cost += (newCost - 1);
    }
    return cost;
}

ll Cost(const vll &a, ll x){
    ll cost = 0;
    for(auto &i : a){
        ll newCost = abs(i-x);
        if(newCost > 1) cost += (newCost - 1);
    }
    return cost;
}
void Rohit_Adhikari(){
    ll n; cin >> n;
    vll a(n); FOR(i,0,n) cin >> a[i];

    long double step = 1e18;
    long double x = 1.0;
    while(1e-18 < step){
        long double currError = Check(a,x);
        long double rightError = Check(a,x+step);
        long double leftError = Check(a,x-step);

        if(rightError < currError and rightError <= leftError) x += step;
        else if(leftError < currError) x -= step;
        else step /= 2.0;
    }
    ll x1 =(ll)ceil(x);
    ll x2 = x1 - 1;
    ll x3 = x1 + 1;
    ll cost1 = Cost(a,x1);
    ll cost2 = Cost(a,x2);
    ll cost3 = Cost(a,x3);

    if(cost1 <= cost2 and cost1 <= cost3) cout << x1 << " " << cost1 << nl;
    else if(cost2 <= cost1 and cost2 <= cost3) cout << x2 <<" " << cost2 << nl;
    else cout << x3 <<" " << cost3 << nl;

    // long double cost = Check(a,x);
    // cout << x <<" " << cost << nl;

}
int main(){
    fast
    auto suru = clock();
    Rohit_Adhikari();
    auto ses = clock();
    TIME
    
    return 0;
}