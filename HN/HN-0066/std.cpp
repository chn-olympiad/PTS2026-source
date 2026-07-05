#include<bits/stdc++.h>
#define maxn 25
#define mod 998244353
#define int long long
int c,T,n,head[maxn],cnt,size[maxn],f[maxn],dep[maxn],ans;
int fac[maxn],inv[maxn];
int tmp[maxn][maxn*maxn];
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
inline int qpow(int a,int x)
{
    int ret = 1;
    while(x)
    {
        if(x&1)(ret*=a)%=mod;
        x>>=1,(a*=a)%=mod;
    }
    return ret;
}
inline void dfs(int u,int fa)
{
    size[u] = f[u] = 1;int sum = 0,s = 0;
    for(int i = head[u],v;v = e[i].v,i;i = e[i].nxt)
        if(v!=fa)dfs(v,u),size[u]+=size[v],sum+=f[v];
    if(size[u] == 1)return;
    sum = qpow(sum,mod-2);
    for(int i = head[u],v;v = e[i].v,i;i = e[i].nxt)
        if(v!=fa)(f[u]+=f[v]*sum)%=mod;
    for(int i = head[u],v;v = e[i].v,i;i = e[i].nxt)
        if(v!=fa)(s+=f[v]*size[v])%=mod;
    ans+=size[u]-1+mod-s*sum%mod;
}
signed main()
{
    freopen("recollector3.in","r",stdin);
    c = read(),T = read();
    while(T--)
    {
        n = read(),ans = 0,fac[0] = 1;
        for(int i = 1,u,v;i<n;++i)
        {
            u = read(),v = read();
            e[++cnt] = {head[u],v},head[u] = cnt;
            e[++cnt] = {head[v],u},head[v] = cnt;
        }
        dfs(1,0);
        cnt = 0,memset(head+1,0,sizeof(int)*n);
        write(ans);
    }
    return 0;
}
