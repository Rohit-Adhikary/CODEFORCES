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
const int MOD = 1e9 + 7;
const int INF = 1e9;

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
ll calO(vll &pref, ll wPos, ll remK){
    if(wPos <= 0 or remK < 0) return 0;
    ll Ocnt = min(wPos, pref[wPos]+remK);
    if(Ocnt >= 1) return Ocnt+2;
    return 0;
}
ll INDEX(string &s, char ch){
    FOR(i,0,sz(s)) if(s[i] == ch) return i;
    return -1;
}
ll getL(string s, ll n, ll k){
    vll pref(n+1,0);
    FOR(i,0,n) pref[i+1] = pref[i] + (s[i] == 'o');
    string newS = s;
    reverse(all(newS));

    ll newL = INDEX(newS, 'l');
    ll lastL = (newL == -1) ? -1: (n-1-newL);
    ll ans = 0;

    if(lastL != -1){
        string x = s.substr(0,lastL);
        reverse(all(x));
        ll newW = INDEX(x,'w');
        if(newW != -1){
            ll posW = lastL - 1 - newW;
            ans = max(ans, calO(pref,posW,k));
        }
        ans = max(ans, calO(pref, lastL - 1, k - 1));
    }
    if(n >= 2){
        string prefix_w = s.substr(0, n - 1);
        reverse(all(prefix_w));
        ll revW2 = INDEX(prefix_w, 'w');
        if(revW2 != -1){
            ll wPos2 = (n - 2) - revW2;
            ans = max(ans, calO(pref, wPos2, k - 1));
        }
    }
    ans = max(ans, calO(pref, n - 2, k - 2));
    return ans;
    
}
void Rohit_Adhikari(){
    ll n = 0, k = 0; cin >> n >> k;
    string s; cin >> s;
    cout << getL(s,n,k) << nl;

}
int main(){
    fast
    auto suru = clock();
    int t; cin >> t;
    while(t--) Rohit_Adhikari();
    auto ses = clock();
    //TIME
    
    return 0;
}