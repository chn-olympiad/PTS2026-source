#include <bits/stdc++.h>
const int N=1e5+5,M=18;
using namespace std;
int c,n;
int m;
vector<int> g[N];
int deg[N],dep[N];
int f[N][M];
inline void dfs(int u,int fa)
{
    dep[u]=dep[fa]+1,f[u][0]=fa;
    for(int k=1;(1<<k)<dep[u];++k) f[u][k]=f[f[u][k-1]][k-1];
    for(auto v:g[u])
    {
        if(v==fa) continue;
        dfs(v,u);
    }
}
inline int LCA(int u,int v)
{
    if(dep[u]<dep[v]) swap(u,v);
    for(int k=16;~k;--k)
        if(dep[f[u][k]]>=dep[v]) u=f[u][k];
    for(int k=16;~k;--k)
    {
        if(dep[u]<dep[v]) swap(u,v);
        if(f[u][k]!=f[v][k]) u=f[u][k],v=f[v][k];
    }
    return f[u][0];
}
signed main()
{
    freopen("industry8.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1,u,v;i<n && scanf("%d%d",&u,&v);++i)
    {
        g[u].push_back(v);
        g[v].push_back(u);
        deg[u]++,deg[v]++;
    }
    scanf("%d",&m);
    if(c==1)
    {
        int rt=0;
        for(int i=1;i<=n;++i) if(deg[i]==n-1) rt=i;
        for(int i=1,s,t,ox,oy,r;i<=m && scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);++i)
        {
            int ans=0;
            if(ox && oy)
            {
                if(s==rt || t==rt) ans=r>=2?4:2;
                else ans=r>=3?9:r==2?7:3;
            }
            else if((!ox && oy) || (ox && !oy))
            {
                if(s==rt || t==rt) ans=r>=2?2:1;
                else ans=r>=3?3:r==2?2:1;
            }
            else
            {
                if(s==rt) ans=s==t?1:r>=2?1:0;
                else if(t==rt) ans=r>=2?1:0;
                else ans=r>=3?1:0;
            }
            printf("%d\n",ans);
        }
        
    }
    else if(c==2)
    {
        dfs(1,1);
        for(int i=1,s,t,ox,oy,r;i<=m && scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);++i)
        {        
                int ans=0;
                if(ox && oy) ans=dep[t]+dep[s]-2*dep[LCA(s,t)]+1;
                else if(ox && !oy) ans=1;
                else if(!ox && oy) ans=1;
                else ans=s==t?1:0;
                printf("%d\n",ans);
        }
    }
    return 0;
}