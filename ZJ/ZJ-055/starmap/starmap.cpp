#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int c[505][505];int d[505];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++){
        d[i]=0;
        for(int j=1;j<=n;j++)c[i][j]=0;
    }
    for(int i=0;i<m;i++){
        c[u[i]][v[i]]=c[v[i]][u[i]]=1;d[u[i]]++,d[v[i]]++;
    }
    vector<vector<int> >ans;int sum=m;
    while(1){
        int x=0;
        for(int i=1;i<=n;i++)if(d[i]<=n-3)x=i;
        if(!x)break;
        int u=0,v=0;
        for(int i=1;i<=n;i++)if(i!=x&&!c[x][i]){
            if(!u)u=i;
            else if(!v)v=i;
        }
        vector<int>tmp;tmp.emplace_back(u),tmp.emplace_back(v),tmp.emplace_back(x);
        ans.emplace_back(tmp);
        d[x]-=c[x][u]+c[x][v];
        d[u]-=c[u][x]+c[u][v];
        d[v]-=c[v][x]+c[v][u];
        sum-=c[x][u]+c[x][v]+c[u][v];
        c[x][u]^=1,c[x][v]^=1,c[u][v]^=1;
        c[u][x]^=1,c[v][x]^=1,c[v][u]^=1;
        d[x]+=c[x][u]+c[x][v];
        d[u]+=c[u][x]+c[u][v];
        d[v]+=c[v][x]+c[v][u];
        sum+=c[x][u]+c[x][v]+c[u][v];
    }
    report(sum);
    for(auto v:ans)invert(v);
}
