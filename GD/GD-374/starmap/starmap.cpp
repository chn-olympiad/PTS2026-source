#include<bits/stdc++.h>
#define rep(i,X,Y) for(int i=(X);i<=(Y);i++)
#define Rep(i,X,Y) for(int i=(X);i<(Y);i++)
#include "starmap.h"
using namespace std;
int C,T;
void init(int c, int t) {
    C=c; T=t;
    return;
}
const int MAXN=500+10;
int N;
int g[MAXN][MAXN];
int d[MAXN];
int c[MAXN];
int res[MAXN];
void dfs(int u,int col) {
    c[u]=col;
    rep(i,1,N) {
        if(!g[u][i]&&!c[i]) {
            dfs(i,col);
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    N=n;
    rep(i,1,n) rep(j,1,n) g[i][j]=1;
    rep(i,1,n) g[i][i]=1e9;
    Rep(i,0,m) {
        g[u[i]][v[i]]=g[v[i]][u[i]]=0x3f;
    }
}