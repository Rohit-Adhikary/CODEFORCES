#include<bits/stdc++.h>

using namespace std;
double getError(double x){
    return abs(x-sqrtl(10));
}
int main(){
    double step = 1.0;
    double x = 0.1;
    while(1e-7 < step){
        double currError = getError(x);
        double rightError = getError(x+step);
        double leftError = getError(x-step);

        if(rightError < currError and rightError <= leftError){
            x += step;
        }else if(leftError < currError){
            x -= step;
        }else{
            step /= 2.0;
        }
    }

    printf("%.60lf",x);
}