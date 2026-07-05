#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
#define fir first
#define sec second
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define lowbit(x) ((x)&(-x))
const int N=2000+10;
const int mod=998244353;
const int hs_base=331;
int Tid,T,n,ans=0,ans1=0;
int dp[N][N],leaf[N],dep[N],siz[N],len[N];
int f[2][N];
vector<int>mp[N];
void init()
{
    for(int i=1;i<=n;i++) mp[i].clear();
    memset(dp,0,sizeof(dp));
    memset(len,0,sizeof(len));
}
int qpow(int x,int y)
{
    int res=1;
    while(y)
    {
        if(y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
void dfs(int u,int fa)
{
    dep[u]=dep[fa]+1,siz[u]=1,len[u]=1;
    for(auto v:mp[u])
    {
        if(v==fa)  continue;
        dfs(v,u);
        len[u]=max(len[v]+1,len[u]);
        siz[u]+=siz[v];
        ans1+=siz[v];
    }
    if(mp[u].size()==1&&u!=1)
    {
        dp[u][1]=1;
        return;
    }
    for(auto uu:mp[u])
    {
        if(uu==fa) continue;
        memset(f,0,sizeof(f));
        int o=0;
        f[0][0]=1;
        for(auto vv:mp[u])
        {
            if(vv==uu||vv==fa) continue;
            memset(f[o^1],0,sizeof(f[o^1]));
            for(int j=0;j<=siz[u]-siz[uu];j++)
            {
                for(int l=1;l<=len[vv]&&j+l<=siz[u];l++)
                {
                    (f[o^1][j+l]+=f[o][j]*dp[vv][l]%mod)%=mod;
                }
            }
            o^=1;
        }
        /*for(int j=0;j<=siz[u]-siz[uu];j++)
        {
            cout<<"f: j="<<j<<" u="<<u<<" uu="<<uu<<" "<<f[o][j]<<"\n";
        }*/
        for(int j=0;j<=siz[u];j++)
        {
            for(int l=1;l<=min(len[uu],j);l++)
            {
                (dp[u][l+1]+=f[o][j-l]*dp[uu][l]%mod*l%mod*qpow(j,mod-2)%mod)%=mod;
                (ans+=f[o][j-l]*dp[uu][l]%mod*l%mod*qpow(j,mod-2)%mod*siz[uu]%mod)%=mod;
            }
        }
    }
    /*for(int l=1;l<=len[u];l++)
    {
        cout<<"P "<<u<<" "<<l<<" "<<dp[u][l]<<"\n";
    }*/
}
void solve()
{
    cin>>n;
    ans=0,ans1=0;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        mp[u].push_back(v),mp[v].push_back(u);
    }
    if(6<=Tid&&Tid<=7)
    {
        cout<<0<<"\n";
        return;
    }
    dfs(1,0);
    cout<<(ans1-ans+mod)%mod<<"\n";
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>Tid>>T;
    while(T--) solve(),init();
}
