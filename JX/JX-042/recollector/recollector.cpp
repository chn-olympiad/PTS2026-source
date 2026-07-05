#include<bits/stdc++.h>
#define DEBUG
#ifdef DEBUG
#define perr(...) fprintf(stderr,__VA_ARGS__)
#else
#define perr(...) void(0)
#endif
using namespace std;
const int mn=5e3+5,mod=998244353;
int fpow(int x,int y)
{
    int res=1;
    while(y)
    {
        if(y&1)res=1LL*res*x%mod;
        x=1LL*x*x%mod;
        y>>=1;
    }
    return res;
}
int n;
int inv[mn];
int hd[mn],to[mn<<1],nxt[mn<<1],cnt=2;
void add(int x,int y)
{
    nxt[cnt]=hd[x];
    to[cnt]=y;
    hd[x]=cnt++;
}
int f[mn][mn];
int tf[mn],sz[mn],ans;
int ptf[mn];
void dfs(int x,int y)
{
    // perr("%d %d\n",x,y);
    sz[x]=1;
    bool isleaf=1;
    for(int i=hd[x];i;i=nxt[i])
    {
        int u=to[i];
        if(u==y)continue;
        dfs(u,x);
        isleaf=0;
    }
    if(isleaf)
    {
        f[x][1]=1;
        return;
    }
    memset(tf,0,sizeof(tf));
    tf[0]=1;
    for(int i=hd[x];i;i=nxt[i])
    {
        int u=to[i];
        if(u==y)continue;
        for(int j=sz[x];j>=0;j--)
        {
            for(int k=1;k<=sz[u];k++)
            {
                tf[j+k]=(tf[j+k]+1LL*tf[j]*f[u][k])%mod;
            }
            tf[j]=0;
        }
        sz[x]+=sz[u];
    }
    // perr("im%d\n",x);
    // for(int j=0;j<=n;j++)perr("%d ",tf[j]);
    // perr("\n");
    for(int i=0;i<=sz[x];i++)ptf[i]=tf[i];
    for(int i=hd[x];i;i=nxt[i])
    {
        int u=to[i];
        if(u==y)continue;
        int invt,invp;
        for(int j=0;j<=sz[u];j++)
        {
            if(f[u][j])
            {
                invp=j;
                invt=fpow(f[u][j],mod-2);
                break;
            }
        }
        for(int j=0;j<=sz[x];j++)
        {
            if(j>sz[x]-sz[u])
            {
                continue;
            }
            tf[j]=1LL*tf[j+invp]*invt%mod;
            for(int k=1;k<=sz[u];k++)
            {
                tf[j+k]=(tf[j+k]-1LL*tf[j]*f[u][k])%mod;
            }
        }
        sz[x]-=sz[u];
        for(int j=0;j<=sz[x];j++)
        {
            for(int k=1;k<=sz[u];k++)
            {
                int tmp=1LL*tf[j]*inv[k+j]%mod*f[u][k]%mod;
                f[x][k+1]=(f[x][k+1]+1LL*tmp*k)%mod;
                ans=(ans+1LL*tmp*j%mod*sz[u])%mod;
            }
        }
        sz[x]+=sz[u];
        for(int i=0;i<=sz[x];i++)tf[i]=ptf[i];
        // perr("%d %d %d\n",x,u,ans);
        // perr("im%d %d\n",x,u);
        // for(int j=0;j<=n;j++)perr("%d ",tf[j]);
        // perr("\n");
    }
    // printf("%d %d\n",x,ans);
    // ans=0;
}
void solve()
{
    scanf("%d",&n);
    for(int i=1;i<=n;i++)hd[i]=0;
    cnt=2;
    ans=0;
    for(int i=1;i<n;i++)
    {
        int x,y;
        scanf("%d %d",&x,&y);
        add(x,y);
        add(y,x);
    }
    memset(f,0,sizeof(f));
    dfs(1,0);
    printf("%d\n",(ans+mod)%mod);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++)inv[i]=fpow(i,mod-2);
    int T;
    scanf("%*d %d",&T);
    while(T--)
    {
        solve();
    }
}