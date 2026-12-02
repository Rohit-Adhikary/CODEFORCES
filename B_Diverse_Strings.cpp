#include<bits/stdc++.h>
using namespace std;
int main(){
    int t; cin >> t;
    while(t--){
        string s; cin >> s;
        string x;
        int n = s.size();
        if(n > 26) cout << "No"<< endl;
        else{
            sort(s.begin(),s.end());
            for(char ch = s[0]; ch < s[0]+n; ch++){
                x.push_back(ch);
            }
            if(s == x) cout <<"Yes\n";
            else cout << "No\n";
        }
    }
}