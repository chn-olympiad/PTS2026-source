#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
#define ll long long
using namespace std;
const int N = 5005,mod = 998244353;
int hd[N],siz[N],cnt,n;
ll inv[N],f[N][N],g[N],h[N],ans;
struct node{int to,nex;}e[N<<1];
inline void add(int u,int v)
{e[++cnt] = {v,hd[u]};hd[u] = cnt;}
inline ll qp(ll x,ll y = mod-2)
{ll s = 1;for(;y;y >>= 1,x = x*x%mod)if(y&1)s = s*x%mod;return s;}
void dfs(int u,int fa)
{
    siz[u] = 1;int tsiz = 1;bool flag = 0;
    for(int i = hd[u],v;i;i = e[i].nex)if((v = e[i].to) != fa)
        dfs(v,u),flag = 1,siz[u] += siz[v];
    if(fa)(ans += siz[u]) %= mod;
    for(int i = 0;i <= n;i++)f[u][i] = 0,g[i] = !i;
    if(!flag){f[u][1] = 1;return ;}
    for(int i = hd[u],v;i;i = e[i].nex)if((v = e[i].to) != fa)
    {
        for(int j = tsiz;~j;j--)
        {
            ll s = g[j];g[j] = 0;
            if(!s)continue;
            for(int k = 0;k <= siz[v];k++)
				if(f[v][k])(g[j+k] += s*f[v][k]) %= mod;
        }
        tsiz += siz[v];
    }
    for(int i = hd[u],v;i;i = e[i].nex)if((v = e[i].to) != fa)
    {
        int b = 1;while(!f[v][b])b++;
        ll iv = qp(f[v][b]);
        for(int j = 0;j <= siz[u];j++)h[j] = g[j];
        for(int j = 0;j <= siz[u]-siz[v];j++)
        {
            ll s = h[j+b]*iv%mod;
            if(s)for(int k = 0;k <= siz[v];k++)
                if(f[v][k])(h[j+k] -= s*f[v][k]) %= mod;
            h[j] = s;
        }
        for(int j = 1;j <= siz[v];j++)if(f[v][j])
        {
            ll sum = 0;
            for(int k = 0;k <= siz[u]-siz[v];k++)
				if(h[k])(sum += inv[j+k]*h[k]) %= mod;
            ll res = j*sum%mod*f[v][j]%mod;
            (ans -= res*siz[v]) %= mod;
            (f[u][j+1] += res) %= mod;
        }
    }
}
char buf[1<<21],*p1,*p2;
inline int rd()
{
    char c;int f = 1;
    while(!isdigit(c = getchar()))if(c=='-')f = -1;
    int x = c^48;
    while(isdigit(c = getchar()))x = x*10+(c^48);
    return x*f;
}
inline char gc()
{char c;while((c = getchar()) <= ' ');return c;}
int main()
{
     freopen("recollector.in","r",stdin);
     freopen("recollector.out","w",stdout);
    for(int i = 1;i < N;i++)inv[i] = qp(i);
    for(int c = rd(),t = rd();t--;)
    {
        n = rd();ans = cnt = 0;
        for(int i = 1;i <= n;i++)hd[i] = 0;
        for(int i = 1;i < n;i++)
        {int u = rd(),v = rd();add(u,v);add(v,u);}
        dfs(1,0);
        printf("%lld\n",(ans+mod)%mod);
    }
    return 0;
}