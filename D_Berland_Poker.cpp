#include<bits/stdc++.h>
using namespace std;
int main(){
    int t; cin >> t;
    while(t--){
        int n,m,k; cin >> n >> m >> k;
        if(m <= n/k) cout << m << endl;
        else{
            int jokers = m - n/k;
            int player = k - 1;
            int cnt = 0;
            int sec_winner = 0;
            if(jokers % player == 0){
                sec_winner = jokers /  player;
            }else sec_winner = (jokers / player) + 1;
            cout << (n/k) - sec_winner << endl;
        }
    }
}