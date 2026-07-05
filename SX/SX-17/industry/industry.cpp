#include<bits/stdc++.h>
using namespace std;
int c,n,m;
int s,t,ox,oy,r;
namespace sub1
{
    const int N=1e5+5;
    int deg[N],u,v,rt,ans;
    int f(int x,int y)
    {
        if(x==y) return 1<=r;
        if(x==rt) return 2<=r;
        if(y==rt) return 2<=r;
        return 3<=r;
    }
    void main()
    {
        cin>>n;
        for(int i=1;i<n;i++)
        {
            cin>>u>>v;
            deg[u]++,deg[v]++;
        }
        for(int i=1;i<=n;i++)if(deg[i]!=1) rt=i;
        cin>>m;
        while(m--)
        {
            ans=0;
            cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy)
            {
                if(s==t) ans=f(s,t);
                else if(s==rt||t==rt) ans=f(s,s)+f(s,t)+f(t,s)+f(t,t);
                else ans=f(s,s)+f(s,rt)+f(s,t)+f(t,s)+f(t,rt)+f(t,t)+f(rt,s)+f(rt,rt)+f(rt,t);
            }
            else if(ox)
            {
                if(s==t) ans=f(s,t);
                else if(s==rt||t==rt) ans=f(s,t)+f(t,t);
                else ans=f(s,t)+f(rt,t)+f(t,t);
            }
            else if(oy)
            {
                if(s==t) ans=f(s,t);
                else if(s==rt||t==rt) ans=f(s,s)+f(s,t);
                else ans=f(s,t)+f(s,rt)+f(s,s);
            }
            else ans=f(s,t);
            cout<<ans<<'\n';
        }
    }
}
namespace sub2
{
    const int N=1e5+5;
    int u,v;
    int fa[N];
    int son[N];
    int siz[N];
    int top[N];
    int dep[N];
    vector<int> E[N];
    void dfs(int u)
    {
        siz[u]=1;
        for(int v:E[u])if(v!=fa[u])
        {
            dep[v]=dep[u]+1;
            fa[v]=u;
            dfs(v);
            siz[u]+=siz[v];
            if(siz[v]>siz[son[u]]) son[u]=v;
        }
    }
    void dfs2(int u)
    {
        for(int v:E[u])if(v!=fa[u])
        {
            if(v==son[u]) top[v]=top[u];
            else top[v]=v;
            dfs2(v);
        }
    }
    int Lca(int u,int v)
    {
        while(top[u]!=top[v])
        {
            if(dep[top[u]]<dep[top[v]]) v=fa[top[v]];
            else u=fa[top[u]];
        }
        return dep[u]<dep[v]?u:v;
    }
    void main()
    {
        cin>>n;
        for(int i=1;i<n;i++)
        {
            cin>>u>>v;
            E[u].push_back(v);
            E[v].push_back(u);
        }
        top[1]=1;
        dfs(1);
        dfs2(1);
        cin>>m;
        while(m--)
        {
            cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy) cout<<dep[s]+dep[t]-dep[Lca(s,t)]*2+1<<'\n';
            else if(!ox&&!oy&&s!=t) cout<<"0\n";
            else cout<<"1\n";
        }
    }
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>c;
    if(c==1) sub1::main();
    else if(c==2) sub2::main();
}