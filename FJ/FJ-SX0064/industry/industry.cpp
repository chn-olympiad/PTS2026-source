#include<bits/stdc++.h>
#define endl '\n'
#define N 100006
using namespace std;
int id,rt,n,Q,dep[N],fa[N][20];
vector<int> G[N];
void dfs(int u,int ft)
{
    dep[u]=dep[ft]+1;
    fa[u][0]=ft;
    for(int i=1;i<20;i++)
        fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int v:G[u])if(v!=ft)dfs(v,u);
}
int LCA(int u,int v)
{
    if(dep[u]<dep[v])swap(u,v);
    for(int i=19;~i;i--)
        if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
    if(u==v)return u;
    for(int i=10;~i;i--)
        if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
int getdis(int u,int v) {return dep[u]+dep[v]-2*dep[LCA(u,v)];}
int solve(int u,int v,int rk)
{
    if(u==rt)
    {
        if(rk==1)return u==v;
        if(rk==2)return u!=v;
        return 0;
    }
    if(rk==1)return (u==v)||(u==rt&&u!=v)||(u!=rt&&v==rt);
    if(rk==3)return (u!=rt&&v!=rt&&u!=v);
    return 0;
}
vector<int> path(int u,int v)
{
    vector<int> vec;
    int lca=LCA(u,v);
    for(;u!=lca;u=fa[u][0])vec.push_back(u);
    vec.push_back(lca);
    for(;v!=lca;v=fa[v][0])vec.push_back(v);
    return vec;
}
main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&id,&n);
    for(int i=1,u,v;i<n;i++)
    {
        scanf("%d%d",&u,&v);
        G[u].push_back(v),G[v].push_back(u);
    } dfs(1,0);
    rt=-1;
    for(int i=1;i<=n;i++)
        if(G[i].size()==n-1)rt=i;
    scanf("%d",&Q);
    while(Q--)
    {
        int u,v,p,q,rk;
        scanf("%d%d%d%d%d",&u,&v,&p,&q,&rk);
        if(rk==1)
        {
            if(p==1&&q==1)
                printf("%d\n",getdis(u,v)+1);
            if(p==0&&q==0)
                printf("%d\n",(u==v));
            if(p==1&&q==0)
                printf("%d\n",1);
            if(p==0&&q==1)
                printf("%d\n",1);
            continue;
        }
        int ans=0;
        if(p==1&&q==1)
        {
            auto X=path(u,v);
            auto Y=path(u,v);
            for(int x:X)for(int y:Y)for(int j=1;j<=rk;j++)ans+=solve(x,y,j);
        }
        if(p==0&&q==0)
        {
            auto X=path(u,u);
            auto Y=path(v,v);
            for(int x:X)for(int y:Y)for(int j=1;j<=rk;j++)ans+=solve(x,y,j);
        }
        if(p==1&&q==0)
        {
            auto X=path(u,v);
            auto Y=path(v,v);
            for(int x:X)for(int y:Y)for(int j=1;j<=rk;j++)ans+=solve(x,y,j);
        }
        if(p==0&&q==1)
        {
            auto X=path(u,u);
            auto Y=path(u,v);
            for(int x:X)for(int y:Y)for(int j=1;j<=rk;j++)ans+=solve(x,y,j);
        }
        printf("%d\n",ans);
    }
    return 0;
}
