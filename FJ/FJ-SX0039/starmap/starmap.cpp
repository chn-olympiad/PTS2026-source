#include "starmap.h"
#include<bits/stdc++.h>
#define pii pair<int,int>
#define X first
#define Y second
#define pb push_back
using namespace std;
const int N=505;
int C,T,n,m,kk,mp[N][N],cnt,c[N],b[N],vis[20005];
vector<int> h[20005];
void init(int c,int t){
    return C=c,T=t,void();
}
void dfs(int x){
    if(x==kk+1){
        ++cnt;
        // cout<<cnt<<endl;
        for(int i=1;i<=kk;++i) h[cnt].push_back(c[i]);
        return ;
    }
    for(int i=1;i<=n;++i){
        if(!b[i]){
            c[x]=i,b[i]=1;
            dfs(x+1);
            b[i]=0;
        }
    }
}
void change(int op){
    for(int i=0;i<kk;++i){
        for(int j=i+1;j<kk;++j){
            int x=h[op][i],y=h[op][j];
            mp[x][y]^=1,mp[y][x]^=1;
        }
    }
}
int ask(int op){
    int w=0;
    for(int i=0;i<kk;++i){
        for(int j=i+1;j<kk;++j){
            int x=h[op][i],y=h[op][j];
            w+=mp[x][y];
        }
    }
    return w;
}
void starmap(int nn, int mm, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    n=nn,m=mm,kk=k,cnt=0;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j) mp[i][j]=0;
    for(int i=0;i<m;++i){
        int x=u[i],y=v[i];
        mp[x][y]=mp[y][x]=1;
    }
    // cout<<"ksal"<<endl;
    dfs(1);
    int tot=0;
    // cout<<"sakl"<<endl;
    while(1){
        int yu=0;
        for(int i=1;i<=cnt;++i){
            int w=ask(i);
            if((kk*(kk-1)/2)-w>w&&tot+(vis[i]?-1:1)<=p){
                tot+=(vis[i]?-1:1);
                change(i);
                vis[i]^=1;
                yu=1;
            }
        }
        if(!yu) break;
    }
    int ans=0;
    for(int i=1;i<=n;++i){
        for(int j=i+1;j<=n;++j){
            ans+=mp[i][j];
        }
    }
    report(ans);
    for(int i=1;i<=cnt;++i){
        if(vis[i]) invert(h[i]);
    }
    for(int i=1;i<=cnt;++i)
        h[i].clear(),vis[i]=0;
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static