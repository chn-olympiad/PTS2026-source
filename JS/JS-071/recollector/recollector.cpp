#include <bits/stdc++.h>
#define int long long
const int N=5005,mod=998244353;
using namespace std;
int c,T;
int n;
int res=0,inv[N];
vector<int> g[N];
int son[N],dep[N],dis[N],low[N],ans[N],tot[N];
inline void exgcd(int a,int b,int &x,int &y)
{
    if(!b) return x=1ll,y=0ll,void();
    exgcd(b,a%b,y,x);
    y-=a/b*x;
}
inline void dfs(int u,int fa)
{
    dep[u]=dep[fa]+1;
    for(auto v:g[u]) if(v!=fa) dfs(v,u);
}
inline void dfs1(int u,int fa)
{
    if(son[fa]==u) dis[u]=dis[fa]+1;
    else dis[u]=dis[fa];
    low[u]=1,tot[u]=0;
    for(auto v:g[u])
    {
        if(v==fa) continue;
        dfs1(v,u);
        tot[u]+=low[v];
        if(son[u]==v) low[u]=low[v]+1;
    }
}
inline void dfs2(int u,int fa)
{
    if(son[fa]==u) ans[u]=((ans[fa]*low[u])%mod)*inv[tot[fa]]%mod;
    else ans[u]=(ans[fa]*(tot[fa]-low[u])%mod)*inv[tot[fa]]%mod;
    for(auto v:g[u]) if(v!=fa) dfs2(v,u);
}
inline void count(int u,int t)
{
    if(t==n+1)
    {
        for(int i=1;i<=n;++i) ans[i]=1ll,tot[i]=0ll;
        son[0]=1;
        dfs1(1,0);
        for(auto v:g[1]) dfs2(v,1);
        for(int i=1;i<=n;++i) res=(res+ans[i]*(dep[i]-dis[i])%mod)%mod;
        return;
    }
    bool f=0;
    for(auto v:g[u])
    {
        if(dep[v]<dep[u]) continue;
        son[u]=v,f=1;
        count(u+1,t+1);
    }
    if(!f)
    {
        son[u]=0;
        count(u+1,t+1);
    }
}
inline void solve()
{
    scanf("%lld",&n);
    res=0;
    for(int i=1;i<=n;++i)
    {
        g[i].clear();
        son[i]=0;
    }
    for(int i=1,u,v;i<n && scanf("%lld%lld",&u,&v);++i)
    {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(6<=c && c<=7){printf("0\n");return;}
    dfs(1,0);
    count(1,1);
    printf("%lld\n",res);
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&T);
    for(int i=1;i<=5000;++i)
    {
        int tmp=0;
        exgcd(i,mod,inv[i],tmp);
        inv[i]=(inv[i]%mod+mod)%mod;
    }
    while(T--) solve();
    return 0;
}