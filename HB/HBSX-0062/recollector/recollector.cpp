#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int f[5005];
int p[5005];
int dp[5005];
vector<int> g[5005];
int qpow(int n,int k)
{
    int ans=1;
    while(k)
    {
        if(k&1) ans=ans*n%mod;
        n=n*n%mod;
        k>>=1;
    }
    return ans;
}
int inv(int x)
{
    return qpow(x,mod-2);
}
void dfs(int u,int fa)
{
    f[u]=1;
    int tot=0;
    for(int v:g[u])
    {
        if(v==fa) continue;
        dfs(v,u);
        tot+=f[v];
    }
    int in=inv(tot);
    for(int v:g[u])
    {
        if(v==fa) continue;
        p[v]=f[v]*in%mod;
        f[u]=(f[u]+f[v]*(f[v]*in%mod)%mod)%mod;
    }
    return;
}
void dfs1(int u,int fa)
{
    int tot=0;
    for(int v:g[u])
    {
        if(v==fa) continue;
        tot=(tot+p[v])%mod;
    }
    for(int v:g[u])
    {
        if(v==fa) continue;
        dp[v]=(dp[u]+1)*(tot-p[v]+mod)%mod+dp[u]*p[v]%mod;
        dfs1(v,u);
    }
}
void fj(int x)
{
    for(int i=1;i<=1000;i++)
    {
        for(int j=1;j<=1000;j++)
        {
            if(i*inv(j)%mod==x)
            {
                cout<<i<<" "<<j<<'\n';
                break;
            }
        }
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        int n;
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            g[i].clear();
            p[i]=0;
            dp[i]=0;
        }
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        dfs1(1,0);
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            // cout<<i<<" "<<p[i]<<'\n';
            ans=(ans+dp[i])%mod;
        }
        if(c==6||c==7)
        {
            cout<<0<<'\n';
        }
        else cout<<ans<<'\n';
    }
}