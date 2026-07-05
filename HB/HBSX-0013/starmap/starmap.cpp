#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int cid;
int n,m,K,p;
void init(int c, int t){
    cid=c;
    return;
} 
int ans;
int tot;
vector<int> b[10005];
int c[505];
bool vis[505][505];
bool dfs(int u,int cnt){
    if(u==n+1){
        if(cnt!=K) return 0;
        for(int i=1;i<=K;i++){
            for(int j=i+1;j<=K;j++){
                vis[c[i]][c[j]]^=1;
                vis[c[j]][c[i]]^=1;
            }
        }
        int sum=0;
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(vis[i][j]) sum++;
        if(sum>ans){
            ans=sum;
            tot++;b[tot].clear();
            for(int i=1;i<=K;i++) b[tot].push_back(c[i]);
            return 1;
        }
        for(int i=1;i<=K;i++){
            for(int j=i+1;j<=K;j++){
                vis[c[i]][c[j]]^=1;
                vis[c[j]][c[i]]^=1;
            }
        }
        return 0;
    }
    if(cnt>K) return 0;
    bool flag=dfs(u+1,cnt);
    if(flag) return 1;
    cnt++;
    c[cnt]=u;
    flag=dfs(u+1,cnt);
    cnt--;
    return flag;
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> u,std::vector<int> v){ 
    tot=0;
    n=nn;m=mm;K=kk;p=pp;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vis[i][j]=0;
    for(int i=0;i<m;i++){
        int x=u[i],y=v[i]; 
        vis[x][y]=vis[y][x]=1;
    }
    ans=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++) ans+=vis[i][j];
    }
    while(dfs(1,0));
    report(ans);  
    for(int i=1;i<=tot;i++){ 
        invert(b[i]); 
    }
}
