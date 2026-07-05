#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return;
}
vector<int> v[510];
int to[510],g[510][510];
void starmap(int n,int m,int k,int p,vector<int> a,vector<int> b){
    for(int i=1;i<=n;i++)v[i].clear(),to[i]=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)g[i][j]=0;
    for(int i=0;i<m;i++){
        v[a[i]].push_back(b[i]);
        v[b[i]].push_back(a[i]);
        g[a[i]][b[i]]=g[b[i]][a[i]]=1;
    }
    vector<int> pnt;
    for(int i=1;i<=n;i++)if(v[i].size()%2==n%2)pnt.push_back(i);
    if(k%2){
        if(k*(k-1)/2%2)report(n*(n-1)/2-pnt.size()/2);
        else report(n*(n-1)/2-pnt.size()/2-((n*(n-1)/2-pnt.size()/2)%2!=m%2));
    }
    else if(k*(k-1)/2%2)report(n*(n-1)/2);
    else report(n*(n-1)/2-(n*(n-1)/2%2!=m%2));
    if(k==3){
        for(int i=0;i<pnt.size();i+=2)to[pnt[i]]=pnt[i+1],to[pnt[i+1]]=pnt[i];
        for(int i=1;i<=n;i++){
            vector<int> inv;
            for(int j=i+1;j<=n;j++)if(g[i][j]==(j==to[i]))inv.push_back(j);
            for(int j=0;j<inv.size();j+=2)invert(vector<int>{inv[j],inv[j+1],i}),g[inv[j]][inv[j+1]]^=1,g[inv[j+1]][inv[j]]^=1;
        }
    }
}
