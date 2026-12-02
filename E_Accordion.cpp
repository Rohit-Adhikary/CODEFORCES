#include<bits/stdc++.h>
using namespace std;

string find_Bracket(string &s){
    string x; int st = -1,en = -1;
    bool b = true;
    for(int i = 0; i<(int)s.size(); i++){
        if(s[i] == '[' and b){
            st = i;
            b = false;
        }
        else if(!b and s[i] == ']') en = i;
    }
    if(st != -1 and en != -1){
        for(int i = st; i<(int)s.size(); i++){
            if(s[i] == ':' or s[i] == '|'){
                x.push_back(s[i]);
            }
        }
        return x;
    }else return "Na";
}

int find_Colon(string& s){
    int n = (int)s.size(), st = -1, en = -1;
    bool b = true; string x; int cnt = 0;
    for(int i = 0; i<n; i++){
        if(s[i] == ':' and b){
            st = i;
            b = false;
        }
        else if(!b and s[i] == ':') en = i;
    }
    if(st != -1 and en != -1){
        for(int i = st+1; i<en; i++){
            if(s[i] == '|') cnt++;
        }
        return cnt + 4;
    }else return -1;
}
int main(){
    string s; cin >> s;
    s = find_Bracket(s);
    int ans = -1;
    if(s == "Na") cout << -1 << endl;
    else{
        ans = find_Colon(s);
    }
    cout << ans << endl;
    

}