#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t;
int n;
int inv[5010];
vector<int> g[5010];
int d[5010],siz[5010];
ll ss[5010],dp[5010][5010];
ll s[5010],zy[5010];
bool b[5010];
const ll mod=998244353;
inline ll add(ll x,ll y){if(x+y>=mod) return x+y-mod;return x+y;}
inline ll red(ll x,ll y){if(x-y<0) return x-y+mod;return x-y;}
inline ll qpow(ll x,ll y){ll sum=1;while(y){if(y&1) sum*=x,sum%=mod;x*=x,x%=mod,y>>=1;}return sum;}
inline void dfs(int k)
{
    b[k]=1;
    d[k]=1,siz[k]=1;
    for(register int i=0;i<g[k].size();i++)
    {
        int x=g[k][i];
        if(b[x]) continue;
        dfs(x),d[k]=max(d[k],d[x]+1),siz[k]+=siz[x];
    }
    if(siz[k]==1) dp[k][1]=1;
    for(register int i=0;i<g[k].size();i++)
    {
        int x=g[k][i];
        if(b[x]) continue;
        s[0]=1;
        int sss=0;
        for(register int p=0;p<g[k].size();p++)
        {
            int y=g[k][p];
            if(b[y]||y==x) continue;
            for(register int j=0;j<=sss;j++)
                for(register int o=1;o<=d[y];o++)
                    zy[j+o]=add(zy[j+o],s[j]*dp[y][o]%mod);
            sss+=d[y];
            for(register int j=0;j<=sss;j++) s[j]=zy[j],zy[j]=0;
        }
        ll sum=0;
        for(register int j=1;j<=d[x];j++)
            for(register int o=0;o<=sss;o++)
            {
                ll ssum=1ll*j*inv[j+o]%mod*s[o]%mod*dp[x][j]%mod;
                sum=add(sum,ssum),dp[k][j+1]=add(dp[k][j+1],ssum);
            }
        ss[x]=red(1,sum);
        for(register int j=0;j<=sss;j++) s[j]=0;
    }
    b[k]=0;
}
inline void dfs1(int k)
{
    b[k]=1;
    for(register int i=0;i<g[k].size();i++)
    {
        int x=g[k][i];
        if(b[x]) continue;
        ss[x]=add(ss[x],ss[k]),dfs1(x);
    }
    b[k]=0;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--)
    {
        scanf("%d",&n);
        inv[1]=1;
        for(register ll i=2;i<=n;i++) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
        for(register int i=1;i<=n-1;i++)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            g[u].push_back(v),g[v].push_back(u);
        }
        dfs(1);
        ss[1]=0,dfs1(1);
        ll ans=0;
        for(register int i=1;i<=n;i++) ans=add(ans,ss[i]);
        printf("%lld\n",ans);
        for(register int i=1;i<=n;i++)
            for(register int j=0;j<=n;j++)
                dp[i][j]=0;
        for(register int i=1;i<=n;i++) b[i]=0,ss[i]=0,d[i]=0,siz[i]=0,g[i].clear();
        for(register int i=0;i<=n;i++) s[i]=0,zy[i]=0;
    }
    return 0;
}