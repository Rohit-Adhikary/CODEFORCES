
#include<bits/stdc++.h>
using namespace std;
using ll = long long;

void Rohit_Adhikari(){
    ll n, x;
    cin >> n >> x;
    vector<ll> a(n);
    for(auto &v : a) cin >> v;

    for(ll i = 1; i <= n; i++){
        ll ans = 0;

        for(ll pos = 0; pos <= i; pos++){
            ll mx = 0, cost = 0, idx = 0;

            for(ll j = 0; j <= i; j++){
                ll val;

                if(j == pos) val = x;
                else val = a[idx++];

                mx = max(mx, val);
                cost += mx;
            }

            ans = max(ans, cost);
        }

        cout << ans << " ";
    }
    cout << '\n';
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll t;
    cin >> t;
    while(t--) Rohit_Adhikari();

    return 0;
}
