#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)(1.1e18))
#define ll long long
template<typename T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<typename T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;}
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}

void init(int c, int t) {

}
int n,k;
bool E[510][510],F[510][510];
int deg[510];
vec<int> vplus(vec<int> T,int x){
    T.eb(x);
    return T;
}
vec<vec<int> > Ans;
void record(vec<int> S){
    Ans.eb(S);
}
void operate(vec<int> S){
    record(S);
    for(auto a:S){
        for(auto b:S){
            E[a][b]^=1;
            F[a][b]^=1;
        }
    }
}
void __flip(int a,int b){
    E[a][b]^=1,E[b][a]^=1;
    F[a][b]^=1,F[b][a]^=1;
}
void xor4cycle(int a,int b,int c,int d){
    assert(a!=b&&a!=c&&a!=d&&b!=c&&b!=d&&c!=d);
    vec<int> S={b};
    for(int i=1;i<=n;i++){
        if(i!=a&&i!=b&&i!=c&&i!=d&&SZ(S)<k-1)S.eb(i);
    }
    S.eb(d);
    assert(SZ(S)==k);
    vec<int> T1,T2;
    for(int i=0;i<k-1;i++)T1.eb(S[i]);
    for(int i=1;i<k;i++)T2.eb(S[i]);
    record(vplus(T1,a));
    record(vplus(T1,c));
    record(vplus(T2,a));
    record(vplus(T2,c));
    __flip(a,b);
    __flip(b,c);
    __flip(c,d);
    __flip(d,a);
}
void xor123(int a,int b,int c){
    vec<int> S;
    for(int i=1;i<=n;i++){
        if(i!=a&&i!=b&&i!=c&&SZ(S)<k-2)S.eb(i);
    }
    for(int i=0;i<SZ(S);i+=2){
        xor4cycle(a,S[i],c,S[i+1]);
    }
    S.eb(b);
    operate(vplus(S,a));
    operate(vplus(S,c));
}
void f3(int a,int b,int c){
    // if(k%4!=2)return;
    vec<int> S={a,b,c};
    for(int i=1;i<=n;i++){
        if(i!=a&&i!=b&&i!=c&&SZ(S)<k+2){
            S.eb(i);
        }
    }
    for(int i=0;i<SZ(S);i++){
        for(int j=max(i+1,3);j<SZ(S);j++){
            vec<int> T;
            for(int t=0;t<SZ(S);t++){
                if(t!=i&&t!=j)T.eb(S[t]);
            }
            operate(T);
        }
    }
    // __flip(a,b);
    // __flip(c,b);
    // __flip(a,c);
}

bool F2[510][510],E2[510][510];
int eval(){
    int cnte=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++)cnte+=F[i][j];
    }
    return cnte;
}
void solve_keven(int M){
    vec<int> T;
    for(int i=1;i<=n;i++){
        if(deg[i]&1)T.eb(i);
    }
    for(int i=0;i<SZ(T);i+=2){
        int a=T[i],b=T[i+1];
        vec<int> S;
        for(int i=1;i<=n;i++){
            if(i!=a&&i!=b&&SZ(S)<k-1)S.eb(i);
        }
        operate(vplus(S,a));
        operate(vplus(S,b));
    }
    for(int a=1;a<=n-3;a++){
        vec<int> S;
        for(int b=a+1;b<=n;b++){
            if(E[a][b])S.eb(b);
        }
        assert(~SZ(S)&1);
        for(int i=0;i<SZ(S);i+=2){
            int b=S[i],c=S[i+1];
            int d=n;
            while(d==b||d==c)--d;
            assert(d>a);
            xor4cycle(a,b,d,c);
        }
    }
    if(E[n-1][n]){
        auto tmp=Ans;
        memcpy(F2,F,sizeof F);
        memcpy(E2,E,sizeof E);
        auto e1=eval();
        f3(n-1,n,n-2);
        if(eval()<e1){
            Ans=tmp;
            memcpy(F,F2,sizeof F);
            memcpy(E,E2,sizeof E);
        }else return;
    }
    for(int a=n-2;a<=n;a++){
        for(int b=n-2;b<=n;b++){
            for(int c=n-2;c<=n;c++){
                if(a!=b&&a!=c&&b!=c&&E[a][b]&&E[b][c]){
                    xor123(a,b,c);
                }
            }
        }
    }
    // debl(E[n-1][n]);
    // debl(E[n-2][n]);
    // debl(E[n-2][n-1]);
}
void f4(int a,int b,int c,int d){
    // a--b
    // a--c
    // a--d
    // if(k%4!=3)return;
    __flip(a,b);
    __flip(a,c);
    __flip(b,c);
    vec<int> S={d};
    for(int i=1;i<=n;i++){
        if(i!=a&&i!=b&&i!=c&&i!=d&&SZ(S)<k-1)S.eb(i);
    }
    for(int i=0;i<k-2;i++){
        vec<int> T={a,b,c};
        for(int j=0;j<SZ(S)-1;j++){
            if(i!=j)T.eb(S[j]);
        }
        operate(T);
    }
    for(int i=0;i<k-2;i++){
        for(int j=i+1;j<k-2;j++){
            vec<int> T={a,b,c};
            for(int t=0;t<SZ(S);t++){
                if(t!=i&&t!=j)T.eb(S[t]);
            }
            operate(T);
        }
    }
}
void solve_kodd(int M){
    vec<int> P={0};
    vec<int> T;
    for(int i=1;i<=n;i++){
        if(~deg[i]&1)P.eb(i);
    }
    for(int i=1;i<=n;i++){
        if(deg[i]&1)T.eb(i),P.eb(i);
    }
    for(int i=0;i<SZ(T);i+=2){
        E[T[i]][T[i+1]]^=1;
        E[T[i+1]][T[i]]^=1;
    }
    for(int a=1;a<=n-3;a++){
        vec<int> S;
        for(int b=a+1;b<=n;b++){
            if(E[P[a]][P[b]])S.eb(b);
        }
        assert(~SZ(S)&1);
        for(int i=0;i<SZ(S);i+=2){
            int b=S[i],c=S[i+1];
            int d=n;
            while(d==b||d==c)--d;
            assert(d>a);
            xor4cycle(P[a],P[b],P[d],P[c]);
        }
    }
    if(E[P[n]][P[n-1]]){
        auto tmp=Ans;
        memcpy(F2,F,sizeof F);
        auto e1=eval();
        f4(P[n-2],P[n-1],P[n],P[n-3]);
        if(eval()<e1){
            Ans=tmp;
            memcpy(F,F2,sizeof F);
        }
    }
}
void solve_k3(int M){
    vec<int> T;
    for(int i=1;i<=n;i++){
        if(deg[i]&1)T.eb(i);
    }
    for(int i=0;i<SZ(T);i+=2){
        int a=T[i],b=T[i+1];
        E[a][b]^=1;
        E[b][a]^=1;
    }
    for(int i=1;i<=n;i++){
        vec<int> T;
        for(int j=i+1;j<=n;j++){
            if(E[i][j])T.eb(j);
        }
        assert(SZ(T)%2==0);
        for(int j=0;j<SZ(T);j+=2){
            record({i,T[j],T[j+1]});
            __flip(i,T[j]);
            __flip(i,T[j+1]);
            __flip(T[j+1],T[j]);
        }
    }
    if(E[n-1][n]){
        record({n-2,n-1,n});
        __flip(n-2,n-1);
        __flip(n-2,n);
        __flip(n-1,n);
    }
}
void solve_k2(){
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++){
            if(E[i][j]){
                __flip(i,j);
                record({i,j});
            }
        }
    }
}
void starmap(int N, int M, int K, int P, std::vector<int> U, std::vector<int> V) {
    n=N,k=K;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)E[i][j]=i!=j,F[i][j]=0;
    }
    memset(deg,0,sizeof deg);
    for(int i=1;i<=n;i++)deg[i]=n-1;
    for(int i=0;i<M;i++){
        E[U[i]][V[i]]^=1;
        E[V[i]][U[i]]^=1;
        --deg[U[i]];
        --deg[V[i]];
        F[U[i]][V[i]]^=1;
        F[V[i]][U[i]]^=1;
    }
    M=n*(n-1)/2-M;

    Ans.clear();
    if(k==2){
        solve_k2();
    }else if(k==3){
        solve_k3(M);
    }else if(k&1){
        solve_kodd(M);
    }else{
        solve_keven(M);
    }
    
    int ans=eval();
    report(ans);
    if(SZ(Ans)>P)Ans.clear();
    for(auto v:Ans)invert(v);
}