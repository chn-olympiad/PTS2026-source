#include<bits/stdc++.h>
using namespace std;
#define  ll long long
#define P pair<ll,ll> 
void read(ll& x)
{
    char ch=getchar();
    ll f=1;x=0;
    while(ch<'0'||ch>'9'){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-48;
        ch=getchar();
    }
    x=x*f;
}
const ll N_ = 2e5+10,M_=2e5+10;
ll siz[N_],V[M_],tot,cnt,dep[N_],C,N,head[N_],M,top[N_],dfn[N_],son[N_],fa[N_],to[M_];
void add(ll u,ll v)
{V[++tot]=v;to[tot]=head[u];head[u]=tot;}
void dfs(ll u,ll f)
{
    siz[u]=1;
    ll mx=0;
    for(int i=head[u];i;i=to[i])
    {
        ll v=V[i];
        if(v==f)continue;
        fa[v]=u;
        dep[v]=dep[u]+1;
        dfs(v,u);
        siz[u]+=siz[v];
        if(siz[v]>mx)mx=siz[v],son[u]=v;
    }
}
void dfs1(ll u,ll k)
{
    dfn[u]=++cnt;
    top[u]=k;
    if(son[u])dfs(son[u],k);
    for(int i=head[u];i;i=to[i])
    {
        ll v=V[i];
        if(dfn[v])continue;
        dfs1(v,v);
    }
}
ll lca(ll u,ll v)
{
    while(top[u]!=top[v])
    {
        if(dep[top[u]]>=dep[top[v]])u=fa[top[u]];
        else v=fa[top[v]];
    }
    if(dep[u]>dep[v])return v;
    else return u;
}
struct D_{
    void main()
    {
        read(M);
        while(M--)
        {
            ll s,t,ox,oy,r;
            read(s);read(t);read(ox);read(oy);read(r);
            if(ox==0||oy==0)
            {
                cout<<1<<'\n';
                continue;
            }
            else{
                ll LCA=lca(s,t);
                cout<<dep[s]+dep[t]-dep[LCA]-dep[fa[LCA]]<<'\n';
            }
        }
    }
}D;
int main()
{
    // cout<<"1"<<endl;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    read(C);read(N);
    dep[1]=1;
    for(int i=1;i<N;i++)
    {
        ll u;ll v;
        read(u);read(v);
        add(u,v);add(v,u);
    }
    dfs(1,-1);dfs1(1,1);
    if(C<=2)D.main();
    return 0;
}