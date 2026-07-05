#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5000 + 12;
const int mod = 998244353;
int n,ht[MAXN],hson[MAXN];
vector<int> E[MAXN];
int sum[MAXN],f[MAXN][MAXN],p[MAXN];
void dfs1(int u,int fa)
{
    ht[u] = 1;
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==fa) continue ;
        dfs1(v,u);
        if (ht[v]+1>ht[u]) hson[u] = v,ht[u] = ht[v] + 1;
    }
}
int cur[MAXN],temp[MAXN];
long long rev[MAXN];
inline long long pw(long long x,int k)
{
    long long res = 1;
    while (k)
    {
        if (k&1) res = res*x%mod;
        x = x*x%mod;
        k >>= 1;
    }
    return res;
}
void dfs2(int u,int fa)
{
    sum[u] = 1;
    if (hson[u]==0)
    {
        f[u][1] = 1;
        return ;
    }
    for (int i=0;i<E[u].size();i++)
    {
        int v = E[u][i];
        if (v==fa) continue ;
        dfs2(v,u);
        sum[u] += sum[v];
    }
    memset(cur,0,sizeof(cur));
    cur[0] = 1;
    int cs = 0;
    for (int t=0;t<E[u].size();t++)
    {
        int v = E[u][t];
        if (v==fa||v==hson[u]) continue ;
        //if (u==2) cerr << t << ' '; 
        memset(temp,0,sizeof(temp));
        for (int i=0;i<=cs;i++)
            for (int j=0;j<=ht[v];j++)
                temp[i+j] = (temp[i+j] + 1ll*cur[i]*f[v][j])%mod;
        cs += ht[v];
        for (int i=0;i<=cs;i++) cur[i] = temp[i];
    }
    //if (u==2) cerr << cur[2];
    int h = hson[u];
    p[h] = 0;
    memset(temp,0,sizeof(temp));
    for (int i=0;i<=ht[h];i++)
        for (int j=0;j<=cs;j++) 
            p[h] = (p[h] + 1ll*cur[j]*f[h][i]%mod*i%mod*rev[i+j])%mod,
            f[u][i+1] = (f[u][i+1] + 1ll*cur[j]*f[h][i]%mod*i%mod*rev[i+j])%mod,
                temp[i+j] = (temp[i+j] + 1ll*cur[j]*f[h][i])%mod;
    cs += ht[h];
    for (int i=0;i<=cs;i++) cur[i] = temp[i];
    for (int t=0;t<E[u].size();t++)
    {
        int v = E[u][t];
        if (v==h||v==fa) continue ;
        int b = 0;
        while (f[v][b]==0) b++;
        long long r = pw(f[v][b],mod-2);
        memset(temp,0,sizeof(temp));
        for (int i=0,j=b;i<=cs-ht[v];i++,j++)
        {
            long long sum = cur[j];
            for (int k=b+1;k<=ht[v];k++)
                if (j-k>=0) sum = (sum - 1ll*temp[j-k]*f[v][k]%mod + mod)%mod;
            sum = sum*r%mod;
            temp[i] = sum;
        }
        for (int i=0;i<=ht[v];i++)
            for (int j=0;j<=cs-ht[v];j++)
                p[v] = (p[v] + 1ll*f[v][i]*temp[j]%mod*i%mod*rev[i+j])%mod,
                f[u][i+1] = (f[u][i+1] + 1ll*f[v][i]*temp[j]%mod*i%mod*rev[i+j])%mod;
    }
}
void work()
{
    memset(ht,0,sizeof(ht)),memset(hson,0,sizeof(hson));
    memset(sum,0,sizeof(sum)),memset(f,0,sizeof(f)),memset(p,0,sizeof(p));
    scanf("%d",&n);
    for (int i=1;i<=n;i++) E[i].clear();
    for (int i=1;i<n;i++)
    {
        int u,v;
        scanf("%d%d",&u,&v);
        E[u].push_back(v),E[v].push_back(u);
    }
    dfs1(1,0);
    dfs2(1,0);
    long long ans = 0;
    for (int i=2;i<=n;i++)
        ans = (ans + 1ll*(1-p[i])*sum[i]%mod + mod)%mod;
    printf("%lld\n",ans);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    rev[1] = 1;
    for (int i=2;i<MAXN;i++) rev[i] = (mod-mod/i)*rev[mod%i]%mod;
    int c,t;
    scanf("%d%d",&c,&t);
    while (t--) work();
    return 0;
}