#include<bits/stdc++.h>
using namespace std;
using ll =long long;
pair<ll,ll> getInt(string& s){
    ll n = (ll)s.size();
    string x,y; pair<ll, ll> p;
    for(int i = 2; s[i] != ' '; i++) x.push_back(s[i]);
    ll x_size = (int)x.size();
    for(int i = 3+x_size; i<n; i++) y.push_back(s[i]);
    p.first = atoll(x.c_str()), p.second = atoll(y.c_str());
    return p;
}

pair<ll,ll> Check(ll x, ll y){
    return {max(x,y),min(x,y)};
}
int main(){
    ll max_val = 0, min_val = 0;
    ll n; cin >> n;
    cin.ignore();
    while(n--){
        string s;
        getline(cin,s);

        pair<ll,ll> p =  getInt(s);
        ll x = p.first, y = p.second;
        char ch = s[0];
        if(ch == '+'){
            max_val = max(max_val,Check(x,y).first);
            min_val = max(min_val,Check(x,y).second);
        }else{
            if( max(x,y) >= max_val and min(x,y) >= min_val) cout << "YES\n";
            else cout << "NO\n";
        }

    }
}