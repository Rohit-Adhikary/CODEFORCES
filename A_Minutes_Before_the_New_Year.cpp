#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin >> t;
    int min = 24*60;
    while(t--){
        int hh, mm;
        cin >> hh >> mm;
        int total_min = hh * 60 + mm;
        cout << min - total_min << endl;
    }
}