// GZ-030 幸进尧 云城中学
#include <bits/stdc++.h>
using namespace std;

namespace IO
{
    constexpr int S = 1 << 20;
    char b1[S], *p1, *p2;
    #define G (p1 == p2 && (p2 = (p1 = b1) + fread(b1, 1, S, stdin), p1 == p2) ? EOF : *p1 ++)

    int R()
    {
        int x = 0, c = G;
        while (!isdigit(c)) c = G;
        while (isdigit(c)) x = x * 10 + (c & 15), c = G;
        return x;
    }
}
using IO::R;

constexpr int N = 5005, MOD = 998244353;

int n;
vector <int> gra[N];
int siz[N];
int f[N][N], g[N], h[N], inv[N];
int lowf[N], lowg, lowh;
int res;

void add(int &a, int b)
{
    a += b, a >= MOD ? a -= MOD : 0;
}

int qpow(int a, int b = MOD - 2)
{
    int c = 1;
    while (b)
    {
        if (b & 1) c = 1ll * a * c % MOD;
        a = 1ll * a * a % MOD, b >>= 1;
    }
    return c;
}

void dfs(int u, int fa)
{
    siz[u] = 0;
    memset(f[u], 0, sizeof(f[u])), lowf[u] = n + 1;
    if (u > 1 && gra[u].size() == 1)
    {
        siz[u] = f[u][1] = lowf[u] = 1;
        return;
    }
    for (int v : gra[u])
        if (v != fa) dfs(v, u);
    memset(g, 0, sizeof(g)), g[0] = 1, lowg = 0;
    for (int v : gra[u])
    {
        if (v == fa) continue;
        memset(h, 0, (siz[u] + siz[v] + 1) << 2);
        for (int i = siz[u]; i >= lowg; i --)
            for (int j = siz[v]; j >= lowf[v]; j --)
                add(h[i + j], 1ll * g[i] * f[v][j] % MOD);
        siz[u] += siz[v], memcpy(g, h, (siz[u] + 1) << 2), lowg += lowf[v];
    }
    for (int v : gra[u])
    {
        if (v == fa) continue;
        int fir = qpow(f[v][lowf[v]]), cur = 0;
        lowh = lowg - lowf[v];
        for (int i = 0; i < lowh; i ++) h[i] = 0;
        for (int i = lowh; i <= siz[u] - siz[v]; i ++)
        {
            h[i] = g[i + lowf[v]];
            for (int j = lowf[v] + 1; j <= siz[v] && i + lowf[v] - j >= lowh; j ++)
                add(h[i], MOD - 1ll * f[v][j] * h[i + lowf[v] - j] % MOD);
            h[i] = 1ll * h[i] * fir % MOD;
            lowf[u] = min(lowf[u], lowf[v] + 1);
            for (int j = lowf[v]; j <= siz[v]; j ++)
            {
                int val = 1ll * j * inv[i + j] % MOD * h[i] % MOD * f[v][j] % MOD;
                add(f[u][j + 1], val), add(cur, val);
            }
        }
        add(res, 1ll * (1 + MOD - cur) * siz[v] % MOD);
    }
    ++siz[u];
}

void solve()
{
    n = R();
    for (int i = 1; i < n; i ++)
    {
        int a = R(), b = R();
        gra[a].push_back(b);
        gra[b].push_back(a);
    }

    res = 0;
    dfs(1, 0);
    printf("%d\n", res);

    res = 0;
    for (int i = 1; i <= n; i ++)
        vector <int> ().swap(gra[i]);
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    inv[1] = 1;
    for (int i = 2; i < N; i ++)
        inv[i] = 1ll * inv[MOD % i] * (MOD - MOD / i) % MOD;

    int c = R(), t = R();
    while (t --) solve();

    return 0;
}