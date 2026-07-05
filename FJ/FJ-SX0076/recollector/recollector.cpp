#include <bits/stdc++.h>
using namespace std;
const int N = 5005, mod = 998244353;
typedef long long LL;
int n;
LL f[N][N], g[N], h[N], inv[N];
vector<int> G[N];
LL res;
LL quick_power(LL a, LL b)
{
    LL res = 1;
    while (b)
    {
        if (b & 1)res = 1LL * res * a % mod;
        a = 1LL * a * a % mod;
        b >>= 1;
    }
    return res;
}
void dfs(int u, int father)
{
    for (int v : G[u])
    {
        if (v == father)continue;
        dfs(v, u);
    }
    for (int v : G[u])
    {
        if (v == father)continue;
        for (int i = 1; i <= n; i ++)g[i] = 0;
        g[0] = 1;
        for (int w : G[u])
        {
            if (w == father || w == v)continue;
            for (int i = n; ~i; i --)
            {
                for (int j = n - i - 1; ~j; j --)g[i + j] = 1LL * g[i] * f[w][j] % mod;
            }
        }
        for (int i = 2; i <= n; i ++)
        {
            for (int j = 0; i + j <= n; j ++)
            {
                LL tp = 1LL * (i - 1) * inv[i + j - 1] % mod * f[v][i - 1] % mod * g[j] % mod;
                f[u][i] = (f[u][i] + tp) % mod;
                h[v] = (h[v] + tp) % mod;
            }
        }
    }
    if (G[u].size() == 1)f[u][1] = 1;
}
void dfs2(int u, int father, int cur)
{
    res = (res + cur) % mod;
    for (int v : G[u])
    {
        if (v == father)continue;
        dfs2(v, u, (cur + ((mod + 1 - h[v]) % mod) % mod));
    }
}
void work()
{
    res = 0;
    scanf("%d", &n);
    memset(f, 0, sizeof f);
    memset(h, 0, sizeof h);
    for (int i = 1, a, b; i < n; i ++)
    {
        scanf("%d%d", &a, &b);
        G[a].push_back(b);
        G[b].push_back(a);
    }
    dfs(1, 0);
    dfs2(1, 0, 0);
    printf("%lld\n", res);
    for (int i = 1; i <= n; i ++)G[i].clear();
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for (int i = 1; i < N; i ++)inv[i] = quick_power(i, mod - 2);
    int c, T;
    scanf("%d%d", &c, &T);
    while (T --)work();
    return 0;
}
