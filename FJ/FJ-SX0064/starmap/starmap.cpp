#include<bits/stdc++.h>
#include "starmap.h"
#define N 506
using namespace std;
vector<pair<int,int> > G[N];
int tot,col[N],vis[N*N],mt[N][N],deg[N];
vector<int> path;
void init(int c,int t) {}
void dfs(int u)
{
    int sz=G[u].size();
    for(int i=0;i<sz;i++)
    {
        if(vis[G[u][i].second])continue;
        vis[G[u][i].second]=1,dfs(G[u][i].first);
    }
    path.push_back(u),col[u]=1;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    tot=0;
    for(int i=1;i<=n;i++)
    {
        G[i].clear(),deg[i]=col[i]=0;
        for(int j=1;j<=n;j++)mt[i][j]=0;
    }
    for(int i=1;i<=n*n;i++)vis[i]=0;
    for(int i=0;i<m;i++)
        mt[u[i]][v[i]]=mt[v[i]][u[i]]=1;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)if(!mt[i][j])deg[i]^=1,deg[j]^=1;
    int ans=n*(n-1)/2,cnt=0;
    for(int i=1;i<=n;i++)cnt+=deg[i];
    ans-=cnt>>1,report(ans);
    for(int i=1;i<=n;i++)if(deg[i])
        for(int j=i+1;j<=n;j++)
            if(deg[j])
            {
                mt[i][j]^=1,mt[j][i]^=1,deg[i]^=1,deg[j]^=1;
                break;
            }
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
            if(!mt[i][j])G[i].push_back({j,++tot}),G[j].push_back({i,tot});
    for(int i=1;i<=n;i++)if(!col[i])
    {
        path.clear(),dfs(i);
        reverse(path.begin(),path.end());
        int sz=path.size();
        for(int j=1;j<sz-2;j++)
        {
            vector<int> tmp;
            tmp.push_back(path[0]);
            tmp.push_back(path[j]);
            tmp.push_back(path[j+1]);
            if(path[0]!=path[j]&&
               path[0]!=path[j+1]&&
               path[j]!=path[j+1])invert(tmp);
        }
    }
}
