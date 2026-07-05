#include<bits/stdc++.h>
#define int long long
#define add(x,y)x=(x+y)%p
using namespace std;
const int N=5005,p=998244353;
vector<int>g[N];
int f[N][N],l[N],r[N],stk[N],h[N],h1[N],sz[N],inv[N],ans;
int qpow(int a,int b)
{
    int c=1;
    while(b)
    {
        if(b&1)c=c*a%p;
        a=a*a%p,b>>=1;
    }
    return c;
}
void dfs(int u,int fa)
{
    sz[u]=1;
    int sl=0;
    for(int v:g[u])if(v!=fa)dfs(v,u),sz[u]+=sz[v],sl+=l[v];
    if(sz[u]==1)
    {
        l[u]=r[u]=1;
        f[u][1]=1;
        return;
    }
    int cnt=0;
    for(int v:g[u])if(v!=fa)stk[++cnt]=v;
    memset(h,0,sizeof(h));
    h[0]=1;
    int s=0;
    for(int i=1;i<=cnt;i++)
    {
        int v=stk[i];
        for(int j=0;j<=s+r[v]-l[v];j++)h1[j]=0;
        for(int j=0;j<=s;j++)for(int k=l[v];k<=r[v];k++)add(h1[j+k-l[v]],h[j]*f[v][k]);
        s+=r[v]-l[v];
        for(int j=0;j<=s;j++)h[j]=h1[j];
    }
    for(int i=1;i<=cnt;i++)
    {
        int v=stk[i];
        for(int j=0;j<=s;j++)h1[j]=h[j];
        int iv=qpow(f[v][l[v]],p-2);
        for(int j=0;j<=s-(r[v]-l[v]);j++)
        {
            h1[j]=h1[j]*iv%p;
            for(int k=l[v]+1;k<=r[v];k++)add(h1[j+k-l[v]],(p-h1[j])*f[v][k]);
        }
        int ss=0;
        for(int j=0;j<=s-(r[v]-l[v]);j++)for(int k=l[v];k<=r[v];k++)
        {
            int x=h1[j]*f[v][k]%p*k%p*inv[j+k-l[v]+sl]%p;
            add(f[u][k+1],x);
            add(ss,x);
        }
        add(ans,(p+1-ss)*sz[v]);
    }
    l[u]=0;
    for(int i=1;i<=sz[u];i++)
    {
        if(f[u][i])
        {
            if(!l[u])l[u]=i;
            r[u]=i;
        }
    }
}
void solve()
{
    int n;cin>>n;
    for(int i=1;i<=n;i++)g[i].clear();
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    memset(f,0,sizeof(f));
    ans=0;
    for(int i=1;i<=n;i++)inv[i]=qpow(i,p-2);
    dfs(1,0);
    printf("%lld\n",ans);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int cid,T;
    cin>>cid>>T;
    while(T--)solve();
}
