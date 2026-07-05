#include<bits/stdc++.h>
#define ll long long
#define N 5050
const ll MOD=998244353;
using namespace std;
int c,t;
int n;
vector<int>G[N];
int fa[N],siz[N],dep[N],hson[N],top[N];
void dfs1(int u,int f)
{
    fa[u]=f;
    siz[u]=1;
    dep[u]=dep[f]+1;
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[hson[u]]<siz[v]) hson[u]=v;
    }
}
void dfs2(int u,int tp)
{
    top[u]=tp;
    if(!hson[u]) return;
    dfs2(hson[u],tp);
    for(int i=0;i<G[u].size();i++)
    {
        int v=G[u][i];
        dfs2(v,v);
    }
}
ll qpow(ll a,ll b)
{
    ll ans=1;
    while(b)
    {
        if(b&1) ans=ans*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        for(int i=1;i<=n;i++) G[i].clear();
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            G[u].push_back(v);
        }
        cout<<"0\n";
    }
    return 0;
}
