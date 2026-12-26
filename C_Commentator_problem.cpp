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
const ll MOD = 1e9 + 7;
const ll INF = LLONG_MAX;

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

bool Check(const vll &v){
    if(v[0] == 0) return false;
    else return true;
}

using ld = long double;

void getVal(ll r1,ll r2,ll h1,ll h2,ll k1,ll k2,
            ld &A,ld &B,ld &C,ld &D){

    ld R1=r1, R2=r2;
    ld H1=h1, H2=h2;
    ld K1=k1, K2=k2;

    A=R1*R1-R2*R2;
    B=2*(R2*R2*H1-R1*R1*H2);
    C=2*(R2*R2*K1-R1*R1*K2);
    D=R1*R1*(H2*H2+K2*K2)-R2*R2*(H1*H1+K1*K1);
}

bool Check(ld A){
    return A!=0;
}

vector<pair<ld,ld>> CircleCircle(ld A1,ld B1,ld C1,ld D1,
                                 ld A2,ld B2,ld C2,ld D2){

    vector<pair<ld,ld>> ans;

    ld x=-B1/(2*A1);
    ld y=-C1/(2*A1);

    ld u=-B2/(2*A2);
    ld v=-C2/(2*A2);

    ld r1=(B1*B1+C1*C1-4*A1*D1)/(4*A1*A1);
    ld r2=(B2*B2+C2*C2-4*A2*D2)/(4*A2*A2);

    if(r1<0 || r2<0) return ans;

    r1=sqrtl(r1);
    r2=sqrtl(r2);

    ld dx=u-x, dy=v-y;
    ld d=sqrtl(dx*dx+dy*dy);

    if(d==0) return ans;

    if(d>r1+r2 || d<abs(r1-r2)) return ans;

    ld a=(r1*r1-r2*r2+d*d)/(2*d);
    ld h2=r1*r1-a*a;

    if(h2<0) return ans;

    ld px=x+a*dx/d;
    ld py=y+a*dy/d;

    if(h2==0){
        ans.pb({px,py});
        return ans;
    }

    ld h=sqrtl(h2);

    ans.pb({px-dy*h/d,py+dx*h/d});
    ans.pb({px+dy*h/d,py-dx*h/d});

    return ans;
}

vector<pair<ld,ld>> CircleLine(ld A,ld B,ld C,ld D,
                               ld P,ld Q,ld R){

    vector<pair<ld,ld>> ans;

    ld x=-B/(2*A);
    ld y=-C/(2*A);

    ld r2=(B*B+C*C-4*A*D)/(4*A*A);

    if(r2<0) return ans;

    ld len=sqrtl(P*P+Q*Q);

    if(len==0) return ans;

    ld a=P/len;
    ld b=Q/len;
    ld c=R/len;

    ld dist=a*x+b*y+c;

    ld h2=r2-dist*dist;

    if(h2<0) return ans;

    ld px=x-dist*a;
    ld py=y-dist*b;

    if(h2==0){
        ans.pb({px,py});
        return ans;
    }

    ld h=sqrtl(h2);

    ans.pb({px-b*h,py+a*h});
    ans.pb({px+b*h,py-a*h});

    return ans;
}

vector<pair<ld,ld>> LineLine(ld B1,ld C1,ld D1,
                             ld B2,ld C2,ld D2){

    vector<pair<ld,ld>> ans;

    ld det=B1*C2-B2*C1;

    if(det==0) return ans;

    ld x=(C1*D2-C2*D1)/det;
    ld y=(B2*D1-B1*D2)/det;

    ans.pb({x,y});

    return ans;
}

pair<ld,ld> getMaxpoint(const vector<pair<ld,ld>> &v,
                        ll h1,ll k1){

    pair<ld,ld> ans=v[0];

    ld dx=ans.fi-h1;
    ld dy=ans.se-k1;

    ld best=dx*dx+dy*dy;

    for(auto [x,y]:v){

        dx=x-h1;
        dy=y-k1;

        ld d2=dx*dx+dy*dy;

        if(d2<best){
            best=d2;
            ans={x,y};
        }
    }

    return ans;
}

void Rohit_Adhikari(){

    ll h1,k1,r1; cin >> h1 >> k1 >> r1;
    ll h2,k2,r2; cin >> h2 >> k2 >> r2;
    ll h3,k3,r3; cin >> h3 >> k3 >> r3;

    ld A1,B1,C1,D1;
    ld A2,B2,C2,D2;

    getVal(r1,r2,h1,h2,k1,k2,A1,B1,C1,D1);
    getVal(r1,r3,h1,h3,k1,k3,A2,B2,C2,D2);

    bool s1=Check(A1);
    bool s2=Check(A2);

    vector<pair<ld,ld>> ans;

    if(s1 && s2){
        ans=CircleCircle(A1,B1,C1,D1,A2,B2,C2,D2);
    }
    else if(!s1 && !s2){
        ans=LineLine(B1,C1,D1,B2,C2,D2);
    }
    else if(s1 && !s2){
        ans=CircleLine(A1,B1,C1,D1,B2,C2,D2);
    }
    else{
        ans=CircleLine(A2,B2,C2,D2,B1,C1,D1);
    }

    if(ans.empty()) return;

    auto p=getMaxpoint(ans,h1,k1);

    cout<<fixed<<setprecision(5);
    cout<<p.fi<<" "<<p.se<<nl;
}

int main(){
    fast
    auto suru = clock();
    Rohit_Adhikari();
    auto ses = clock();
    TIME

    return 0;
}