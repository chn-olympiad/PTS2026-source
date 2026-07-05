#include <bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
using namespace std;
const int N=100005;
int cid,n,m,rt,deg[N],dep[N],fa[N][20],sz[N],to[N];
vector<int>e[N],a,b;
void dfs(int u,int f)
{
    sz[u]=1;
    dep[u]=dep[f]+1;
    fa[u][0]=f;
    for(auto v:e[u])
    {
        if(v!=f) dfs(v,u),sz[u]+=sz[v];
    }
    return;
}
void dfs2(int u,int f)
{
    for(auto v:e[u])
    {
        if(sz[v]>sz[to[u]]) to[u]=v;
    }
    for(auto v:e[u])
    {
        if(v==f) continue;
        int tmp=sz[v];
        sz[u]-=tmp,sz[v]=n;
        dfs2(v,u);
        sz[v]=tmp,sz[u]=n;
    }
    return;
}
void dfs3(int u,int f)
{
    sz[u]=1;
    for(auto v:e[u])
    {
        if(v!=f) dfs3(v,u),sz[u]+=sz[v];
    }
    return;
}
int lca(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=17;i>=0;i--)
    {
        if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
    }
    if(x==y) return x;
    for(int i=17;i>=0;i--)
    {
        if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
    }
    return fa[x][0];
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>cid>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        e[u].pb(v),e[v].pb(u);
        deg[u]++,deg[v]++;
    }
    dfs(1,0);
    dfs2(1,0);
    for(int j=1;j<=17;j++)
    {
        for(int i=1;i<=n;i++) fa[i][j]=fa[fa[i][j-1]][j-1];
    }
    for(int i=1;i<=n;i++)
    {
        if(deg[i]==n-1) rt=i;
    }
    cin>>m;
    while(m--)
    {
        int s,t,tx,ty,k;
        cin>>s>>t>>tx>>ty>>k;
        if(cid==2)
        {
            if(tx==0&&ty==0) cout<<(s==t)<<'\n';
            else if(tx+ty==1) cout<<1<<'\n';
            else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
            continue;
        }
        if(cid==1)
        {
            a.clear(),b.clear();
            if(tx==0) a.pb(s);
            else
            {
                int u=lca(s,t);
                a.pb(s);
                if(s!=t) a.pb(t);
                if(u!=s&&u!=t) a.pb(u);
            }
            if(ty==0) b.pb(t);
            else
            {
                int u=lca(s,t);
                b.pb(t);
                if(s!=t) b.pb(s);
                if(u!=s&&u!=t) b.pb(u);
            }
            int ans=0;
            for(auto u:a)
            {
                for(auto v:b)
                {
                    int res=0;
                    if(u==rt)
                    {
                        if(v==rt) res=1;
                        else res=2;
                    }
                    else
                    {
                        if(v==u) res=1;
                        else if(v==rt) res=2;
                        else res=3;
                    }
                    ans+=(res<=k);
                }
            }
            cout<<ans<<'\n';
            continue;
        }
        if(cid==3||cid==4)
        {
            if(s==t) cout<<1<<'\n';
            else if(to[s]==t) cout<<1<<'\n';
            else cout<<0<<'\n';
            continue;
        }
        dfs3(s,0);
        int res=1;
        for(int i=1;i<=n;i++)
        {
            if(sz[i]>sz[t]) res++;
        }
        cout<<(res<=k)<<'\n';
    }
    return 0;
}
//g++ industry.cpp -o industry -std=gnu++14 -O2 -static && ./industry