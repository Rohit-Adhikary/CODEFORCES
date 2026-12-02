#include<bits/stdc++.h>
using namespace std;
int main(){
    long long n,k;
    cin >> n >> k;
    vector<long long> v(k,0);
    for(long long i = 0; i<k; i++) v[i] = i+1;

    long long sum = ((k+1)*k) / 2;
    if(n < sum) cout << "NO\n";
    else if(n == sum){
        cout << "YES\n";
        for(long long i = 0; i<k; i++) cout << v[i] <<" ";
        cout << endl;
    }else{
        n -= sum;
        long long add = n/k;
        for(long long i = 0; i<k ;i++) v[i] += add;
        add = n % k;

        for(long long i = k-1; add != 0 ; i--){
            v[i] += 1;
            add --;
        }

        if((v[0] * 2) < v[1]){
            v.back() += 1;
            v[1]--;
            bool b = true;
            for(long long i = 1; i<k; i++){
                if(v[i] <= 2*v[i-1]);
                else{
                    cout << "NO\n";
                    b = false;
                    break;
                }
            }
                          if(b){
                    cout <<"YES\n";
                    for(long long i = 0; i<k; i++) cout << v[i] <<" ";
                    cout << endl;
                }
        }else{
            cout <<"YES\n";
            for(long long i = 0; i<k;i++) cout << v[i] <<" ";
            cout << endl;
         }
    }

}