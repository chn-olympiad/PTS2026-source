#include "starmap.h"

#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(l);i>=(r);--i)
#define repn(i,n) for(int i=0;i<(n);++i)
#define sizc(x) ((int)(x).size())
#define allc(x) (x).begin(),(x).end()
#define fir first
#define sec second

int tc;

void init(int c, int t) {
    tc=c;
    return;
}

constexpr int N = 505;

bool G[N][N];
void flp(int x,int y){
    G[x][y]^=1,G[y][x]^=1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    memset(G,0,sizeof(G));
    repn(i,m)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
    if(k==3){
        int ans=n*(n-1);rep(i,1,n){
            int c=0;rep(j,1,n)if(j!=i&&G[i][j]==0)++c;
            ans-=c&1;
        }
        report(ans/2);
        rep(i,1,n){
            vector<int> pos;
            rep(j,1,n)if(j!=i&&G[i][j]==0)pos.push_back(j);
            while(pos.size()>=2){
                int x=pos.back();pos.pop_back();
                int y=pos.back();pos.pop_back();
                invert({i,x,y});
                flp(i,x),flp(i,y),flp(x,y);
            }
        }
        return;
    }
    if(k==2){
        report(n*(n-1)/2);
        rep(i,1,n)rep(j,i+1,n)if(!G[i][j])invert({i,j}),flp(i,j);
        return;
    }
    int ans=n*(n-1);
    if(k&1){
        rep(i,1,n){
            int c=0;rep(j,1,n)if(j!=i&&G[i][j]==0)++c;
            ans-=c&1;
        }
    }
    ans/=2;
    int now=0;
    rep(i,1,n)rep(j,i+1,n)if(G[i][j])++now;
    if((k*(k-1)/2)%2==0&&(ans-now)%2)--ans;
    report(ans);
}
