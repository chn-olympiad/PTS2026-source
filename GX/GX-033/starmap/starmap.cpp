#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define popcount(x) __builtin_popcount(x)
const int N=500;
void init(int c,int t){
    return;
}
int ma[N+5][N+5],f[1<<18],deg[N+5];
inline void adde(int n,int u,int v){
    if(u>v) swap(u,v);
    int w=(ma[u][v]? -1:1),mask=(1<<(u-1))+(1<<(v-1)); ma[u][v]^=1;
    for(int S=mask;S<(1<<n);S=(S+1)|mask) f[S]+=w;
    return;
}
inline void adde2(int n,int u,int v){
    if(u>v) swap(u,v);
    int w=(ma[u][v]? -1:1); ma[u][v]^=1,deg[u]+=w,deg[v]+=w;
    return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    vector<vector<int> > rec; int lim=k*(k-1)/2,ans=m;
    if(k==3){
        for(int i=0;i<m;i++) adde2(n,u[i],v[i]);
        while(1){
            int jud=0;
            for(int i=1;i<=n;i++){
                if(n-1-deg[i]>=2){
                    int x=-1;
                    for(int j=1;j<=n;j++){
                        if(j==i) continue;
                        if(ma[min(j,i)][max(j,i)]==0){
                            if(x==-1) x=j;
                            else{
                                ans+=3-2*ma[min(x,j)][max(x,j)];
                                adde2(n,i,j),adde2(n,i,x),adde2(n,x,j);
                                rec.push_back({i,j,x}); break;
                            }
                        }
                    }
                    jud=1; break;
                }
            }
            if(jud==0) break;
        }
        for(int i=1;i<=n;i++){
            deg[i]=0;
            for(int j=i;j<=n;j++) ma[i][j]=0;
        }
        report(ans);
        for(auto now:rec) invert(now);
        return;
    }
    for(int i=0;i<m;i++) adde(n,u[i],v[i]);
    while(1){
        int jud=0;
        for(int S=0;S<(1<<n);S++){
            if(popcount(S)!=k) continue;
            if(lim>2*f[S]){
                ans+=lim-2*f[S];
                vector<int> tmp;
                for(int i=0;i<n;i++){
                    if((S>>i)&1){
                        tmp.push_back(i+1);
                        for(int j=i+1;j<n;j++){
                            if((S>>j)&1) adde(n,i+1,j+1);
                        }
                    }
                }
                rec.push_back(tmp),jud=1; break;
            }
        }
        if(jud==0) break;
    }
    for(int S=0;S<(1<<n);S++) f[S]=0;
    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j++) ma[i][j]=0;
    }
    report(ans);
    for(auto now:rec) invert(now); return;
}