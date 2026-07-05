#include<iostream>
#include<cstring>
using namespace std;
const int mod = 998244353;
int qpow(int x,int y)
{
    int res = 1;
    while(y)
    {
        if(y&1) res = 1ll*res*x % mod;
        x = 1ll*x*x % mod;
        y >>= 1;
    }
    return res;
}
int inv[5005],cnt,head[5005],nxt[10001],to[10001];
void add(int x,int y)
{
    to[++cnt] = y;
    nxt[cnt] = head[x];
    head[x] = cnt;
}
int maxl[5005],l[5005][5005],tmp[10005],oldtmp[10005];
int p[5005];
void dfs(int x,int fa)
{
    bool isleaf = 1;
    for(int i = head[x];i;i = nxt[i])
    {
        if(to[i] == fa) continue;
        isleaf = 0; dfs(to[i],x);
        maxl[x] = max(maxl[x],maxl[to[i]]+1);
    }
    if(isleaf)
    {
        maxl[x] = l[x][1] = 1;
        return;
    }
    else
    {
        int curmax = 0;
        for(int i = head[x];i;i = nxt[i])
        {
            if(to[i] == fa) continue;
            memset(tmp,0,sizeof(tmp)); tmp[0] = 1; curmax = 0;
            for(int r = head[x];r;r = nxt[r])
            {
                if(to[r] == fa || r == i) continue;
                for(int j = 0;j <= curmax;j++)
                {
                    oldtmp[j] = tmp[j];
                    tmp[j] = 0;
                }
                for(int j = 0;j <= curmax;j++)
                    for(int k = 1;k <= maxl[to[r]];k++)
                        tmp[j+k] = (tmp[j+k]+1ll*oldtmp[j]*l[to[r]][k]%mod)%mod;
                curmax += maxl[to[r]];
            }
            for(int j = 0;j <= curmax;j++)
                for(int k = 1;k <= maxl[to[i]];k++)
                {
                    l[x][k+1] = (l[x][k+1]+1ll*l[to[i]][k]*tmp[j]%mod*k%mod*inv[j+k]%mod)%mod;
                    p[to[i]] = (p[to[i]]+1ll*l[to[i]][k]*tmp[j]%mod*k%mod*inv[j+k]%mod)%mod;
                }
        }
    }
}
int ans;
void getans(int x,int fa,int res)
{
    ans = (ans+res)%mod;
    for(int i = head[x];i;i = nxt[i])
    {
        if(to[i] == fa) continue;
        getans(to[i],x,(res+(1-p[to[i]])+mod)%mod);
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int C,T,n = 0; scanf("%d%d",&C,&T);
    for(int i = 1;i <= 5000;i++) inv[i] = qpow(i,mod-2);
    while(T--)
    {
        cnt = 0; memset(head,0,sizeof(head));
        memset(p,0,sizeof(p));
        for(int i = 1;i <= n;i++)
            for(int j = 0;j <= maxl[i];j++)
                l[i][j] = 0;
        memset(maxl,0,sizeof(maxl));
        int xxx,yyy; scanf("%d",&n);
        for(int i = 1;i < n;i++)
        {
            scanf("%d%d",&xxx,&yyy);
            add(xxx,yyy); add(yyy,xxx);
        }
        dfs(1,0);
        ans = 0; getans(1,0,0);
        printf("%d\n",ans);
    }
    return 0;
}
