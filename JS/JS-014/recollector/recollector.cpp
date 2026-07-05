#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define fir first
#define sec second
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;
int quickpow(int x,int p)
{
    int ans=1;
    while(p)
    {
        if(p&1)(ans*=x)%=mod;
        (x*=x)%=mod;
        p>>=1;
    }
    return ans;
}
int inv(int x){return quickpow(x,mod-2);}
int iv[5010],dp[5010][5010],f[5010][5010],tmp[5010],ans,sz[5010];
int ivf[5010],pos[5010];
//int pre[5010][5010],suf[5010][5010];

int n;
vector<int>g[5010];
bool cmp(int x,int y){return sz[x]<sz[y];}
void dfs(int u,int fa)
{
    sz[u]=1;
    f[u][0]=1;
    int m=0;
//    vector<int>t;
    for(auto v:g[u])if(v^fa)
    {
        dfs(v,u);
        for(int i=0;i<=sz[u]+sz[v];i++)tmp[i]=0;
        for(int i=0;i<=sz[u];i++)for(int j=1;j<=sz[v];j++)(tmp[i+j]+=f[u][i]*dp[v][j])%=mod;
        for(int i=0;i<=sz[u]+sz[v];i++)f[u][i]=tmp[i];
        sz[u]+=sz[v];
        m++;
//        t.pb(v);
    }
    if(!m)
    {
        dp[u][1]=ivf[u]=pos[u]=1;
        return;
    }
//    for(int i=1;i<=sz[u];i++)cout<<"f["<<u<<"]["<<i<<"]="<<f[u][i]<<'\n';
    for(auto v:g[u])if(v^fa)
    {
//        cout<<"(pos["<<v<<"]="<<pos[v]<<endl;
        for(int i=0;i<=sz[u]-sz[v];i++)tmp[i]=0;
        for(int i=0;i<=sz[u]-sz[v];i++)
        {
            int tf=f[u][i+pos[v]];
            if(!tf)continue;
//            cout<<"..."<<i<<" "<<tf<<endl;
            for(int j=pos[v]+1;j<=min(i+pos[v],sz[v]);j++)(tf+=mod-tmp[i+pos[v]-j]*dp[v][j]%mod)%=mod;
            tmp[i]=tf*ivf[v]%mod;
        }
//        cout<<"...v="<<v<<endl;
//        for(int i=0;i<=sz[u]-sz[v];i++)cout<<tmp[i]<<" ";
//        cout<<endl;
        for(int i=0;i<=sz[u]-sz[v];i++)if(tmp[i])for(int j=1;j<=sz[v];j++)if(dp[v][j])
        {
            int p=tmp[i]*dp[v][j]%mod*j%mod*iv[i+j]%mod;
//            cout<<"   ..."<<i<<" "<<j<<" "<<tmp[i]<<" "<<dp[v][j]<<"     "<<p<<" "<<sz[u]-sz[v]-1<<endl;
            (dp[u][j+1]+=p)%=mod;
            (ans+=p*(sz[u]-sz[v]-1))%=mod;
        }
    }
//    for(int i=1;i<=sz[u];i++)cout<<"dp["<<u<<"]["<<i<<"]="<<dp[u][i]<<endl;
    pos[u]=1;
    while(!dp[u][pos[u]])pos[u]++;
    ivf[u]=inv(dp[u][pos[u]]);
}
void solve()
{
    memset(dp,0,sizeof(dp));
    memset(f,0,sizeof(f));
    ans=0;
    cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    for(int i=1;i<=n;i++)iv[i]=inv(i);
    dfs(1,0);
    cout<<ans<<'\n';
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int tid,t;
    cin>>tid>>t;
    while(t--)solve();
    return 0;
}
