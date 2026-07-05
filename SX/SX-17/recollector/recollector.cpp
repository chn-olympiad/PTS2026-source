#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int mod=998244353;
int c,T,n;
int u,v,ans;
int siz[N];
int f[N][N],g[N],h[N];
int lim[N],inv[N];
vector<int> E[N];
void add(int &a,int b)
{
    a+=b;
    while(a>=mod) a-=mod;
}
void dfs(int u,int fa)
{
    siz[u]=1;
    if(u!=1&&E[u].size()==1)
    {
        f[u][1]=1;
        lim[u]=1;
        return;
    }
    for(int v:E[u])if(v!=fa)
    {
        dfs(v,u);
        siz[u]+=siz[v];
        add(ans,siz[v]);
    }
    for(int v:E[u])if(v!=fa)
    {
        g[0]=1;
        lim[u]=0;
        for(int w:E[u])if(w!=fa&&w!=v)
        {
            for(int i=0;i<=lim[u];i++)
            {
                for(int j=1;j<=lim[w];j++) add(h[i+j],1ll*f[w][j]*g[i]%mod);
            }
            lim[u]+=lim[w];
            for(int i=0;i<=lim[u];i++) g[i]=h[i],h[i]=0;
        }
        for(int i=1;i<=lim[v];i++)
        {
            for(int j=0;j<=lim[u];j++)
            {
                int P=1ll*i*inv[i+j]%mod*g[j]%mod*f[v][i]%mod;
                add(ans,mod-1ll*P*siz[v]%mod);
                add(f[u][i+1],P);
            }
        }
        for(int i=0;i<=lim[u];i++) g[i]=0;
    }
    lim[u]=0;
    for(int v:E[u])if(v!=fa) lim[u]=max(lim[u],lim[v]+1);
}
void solve()
{
    cin>>n;
    ans=0;
    for(int i=1;i<=n;i++)
    {
        E[i].clear();
        lim[i]=siz[i]=0;
        for(int j=0;j<=n;j++) f[i][j]=0;
    }
    for(int i=1;i<n;i++)
    {
        cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    inv[1]=1;
    for(int i=2;i<N;i++) inv[i]=mod-1ll*mod/i*inv[mod%i]%mod;
    cin>>c>>T;
    while(T--) solve();
    return 0;
}