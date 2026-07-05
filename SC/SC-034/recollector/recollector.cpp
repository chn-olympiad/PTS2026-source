#include<bits/stdc++.h>
#define LL long long
using namespace std;

int tid;

const int N = 5009;

const LL mod = 998244353;

int n;

LL qp(LL a, LL b)
{
    LL r = 1;
    for (;b;b >>= 1, a = a * a % mod)
        (b & 1) ? r = r * a % mod : 0;
    return r;
}

LL f[N][N], ans, G[N], H[N], tmp[N];

int siz[N];

LL Inv[N];

vector < int > E[N];

void dfs(int u, int fa)
{
    siz[u] = 1;
    for (int v : E[u])
        if (v != fa)
            dfs(v, u), siz[u] += siz[v];
    for (int i = 0;i <= n;++ i)
        f[u][i] = 0;
    for (int i = 0;i <= n;++ i)
        G[i] = 0;
    int m = 0;
    G[0] = 1;
    for (int v : E[u])
        if (v != fa)
        {
            for (int i = 0;i <= m + siz[v];++ i)
                H[i] = 0;
            for (int i = 0;i <= m;++ i)
                for (int j = 1;j <= siz[v];++ j)
                    H[i + j] = (H[i + j] + G[i] % mod * f[v][j]) % mod; 
            for (int i = 0;i <= m + siz[v];++ i)
                G[i] = H[i];
            m += siz[v];
        }
    for (int v : E[u])
        if (v != fa)
        {
            int tlen = n;
            while (!f[v][tlen])
                -- tlen;
            for (int i = 0;i <= n;++ i)
                H[i] = G[i], tmp[i] = 0;
            LL val = qp(f[v][tlen], mod - 2);
            for (int i = m;i >= tlen;-- i)
                if (H[i])
                {
                    LL x = H[i] * val % mod;
                    tmp[i - tlen] = x;
                    for (int j = 0;j <= tlen;++ j)
                        H[i - (tlen - j)] = (H[i - (tlen - j)] - x * f[v][j]) % mod;
                }
            for (int i = 1;i <= siz[v];++ i)
                for (int j = 0;j <= m - siz[v];++ j)
                {
                    f[u][i + 1] = (f[u][i + 1] + i * f[v][i] % mod * tmp[j] % mod * Inv[i + j]) % mod;
                    ans = (ans + (m - siz[v]) * f[v][i] % mod * i % mod * tmp[j] % mod * Inv[i + j]) % mod;
                }
        }
    if ((int)E[u].size() - (fa > 0) == 0)
        f[u][1] = 1;
}

void solve()
{
    scanf("%d", &n);
    for (int i = 1;i <= n;++ i)
        E[i].clear();
    for (int i = 1;i <= n;++ i)
        Inv[i] = qp(i, mod - 2);
    for (int i = 1, u, v;i < n;++ i)
        scanf("%d%d", &u, &v), E[u].push_back(v), E[v].push_back(u);
    ans = 0;
    dfs(1, 0);
    printf("%lld\n", (ans % mod + mod) % mod);
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int T;
    scanf("%d%d", &tid, &T);
    while (T --)
        solve();

    return 0;
}