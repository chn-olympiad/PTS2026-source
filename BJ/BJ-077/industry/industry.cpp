#include<iostream>
#include<cstdio>
#include<algorithm>
#include<set>
#include<vector>
#include<ctime>
#include<cassert>
using namespace std;
typedef long long ll;
inline ll read()
{
    ll x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
ll n,q;
ll to[200005],nxt[200005],hd[100005],fr[200005],ce=1;
void adde(ll u,ll v)
{
    to[++ce]=v,fr[ce]=u,nxt[ce]=hd[u],hd[u]=ce;
}
ll ht[200005];
vector<ll> rh[200005];
void solv(ll e)
{
    if(ht[e])return;
    ll u=fr[e],v=to[e];
    for(int E=hd[v];E;E=nxt[E])
    {
        ll w=to[E];
        if(w==u)continue;
        solv(E);
        ht[e]=max(ht[e],ht[E]);
    }
    ht[e]++;
    rh[ht[e]].push_back(e);
}
vector<ll> ve[200005];
ll rk[200005];
bool cmp(ll x,ll y){return x>y;}
bool cmp1(ll x,ll y){return ve[x]<ve[y];}
ll nrk[200005];
ll f[200005];
ll fenw[200005];
void add(ll x,ll v)
{
    for(int i=x;i<=ce;i+=i&(-i))fenw[i]+=v;
}
ll query(ll x)
{
    ll r=0;
    for(int i=x;i;i-=i&(-i))r+=fenw[i];
    return r;
}
void dfs(ll u,ll fa)
{
    for(int e=hd[u];e;e=nxt[e])
    {
        ll v=to[e];
        if(v==fa)continue;
        f[v]=rk[e];
        add(f[v],1);
        dfs(v,u);
    }
}
struct Que
{
    ll t,r,id;
};
vector<Que> Q[100005];
ll ans[100005];
void dfsr(ll u,ll fa)
{
    for(auto x:Q[u])
    {
        ll t=x.t,r=x.r,id=x.id;
        ll s=query(ce)-query(f[t])+1;
        if(s<=r)ans[id]=1;
        else ans[id]=0;
    }
    for(int e=hd[u];e;e=nxt[e])
    {
        ll v=to[e];
        if(v==fa)continue;
        add(f[u],-1),f[u]=rk[e^1],add(f[u],1);
        add(f[v],-1),f[v]=ce,add(f[v],1);
        dfsr(v,u);
        add(f[u],-1),f[u]=ce,add(f[u],1);
        add(f[v],-1),f[v]=rk[e],add(f[v],1);
    }
}
namespace C1
{
    ll du[100005];
    void solve()
    {
        for(int i=1;i<=ce;i++)du[fr[i]]++,du[to[i]]++;
        ll rt=0;
        for(int i=1;i<=n;i++)if(du[i]>2)rt=i;
        ll q=read();
        while(q--)
        {
            ll s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(s==t)
            {
                ll x=1;
                cout<<(x<=r)<<'\n';
                continue;
            }
            set<ll> ps,pt;
            ps.clear(),pt.clear();
            if(ox==0)ps.insert(s);
            else ps.insert(s),ps.insert(t),ps.insert(rt);
            if(oy==0)pt.insert(t);
            else pt.insert(s),pt.insert(t),pt.insert(rt);
            ll rs=0;
            for(auto x:ps)for(auto y:pt)
            {
                ll rx=0;
                if(x==y)rx=1;
                else if(x==rt)rx=2;
                else rx=(y==rt?2:3);
                rs+=(rx<=r);
            }
            cout<<rs<<'\n';
        }
    }
};
namespace C2
{
    ll dep[100005],fat[100005][19];
    void dfs(ll u,ll fa)
    {
        dep[u]=dep[fa]+1;
        fat[u][0]=fa;
        for(int i=1;i<19;i++)fat[u][i]=fat[fat[u][i-1]][i-1];
        for(int e=hd[u];e;e=nxt[e])
        {
            ll v=to[e];
            if(v==fa)continue;
            dfs(v,u);
        }
    }
    ll lca(ll u,ll v)
    {
        if(dep[u]<dep[v])swap(u,v);
        ll d=dep[u]-dep[v];
        for(int i=18;i>=0;i--)if(d&(1<<i))u=fat[u][i];
        assert(dep[u]==dep[v]);
        if(u==v)return u;
        for(int i=18;i>=0;i--)if(fat[u][i]!=fat[v][i])u=fat[u][i],v=fat[v][i];
        return fat[u][0];
    }
    void solve()
    {
        dfs(1,0);
        ll q=read();
        while(q--)
        {
            ll s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(ox==0&&oy==0){cout<<(s==t?1:0)<<'\n';continue;}
            if(ox==0||oy==0){cout<<1<<'\n';continue;}
            cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
        }
    }
};
void solve(ll C)
{
    n=read();
    for(int i=1;i<n;i++)
    {
        ll u=read(),v=read();
        adde(u,v),adde(v,u);
    }
    if(C==1){C1::solve();return;}
    if(C==2){C2::solve();return;}
    ll q=read();
    for(int i=1;i<=q;i++)
    {
        ll s=read(),t=read(),ox=read(),oy=read(),r=read();
        Q[s].push_back({t,r,i});
    }
    for(int i=2;i<=ce;i++)
    {
        if(!ht[i])solv(i);
    }
    ce++;
    ll cn=0;
    for(int i=1;i<=n;i++)
    {
        for(auto x:rh[i])
        {
            ll u=fr[x],v=to[x];
            for(int e=hd[v];e;e=nxt[e])
            {
                ll w=to[e];
                if(w==u)continue;
                ve[x].push_back(rk[e]);
            }
            sort(ve[x].begin(),ve[x].end(),cmp);
        }
        ll sz=rh[i].size();
        for(int j=0;j<sz;j++)nrk[j]=rh[i][j];
        sort(nrk,nrk+sz,cmp1);
        for(int j=0;j<sz;j++)
        {
            if(j==0)rk[nrk[j]]=(++cn);
            else if(ve[nrk[j]]==ve[nrk[j-1]])rk[nrk[j]]=cn;
            else rk[nrk[j]]=(++cn);
        }
    }
    // for(int i=1;i<=ce;i++)
    // {
    //     cerr<<fr[i]<<' '<<to[i]<<' '<<rk[i]<<'\n';
    // }
    ll rt=1;
    f[rt]=ce,add(ce,1);
    dfs(rt,0);
    // for(int i=1;i<=n;i++)cout<<f[i]<<' ';cout<<'\n';
    dfsr(rt,0);
    for(int i=1;i<=q;i++)cout<<ans[i]<<'\n';
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    clock_t start=clock();
    ll c=read(),t=1;
    while(t--)solve(c);
    clock_t end=clock();
    // cerr<<(end-start)*1.00/CLOCKS_PER_SEC<<'\n';
    return c-c;
}