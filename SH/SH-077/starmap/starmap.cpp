#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int C,T,N,G[550][550],flg=0;
vector<vector<int>>Ops;
void init(int c,int t){
    C=c,T=t;
}
void dfs3(int u){
    if(u==N-1)return;
    for(int i=1;i<=N;i++)
    for(int j=1;j<=N;j++)if(i!=j&&i!=u&&j!=u){
        int x=G[u][i]+G[u][j]+G[i][j];
        if(x<2){
            vector<int>v;
            v.push_back(i),v.push_back(j);v.push_back(u);
            //cout<<u<<' '<<i<<' '<<j<<endl;
            Ops.push_back(v);
            G[i][j]^=1,G[u][i]^=1,G[u][j]^=1;
            G[j][i]^=1,G[i][u]^=1,G[j][u]^=1;
            flg=1;
        }
    }
    dfs3(u+1);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    N=n;
    if(k==2){
        report(n*(n-1)/2);
        memset(G,0,sizeof G);
        for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
        for(int i=1;i<n;i++)
        for(int j=i+1;j<=n;j++)if(!G[i][j]){
            vector<int>v;
            v.push_back(i),v.push_back(j);
            invert(v);
        }
    }if(k==3){
        int tm=time(0);
        memset(G,0,sizeof G);Ops.clear();
        for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
        for(int i=0;i<4;i++){
            flg=0;
            dfs3(1);
            if(!flg)break;
        }
        int ans=0;
        for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if(G[i][j])ans++;
        report(ans);
        for(auto v:Ops)invert(v);
    }else{
        report(n*(n-1)/2);
    }
}
