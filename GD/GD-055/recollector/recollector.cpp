#include<bits/stdc++.h>
#define add(x,y) x=(x+(y)>=mod)?x+(y)-mod:x+(y)
using namespace std;
using ll=long long;
const int maxn=5005;
const ll mod=998244353;
ll f[maxn][maxn];
ll inv[maxn];
int n;
struct Edge
{
    int v,pre;
}e[maxn<<1];
int last[maxn],G;
void add1(int u,int v)
{
    e[++G]={v,last[u]};
    last[u]=G;
}
ll siz[maxn];
ll mdep[maxn],dep[maxn];
ll xx[maxn];
ll g[maxn][maxn],g1[maxn][maxn];
ll l[maxn],r[maxn],L[maxn],R[maxn];
ll ans;
ll h[maxn];
void dfs(int u,int fa)
{
    siz[u]=1;
    mdep[u]=1;
    xx[u]=1e9;
    ll cnt=0;
    ll son[maxn];
    for(int i=last[u];i;i=e[i].pre)
    {
        int v=e[i].v;
        if(v==fa)continue;
        dfs(v,u);
        siz[u]+=siz[v];
        son[++cnt]=v;
        xx[u]=min(xx[u],xx[v]+1);
        mdep[u]=max(mdep[u],mdep[v]+1);
    }
    g[0][0]=1;
    for(int i=1;i<cnt;i++)
    {
        l[i]=l[i-1]+xx[son[i]];
        r[i]=r[i-1]+mdep[son[i]];
        for(int k=l[i];k<=r[i];k++)g[i][k]=0;
        for(int k=l[i-1];k<=r[i-1];k++)
        {
            for(int j=xx[son[i]];j<=mdep[son[i]];j++)add(g[i][k+j],g[i-1][k]*f[son[i]][j]%mod);
        }
        
    }
    g1[cnt+1][0]=1;
    L[cnt+1]=0,R[cnt+1]=0;
    for(int i=cnt;i>1;i--)
    {
        L[i]=L[i+1]+xx[son[i]];
        R[i]=R[i+1]+mdep[son[i]];
        for(int k=L[i];k<=R[i];k++)g1[i][k]=0;
        for(int k=L[i+1];k<=R[i+1];k++)
        {
            for(int j=xx[son[i]];j<=mdep[son[i]];j++)add(g1[i][k+j],g1[i+1][k]*f[son[i]][j]%mod);
        }
    }
    for(int i=1;i<=cnt;i++)
    {
        int B=l[i-1]+L[i+1],C=r[i-1]+R[i+1];
        for(int j=B;j<=C;j++)h[j]=0;
        for(int j=l[i-1];j<=r[i-1];j++)
        {
            for(int k=L[i+1];k<=R[i+1];k++)add(h[j+k],g[i-1][j]*g1[i+1][k]%mod);
        }
        for(int j=B;j<=C;j++)
        {
            for(int k=xx[son[i]];k<=mdep[son[i]];k++)
            {
                add(ans,h[j]*inv[j+k]%mod*f[son[i]][k]%mod*j%mod*siz[son[i]]%mod);
                add(f[u][k+1],h[j]*inv[j+k]%mod*k%mod*f[son[i]][k]%mod);
            }
        }
    }
    if(cnt==0)f[u][1]=1,xx[u]=1;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollectot.out","w",stdout);
    int c,t;
    cin>>c>>t;
    inv[1]=1;
    for(int i=2;i<=5000;i++)inv[i]=inv[mod%i]*(mod-mod/i)%mod;
    while(t--)
    {
        scanf("%d",&n);
        G=0;
        ans=0;
        for(int i=1;i<=n;i++)
        {
            last[i]=0,siz[i]=0,mdep[i]=0;
            xx[i]=0;
        }
        memset(f,0,sizeof(f));
        for(int i=1;i<n;i++)
        {
            int u,v;
            scanf("%d%d",&u,&v);
            add1(u,v);
            add1(v,u);
        }
        dfs(1,0);
        cout<<ans<<"\n";
    }
    return 0;
}
/*
7
1 2
1 3
2 4
2 5
2 6
3 7
*/
