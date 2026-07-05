#include<bits/stdc++.h>
#define maxn 1505
#define mod 998244353
#define ll long long
int c,T,n,head[maxn],cnt,size[maxn],f[maxn][maxn],g[maxn*100][maxn],h[2][maxn],dep[maxn],ans;
int fac[maxn],inv[maxn];
int tmph[2][maxn];
struct edge{int nxt,v;}e[maxn<<1];
inline int read()
{
    int x = 0,f = 1;char ch = getchar();
    while(ch<'0'||ch>'9')f = ch == '-'?-f:f,ch = getchar();
    while(ch>='0'&&ch<='9')x = (x<<3)+(x<<1)+(ch^'0'),ch = getchar();
    return x*f;
}
inline void write(int x)
{
    if(x<0)putchar('-'),x = -x;
    static char sta[35];int top = 0;
    do sta[top++] = x%10,x/=10;while(x);
    while(top)putchar(sta[--top]^'0');
    putchar('\n');
}
inline int qpow(ll a,int x)
{
    ll ret = 1;
    while(x)
    {
        if(x&1)(ret*=a)%=mod;
        x>>=1,(a*=a)%=mod;
    }
    return ret;
}
inline void add(int&x,int y){x+=y;if(x>=mod)x-=mod;}
inline void dfs(int u,int fa)
{
    size[u] = 1,dep[u] = 1;
    for(int i = head[u],v;v = e[i].v,i;i = e[i].nxt)
        if(v!=fa)dfs(v,u);
    int sum1 = 0,sum2 = 0;
    g[0][1] = 1,h[0][0] = 1;
    for(int i = head[u],v;v = e[i].v,i;i = e[i].nxt)if(v!=fa)
    {
        for(int j = sum1;~j;--j)
        {
            for(int i = 1;i<=dep[v];++i)
                for(int k = 1;k<=dep[u];++k)
                {
                    add(g[i+j][k],1ll*f[v][i]*g[j][k]%mod*j%mod*inv[i+j]%mod);
                    add(g[i+j][i+1],1ll*f[v][i]*g[j][k]%mod*i%mod*inv[i+j]%mod);
                }
            memset(g[j],0,sizeof(int)*(dep[u]+1));
        }
        size[u]+=size[v],dep[u] = std::max(dep[u],dep[v]+1);
        for(int i = 1;i<=dep[v];++i)
            for(int j = 0;j<=sum1;++j)
            {
                add(tmph[0][i+j],1ll*f[v][i]*h[0][j]%mod);
                add(tmph[1][i+j],1ll*f[v][i]*(1ll*h[1][j]+1ll*i*size[v]%mod*h[0][j]%mod)%mod);
            }
        sum1+=dep[v];
        memcpy(h[0],tmph[0],sizeof(int)*(sum1+1));
        memset(tmph[0],0,sizeof(int)*(sum1+1));
        memcpy(h[1],tmph[1],sizeof(int)*(sum1+1));
        memset(tmph[1],0,sizeof(int)*(sum1+1));
        // printf("%d\n",u);
        // for(int i = 1;i<=sum1;++i)printf("%d ",h[0][i]);putchar('\n');
        // for(int i = 1;i<=sum1;++i)printf("%d ",h[1][i]);putchar('\n');
    }
    for(int i = 0;i<=sum1;++i)
        for(int j = 1;j<=dep[u];++j)
            (f[u][j]+=g[i][j])%=mod;
    (ans+=size[u]-1)%=mod;
    for(int i = 1;i<=sum1;++i)
        add(ans,(1ll*mod-1ll*h[1][i]*inv[i]%mod)%mod);
    for(int i = 1;i<=sum1;++i)
        memset(g[i],0,sizeof(int)*(dep[u]+1));
    memset(h[0],0,sizeof(int)*(sum1+1));
    memset(h[1],0,sizeof(int)*(sum1+1));
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c = read(),T = read();
    while(T--)
    {
        n = read(),ans = 0,fac[0] = 1;
        for(int i = 1;i<=n;++i)fac[i] = 1ll*fac[i-1]*i%mod;
        inv[n] = qpow(fac[n],mod-2);
        for(int i = n;i>=1;--i)inv[i-1] = 1ll*inv[i]*i%mod;
        for(int i = 1;i<=n;++i)inv[i] = 1ll*inv[i]*fac[i-1]%mod;
        //for(int i = 1;i<=n;++i)printf("%d ",fac[i]);putchar('\n');
        //for(int i = 1;i<=n;++i)printf("%d ",inv[i]);putchar('\n');
        for(int i = 1,u,v;i<n;++i)
        {
            u = read(),v = read();
            e[++cnt] = {head[u],v},head[u] = cnt;
            e[++cnt] = {head[v],u},head[v] = cnt;
        }
        dfs(1,0);
        cnt = 0,memset(head+1,0,sizeof(int)*n);
        // for(int i = 1,s;s = 0,i<=n;++i)
        // {
        //     for(int j = 0;j<=dep[i];++j)
        //         (s+=j*f[i][j])%=mod;
        //     printf("%d ",s);
        // }
        // putchar('\n');
        for(int i = 1;i<=n;++i)
            memset(f[i],0,sizeof(int)*(dep[i]+1));
        write(ans);
    }
    return 0;
}
