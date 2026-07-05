#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=510;
int C,T;
void init(int c, int t) {
    C=c,T=t;
    return;
}
int vis[N][N],ans,d[N];
void fz(int u,int v){
    ans-=vis[u][v];
    vis[u][v]^=1;
    vis[v][u]^=1;
    ans+=vis[u][v];
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++){
        d[i]=n&1;
        for(int j=1;j<=n;j++){
            vis[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        vis[u[i]][v[i]]=1;
        vis[v[i]][u[i]]=1;
        d[u[i]]^=1,d[v[i]]^=1;
    }
    vector<vector<int>>cz;
    if(k==2){
        ans=m;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!vis[i][j])cz.push_back({i,j}),fz(i,j);
            }
        }
        report(ans);
        for(auto x:cz){
            invert(x);
        }
        return ;        
    }
    if(k==3){
        ans=m;
        int gen=1;
        if(!d[gen]){
            for(int i=2;i<=n;i++)if(d[i]){gen=i;break;}
        }
        for(int i=1;i<=n;i++){
            if(i==gen)continue;
            for(int j=i+1;j<=n;j++){
                if(j==gen)continue;
                if(!vis[i][j]){
                    cz.push_back({gen,i,j});
                    fz(gen,i),fz(gen,j),fz(i,j);
                }
            }
        }
        for(int i=1,lst=0;i<=n;i++){
            if(i==gen)continue;
            if(!vis[gen][i]){
                if(lst){
                    cz.push_back({gen,lst,i});
                    fz(gen,i),fz(gen,lst),fz(i,lst);
                    lst=0;
                }else lst=i;
            }
        }
        report(ans);
        for(auto x:cz){
            invert(x);
        }
        return ;
    }
    report(n*(n-1)/2);
}
