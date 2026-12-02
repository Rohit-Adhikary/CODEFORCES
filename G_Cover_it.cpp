#include<bits/stdc++.h>
using namespace std;
int main(){
    int t; cin >> t;
    while(t--){
        int n,m;
        cin >> n >> m;
        int max_choose = n/2;
        vector<pair<int,int>> p(m);
        for(int i = 0; i<m; i++){
            cin >> p[i].first >> p[i].second;
            if(p[i].first > p[i].second) swap(p[i].first,p[i].second);
        }
        vector<int> v = {-1}; int cnt = 0;
        sort(p.begin(), p.end());
        for(int i = 1; i<m; i++){

            int y = p[i].first;
            int x = p[i-1].first;
            if(x != y){
                v.push_back(cnt+1);
                cnt = 0;
            }else{
                cnt++;
            }
        }
        v.push_back(cnt+1);
        int c = 0;
        vector<pair<int,int>> vp(v.size());
        for(int i = 1,j = 0;i <vp.size(); i++,j++){
            vp[j].first = v[i];
            vp[j].second = i;
        }
        sort(vp.rbegin(), vp.rend());
        vector<int> ans;

        for(int i = 0; i<min(max_choose,(int)vp.size()); i++){
            ans.push_back(vp[i].second);
        }
        sort(ans.begin(), ans.end());
        cout << n - ans.size() << endl;
        for(int i = 1; i<= n; i++){
            bool b = binary_search(ans.begin(),ans.end(),i);
            if(!b) cout << i <<" ";
        }
        cout << endl;

    }
}