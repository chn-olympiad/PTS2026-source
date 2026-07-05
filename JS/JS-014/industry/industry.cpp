#include <bits/stdc++.h>
using namespace std;
#define fir fist
#define sec second
#define pii pair<int,int>
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f;
const int mod=998244353;
int tid,n,q,dep[100010];
vector<int>g[100010];
int fa[100010][20];
void dfs(int u,int f)
{
    dep[u]=dep[f]+1;
    fa[u][0]=f;
    for(auto v:g[u])if(v^f)dfs(v,u);
}
int lca(int u,int v)
{
    if(dep[u]<dep[v])swap(u,v);
    for(int i=19;~i;i--)if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
    if(u==v)return u;
    for(int i=19;~i;i--)if(fa[u][i]^fa[v][i])u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>tid>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    cin>>q;
    if(tid==1)
    {
        // cout<<"dududu"<<endl;
        int rt=0;
        for(int i=1;i<=n;i++)if(g[i].size()==n-1)rt=i;
        while(q--)
        {
            int u,v,op1,op2,r,ans=0;
            cin>>u>>v>>op1>>op2>>r;
            vector<int>pu,pv;
            pu.pb(u),pv.pb(v);
            if(op1)
            {
                if(u!=v)pu.pb(v);
                if(u!=rt&&v!=rt)pu.pb(rt);
            }
            if(op2)
            {
                if(u!=v)pv.pb(u);
                if(u!=rt&&v!=rt)pv.pb(rt);
            }
            for(auto x:pu)for(auto y:pv)
            {
                int rk;
                if(x==rt)rk=(y==rt?1:2);
                else rk=(y==x?1:(y==rt?2:3));
                ans+=(rk<=r);
            }
            cout<<ans<<'\n';
        }
        return 0;
    }
    dfs(1,0);
    for(int i=1;i<20;i++)for(int j=1;j<=n;j++)fa[j][i]=fa[fa[j][i-1]][i-1];
    while(q--)
    {
        int u,v,op1,op2,r,ans;
        cin>>u>>v>>op1>>op2>>r;
        if(!op1&&!op2)ans=(u==v);
        else if(op1&&op2)ans=dep[u]+dep[v]-2*dep[lca(u,v)]+1;
        else ans=1;
        cout<<ans<<'\n';
    }
    return 0;
}
