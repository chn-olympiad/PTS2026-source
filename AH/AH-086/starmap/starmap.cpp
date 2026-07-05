#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return;
}
int g[105][105],a[105],ys[105][105],cnt,maxn[105];
int n;
void dfs(int x){
    if(x==cnt+1){
        for(int i=1;i<=cnt;i++){
            if(ys[i][0]){
                for(int j=1;j<=n;j++){
                    for(int k=1;k<=n;k++){
                         if(j!=k&&ys[i][j]&&ys[i][k]){
                            g[j][k]=!g[j][k];
                         }
                    }
                }
            }
        }
        int ans=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(g[i][j])ans++;
            }
        }
        if(ans>maxn[0]){
            maxn[0]=ans;
            for(int i=1;i<=cnt;i++){
                maxn[i]=ys[i][0];
            }
        }
        for(int i=1;i<=cnt;i++){
            if(ys[i][0]){
                for(int j=1;j<=n;j++){
                    for(int k=1;k<=n;k++){
                         if(j!=k&&ys[i][j]&&ys[i][k]){
                            g[j][k]=!g[j][k];
                         }
                    }
                }
            }
        }
        return;
    }
    ys[x][0]=1;
    dfs(x+1);
    ys[x][0]=0;
    dfs(x+1);
}
void starmap(int nn,int m,int k,int p,vector<int>u,vector<int>v){
    n=nn;
    memset(g,0,sizeof(g));
    memset(a,0,sizeof(a));
    memset(ys,0,sizeof(ys));
    cnt=0;
    for(int i=1;i<=k;i++)a[i]=1;
    do{
        cnt++;
        for(int i=1;i<=n;i++)ys[cnt][i]=a[i];
    }while(prev_permutation(a+1,a+n+1));
    for(int i=0;i<m;i++)g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    dfs(1);
    report(maxn[0]);
    vector<int>s;
    for(int i=1;i<=cnt;i++){
        if(maxn[i]){
            s.clear();
            for(int j=1;j<=n;j++){
                if(ys[i][j]){
                    s.push_back(j);
                }
            }
            invert(s);
        }
    }
}
