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
    ld mx = 0.0;
    FOR(i,1,sz(a)){
        if(a[i-1] == -1 and a[i] != -1){
            mx = max(mx, abs((ld)a[i] - x));
        }else if(a[i-1] != -1 and a[i] == -1){
            mx = max(mx, abs((ld)a[i-1] - x));
        }else if(a[i] != -1 and a[i-1] != -1){
            mx = max(mx, abs((ld)a[i] - (ld)a[i-1]));
        }
    }
    return mx;
}

ll CHECK(vll a, ll x){
    ll mx = 0;
    for(auto &i : a) if( i == -1) i = x;
    // for(auto &i : a) cerr << i <<" "; cerr << nl;
    FOR(i,1,sz(a)){
        mx = max(mx, abs(a[i] - a[i-1]));
    }
    return mx;
}
void Rohit_Adhikari(){
    ll n; cin >> n; vll a(n);
    FOR(i,0,n) cin >> a[i];

    ld step = 1e9;
    ld x = 0.0;
    while(1e-1 < step){
        ld currError = Check(a,x);
        ld rightError = Check(a,x+step);
        ld leftError = Check(a,x-step);

        if(rightError < currError and rightError <= leftError) x += step;
        else if(leftError < currError) x -= step;
        else step /= 2.0;
    }
    if(x < 1e-1) x = 0.0;
    // cerr << x << nl;

    ll k = (ll)x;
    // ll curr = LLONG_MAX;
    ll m = LLONG_MAX;
    FOR(i,(k-1 >= 0)? k-1: 0LL,k+2){
        ll er = CHECK(a,i);
        if( m > er){
            k = i;
            m = er;
            // curr = er;
        }
        // cerr <<"ER: " << er << nl;
    }

    cout << m <<" " << k << nl;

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