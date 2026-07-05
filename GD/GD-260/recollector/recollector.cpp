#include<bits/stdc++.h>
#define int long long
#define cnit const int&
using namespace std;
const int N=5e3+5,mod=998244353,inf=(int)4e18+5;
int QuickPow(cnit n,int k=mod-2)
{
    int res=1,base=n;
    for(;k;k>>=1,base=1ll*base*base%mod)
        if(k&1)res=1ll*res*base%mod;
    return res;
}
vector<int>e[N];
void build(cnit u,cnit v){e[u].emplace_back(v);}
int f[N][N],g[N][N],minn[N],maxn[N],chs[N],siz[N],arr[N],inv[N];
void solve(cnit u,cnit fa)
{
    siz[u]=1;
    for(int v:e[u])
        if(v!=fa)solve(v,u),siz[u]+=siz[v];
    int tot=0;
    for(int v:e[u])
        if(v!=fa)arr[++tot]=v;
    if(!tot){f[u][1]=minn[u]=maxn[u]=1;return;}
    maxn[u]=0,minn[u]=inf;
    for(int i=1;i<=tot;i++)
    {
        g[0][0]=1;
        int maxx=0,lst=0;
        for(int j=1;j<=tot;j++)
        {
            if(j==i)continue;
            maxx+=maxn[arr[j]];
            for(int k=0;k<=maxx;k++)
            for(int l=minn[arr[j]];l<=maxn[arr[j]];l++)
                if(k>=l)g[j][k]=(g[j][k]+1ll*g[lst][k-l]*f[arr[j]][l]%mod)%mod;
            lst=j;
        }
        for(int j=0;j<=maxx;j++)
        for(int k=minn[arr[i]];k<=maxn[arr[i]];k++)
        {
            int tmp=1ll*g[lst][j]*f[arr[i]][k]%mod*QuickPow((j*inv[k]%mod+1)%mod)%mod;
            chs[arr[i]]=(chs[arr[i]]+tmp)%mod,f[u][k+1]=(f[u][k+1]+tmp)%mod;
        }
        maxn[u]=max(maxn[u],maxn[arr[i]]+1),minn[u]=min(minn[u],minn[arr[i]]+1);
        maxx=0;
        for(int j=1;j<=tot;j++)
        {
            if(j==i)continue;
            maxx+=maxn[arr[j]];
            for(int k=0;k<=maxx;k++)g[j][k]=0;
        }
    }
}
void work()
{
    int n;
    cin>>n;
    for(int i=1,u,v;i<n;i++)cin>>u>>v,build(u,v),build(v,u);
    solve(1,0);
    int ans=0;
    for(int i=2;i<=n;i++)ans=(ans+1ll*(1-chs[i]+mod)%mod*siz[i]%mod)%mod;
    cout<<ans<<'\n';
    for(int i=1;i<=n;i++)
    {
        chs[i]=0,e[i].clear();
        for(int j=1;j<=n;j++)f[i][j]=0;
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for(int i=1;i<N;i++)inv[i]=QuickPow(i);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,_;
    cin>>c>>_;
    for(;_;_--)work();
    return 0;
}