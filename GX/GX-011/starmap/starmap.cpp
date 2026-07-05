#include "starmap.h"

void init(int c,int t){
    return;
}
int d[5010],cnt,vis[5010];
int a[210][210];
void dfs(int u,int n,int p,int k){
    if(u==p){
        d[++cnt]=k;
        return;
    }
    dfs(u+1,n,p,k);
    dfs(u+1,n,p,(k|(1<<u)));
}
int ans,ansk;
void dfs2(int u,int n,int p,int cc,long long k){
    if(cc>p) return;
    if(u>cnt){
        int sum=0;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                if(a[i][j]) sum++;
            }
        }
        ans=std::max(ans,sum);
        if(ans==sum) ansk=k;
    }
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(((1<<i)&d[u])&&((1<<j)&d[u])) a[i][j]^=1;
        }
    }
    dfs2(u+1,n,p,cc+1,(k|(1<<u)));
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(((1<<i)&d[u])&&((1<<j)&d[u])) a[i][j]^=1;
        }
    }
    dfs2(u+1,n,p,cc,k);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    

    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    }

    dfs(0,n,k,0);
    dfs2(1,n,p,0,0LL);

    report(ans);
    int q=0;
    for(int i=1;i<=cnt;i++){
        if((1<<i)&ansk) q++;
    }
    std::vector<int>s[q];
    int x=0;
    for(int i=1;i<=cnt;i++){
        if((1<<i)&ansk){
            for(int j=0;j<n;j++){
                if((1<<j)&d[i]) s[x].push_back(j),x++;
            }
        }
    }
    for(int i=0;i<q;i++) invert(s[i]);
}