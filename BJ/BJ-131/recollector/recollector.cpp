#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5005;
const int mod=998244353;
int c,t,n,ans;
int inv[maxn],siz[maxn],dep[maxn],s[maxn];
vector<int>g[maxn];
int f[maxn][maxn],h1[maxn],h2[maxn];
inline int qpow(int x,int y)
{
    int res=1;
    while(y)
    {
        if(y&1) res=res*x%mod;
        y>>=1,x=x*x%mod;
    }
    return res;
}
inline void dfs(int u,int fa)
{
    siz[u]=1,dep[u]=1;
    for(int i=0;i<g[u].size();i++)
    {
        int v=g[u][i];
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
        dep[u]=max(dep[u],dep[v]+1);
    }

    for(int i=0;i<g[u].size();i++)
    {
        int v=g[u][i];
        if(v==fa) continue;
        s[u]=0;
        h2[0]=1;

        for(int j=0;j<g[u].size();j++)
        {
            int v1=g[u][j];
            if(v1==fa || v1==v) continue;
            for(int k=0;k<=s[u];k++)
                for(int l=0;l<=dep[v1];l++)
                    h1[k+l]=(h1[k+l]+h2[k]*f[v1][l]%mod)%mod;
            s[u]+=dep[v1];
            for(int k=0;k<=s[u];k++)
                swap(h1[k],h2[k]),h1[k]=0;
        }
        //cout<<u<<":";
        //for(int k=0;k<=s[u];k++)
        //    cout<<h2[k]<<" ";
        //cout<<"\n";
        for(int j=0;j<=dep[v];j++)
        for(int k=0;k<=s[u];k++)
        {
            ans=(ans+h2[k]*k%mod*inv[j+k]%mod*f[v][j]%mod*siz[v]%mod)%mod;
            //cout<<u<<" "<<v<<" "<<k<<" "<<ans<<"\n";
            f[u][j+1]=(f[u][j+1]+h2[k]*j%mod*inv[j+k]%mod*f[v][j]%mod)%mod;
        }

    }
    if(g[u].size()==1)
        f[u][1]=1;
    //for(int i=0;i<=s[u];i++)
    //    cout<<u<<" "<<i+1<<" "<<f[u][i+1]<<"\n";
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    for(int i=1;i<=5000;i++)
        inv[i]=qpow(i,mod-2);
    while(t--)
    {
        ans=0;
        cin>>n;
        for(int i=0;i<=n;i++)
        {
            g[i].clear();
            siz[i]=dep[i]=s[i]=0;
            for(int j=0;j<=n;j++)
                f[i][j]=0;
        }
        for(int i=1;i<n;i++)
        {
            int u,v;cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        cout<<ans<<"\n";
    }

    return 0;
}
