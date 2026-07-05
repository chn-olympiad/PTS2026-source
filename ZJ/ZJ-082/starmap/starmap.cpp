#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int ans;
bool g[N][N];
vector<int>vec;
int idx;
void dfs(int dep,int las,int k,int p,int n){
    if(++idx>3e6)return;
    if(dep%k==1&&dep>1){
        for(int u:vec){
            for(int v:vec)
                g[u][v]^=1;
        }
        int cnt=0;
        for(int u=1;u<=n;u++)
            for(int v=u+1;v<=n;v++)
                cnt+=g[u][v];
        ans=max(ans,cnt);
        las=0;
    }
    if(dep==k*p+1)return;
    for(int i=las+1;i<=n;i++){
        vec.push_back(i);
        dfs(dep+1,i,k,p,n);
        vec.pop_back();
    }
}
void init(){
    //???
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=0;i<u.size();i++)
        g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    dfs(1,0,k,p,n);
    report(ans);
}