#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
constexpr int maxn = 5000 + 10;
constexpr int mod = 998244353;
i64 qp(i64 a, i64 b)
{
    i64 c = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1) c = c * a % mod;
    return c;
}
i64 inv[maxn];
i64 f[maxn][maxn], g[maxn], h[maxn];
vector<int> e[maxn];
int siz[maxn], mx[maxn];
i64 ans;
void add(i64 &x, i64 y)
{
    x += y;
    if (x >= mod) x -= mod;
}
void dfs(int u, int fa)
{
    siz[u] = 1;
    for (int v : e[u])
    {
        if (v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
    if (siz[u] == 1)
    {
        mx[u] = 1;
        f[u][1] = 1;
        return;
    }
    memset(g, 0, sizeof(g));
    g[0] = 1;
    int m = 0;
    for (int v : e[u])
    {
        if (v == fa) continue;
        mx[u] = max(mx[u], mx[v]);
        memcpy(h, g, sizeof(g));
        memset(g, 0, sizeof(g));
        for (int i=0;i<=m;++i)
            for (int j=1;j<=mx[v];++j)
                g[i + j] = (g[i + j] + h[i] * f[v][j]) % mod;
        m += mx[v];
    }
    ++mx[u];
    for (int v : e[u])
    {
        if (v == fa) continue;
        memset(h, 0, sizeof(h));
        i64 vv = qp(f[v][mx[v]], mod - 2);
        for (int i=m;i>=mx[v];--i)
        {
            i64 x = g[i];
            for (int j=1;j<mx[v];++j)
            {
                x = (x - h[i - j] * f[v][j] % mod + mod) % mod;
            }
            h[i - mx[v]] = x * vv % mod;
        }
        i64 y = 0;
        for (int i=0;i<=m-mx[v];++i)
            for (int j=1;j<=mx[v];++j)
            {
                i64 x = j * inv[i + j] % mod * h[i] % mod * f[v][j] % mod;
                add(f[u][j + 1], x);
                y += x;
            }
        ans = (ans + y % mod * (siz[u] - 1 - siz[v])) % mod;
    }
    while (mx[u] && !f[u][mx[u]]) --mx[u];
}
void solve()
{
    int n;
    cin >> n;
    for (int i=1;i<=n;++i) e[i].clear();
    for (int i=1;i<n;++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    ans = 0;
    memset(mx, 0, sizeof(mx));
    memset(f, 0, sizeof(f));
    dfs(1, 0);
    cout << ans << '\n';
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    for (int i=0;i<maxn;++i) inv[i] = qp(i, mod - 2);
    int c, t;
    cin >> c >> t;
    while (t--) solve();
    return 0;
}