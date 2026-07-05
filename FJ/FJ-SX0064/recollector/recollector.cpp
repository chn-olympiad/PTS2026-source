#include<bits/stdc++.h>
#define endl '\n'
#define N 5006
#define MOD 998244353
using namespace std;
inline void add(int &x,int y) {x+=y,x-=x>=MOD?MOD:0;}
int n,ans,sz[N],inv[N],f[N][N],g[N],tg[N];
vector<int> G[N];
int qpow(int x,int y=MOD-2)
{
    int ret=1;
    for(;y;y>>=1,x=1ll*x*x%MOD)if(y&1)ret=1ll*ret*x%MOD;
    return ret;
}
void dfs(int u,int fa)
{
    for(int i=0;i<=n;i++)f[u][i]=0;
    vector<int> son;
    for(int v:G[u])if(v!=fa)
        dfs(v,u),son.push_back(v);
    if(!son.size())return sz[u]=f[u][1]=1,(void)0;
    g[0]=sz[u]=1;
    for(int v:son)
    {
        for(int i=0;i<=sz[u];i++)if(g[i])
            for(int j=0;j<=sz[v];j++)if(f[v][j])
                add(tg[i+j],1ll*f[v][j]*g[i]%MOD);
        for(int i=0;i<=sz[u]+sz[v];i++)g[i]=tg[i],tg[i]=0;
        sz[u]+=sz[v];
    }
    for(int v:son)
    {
        int minn=0;
        while(!f[v][minn])minn++;
        int iv=qpow(f[v][minn]),up=sz[u]-sz[v]+minn;
        for(int i=minn;i<=up;i++)
        {
            int sum=0,dn=max(0,i-sz[v]);
            for(int j=i-minn-1;j>=dn;j--)
                if(tg[j]&&f[v][i-j])add(sum,1ll*tg[j]*f[v][i-j]%MOD);
            tg[i-minn]=1ll*(g[i]-sum+MOD)%MOD*iv%MOD;
        }
        for(int i=0;i<=sz[v];i++)if(f[v][i])
        {
            int coef=1ll*f[v][i]*i%MOD;
            for(int j=0;j<=sz[u]-sz[v];j++)if(tg[j])
            {
                int p=1ll*coef*tg[j]%MOD*inv[i+j]%MOD;
                add(f[u][i+1],p),add(ans,1ll*p*(sz[u]-sz[v]-1)%MOD);
            }
        }
        for(int i=0;i<=sz[u]-sz[v];i++)tg[i]=0;
    }
    for(int i=0;i<=sz[u];i++)g[i]=0;
}
void solve()
{
    scanf("%d",&n),ans=0;
    for(int i=1;i<=n;i++)G[i].clear();
    for(int i=1,u,v;i<n;i++)
        scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
    dfs(1,0),printf("%d\n",ans);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<N;i++)inv[i]=qpow(i);
    int _,T; scanf("%d%d",&_,&T);
    while(T--)solve();
    return 0;
}
