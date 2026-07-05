#include "perm.h"
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
}
const int N=3e4;
int n;
int qz[N+5],p[N+5],vis[N+5],hz[N+5],df[N+5];
std::vector<int>e[N+5];
int z[N+5],tot;
std::vector<int>ans;
std::vector<int> perm(int _n) {
    n=_n;
    for(int i=0;i<=n;++i)vis[i]=0,e[i].clear(),p[i]=n;
    int x0=0;
    for(int i=0;i<n;++i){
        if(i==n-1){
            p[n-1]=0;
            x0=n-1;
            break;
        }
        int x=query(i+1,n-1);
        if(i==0)qz[i]=x,p[i]=x;
        else{
            if(x==qz[i-1])qz[i]=qz[i-1],df[i]=qz[i];
            else qz[i]=x,p[i]=x;
        }
        if(x==0){
            x0=i;
            break;
        }
    }
    for(int i=n-1;i>x0;--i){
        int x=query(0,i-1);
        if(i==n-1)hz[i]=x,p[i]=x;
        else{
            if(x==hz[i+1])hz[i]=hz[i+1],df[i]=hz[i];
            else hz[i]=x,p[i]=x;
        }
    }
    for(int i=0;i<n;++i)vis[p[i]]=1;
    for(int i=0;i<n;++i)if(p[i]==n)e[df[i]].push_back(i);
    for(int i=0;i<n;++i){
        for(int x:e[i]){
            z[++tot]=x;
        }
        if(!vis[i]){
            p[z[tot--]]=i;
        }
    }
    ans.clear();
    for(int i=0;i<n;++i)ans.push_back(p[i]);
    return ans;
}
