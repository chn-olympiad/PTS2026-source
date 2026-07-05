#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void report(int c);
void invert(vector<int>s);
void init(int c,int t){return ;}
int id[510][510],f[1<<8];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=1,k=0;i<=n;i++) for(int j=i+1;j<=n;j++) id[i][j]=k,k++;
    vector<int>V;
    for(int S=1;S<(1<<n);S++) if(__builtin_popcount(S)==k){
        V.push_back(S);
        f[S]=0;
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(S>>i-1&1&&S>>j-1&1) f[S]|=1<<id[i][j];
    }
    vector<bool>vis(1<<n*(n-1)/2,0);
    int S=0;for(int i=0;i<m;i++) S|=1<<id[u[i]][v[i]];
    int mx=0;vector<int>ans,now;
    function<void(int,int)>dfs=[&](int S,int u){
        vis[S]=1;
        if(__builtin_popcount(S)>mx){
            mx=__builtin_popcount(S);
            ans=now;
        }
        for(auto i:V) if(!vis[S^f[i]]&&u<p) now.push_back(i),dfs(S^f[i],u+1),now.pop_back();
    };dfs(S,0);
    report(mx);
    for(auto o:ans){
        vector<int>V;for(int i=1;i<=n;i++) if(o>>i-1&1) V.push_back(i);
        invert(V);
    }
}