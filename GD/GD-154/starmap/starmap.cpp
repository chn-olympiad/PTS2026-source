#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=l;i<=r;++i)
const int N=510*510;
void init(int c, int t) {
    return;
}
int g[510][510],pp[N],ls[510][510];
vector<int> op[510*510];
int d[N];
inline bool cmp(int x,int y){
    return d[x]<d[y];
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    rep(i,1,n) rep(j,1,n) g[i][j]=0;
    rep(i,0,p) op[i].clear();
    rep(i,0,m-1) g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    rep(i,1,n) rep(j,1,n) ls[i][j]=g[i][j];
    int mx=m,now=m*2;
    rep(i,1,p){
        rep(j,1,n) d[j]=0,pp[j]=j;
        rep(x,1,n){
            rep(y,1,n) if(g[x][y]) ++d[x];
        }
        sort(pp+1,pp+n+1,cmp);
        // rep(j,1,n) pp[j]=j;
        // rand();rand();rand();
        random_shuffle(pp+1,pp+n+1);
        rep(j,1,k) op[i].push_back(pp[j]);
        // random_shuffle(pp+1,pp+n+1);
        // rep(j,k/2+1,k) op[i].push_back(pp[j]);
        // cout<<i<<": ";
        // for(int v:op[i]) cout<<v<<" ";
        // cout<<"\n";
        rep(j,1,k){
            rep(t,j+1,k){
                g[pp[j]][pp[t]]^=1,g[pp[t]][pp[j]]^=1;
                now+=2*(g[pp[t]][pp[j]]==1);
                now-=2*(g[pp[t]][pp[j]]==0);
            }
        }
        mx=max(mx,now/2);
    }  
    // cout<<mx<<"\n";
    report(mx);
    rep(i,1,n) rep(j,1,n) g[i][j]=ls[i][j]; 
    now=m*2;
    rep(i,1,p){
        for(int j=0;j<op[i].size();++j){
            for(int t=j+1;t<op[i].size();++t){
                int u=op[i][j],v=op[i][t];
                g[u][v]^=1,g[v][u]^=1;
                now+=2*(g[u][v]==1);
                now-=2*(g[u][v]==0);
            }
        }
        if(now/2==mx){
            rep(j,1,i){
                // for(int v:op[j]) cout<<v<<" ";
                // cout<<"\n";
                invert(op[j]);
            }
            return ;
        }
    }
    // report(n*(n-1)/2);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}




