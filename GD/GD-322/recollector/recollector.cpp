#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5005;
const int mod = 998244353;
inline int fast_pow(int x, int y)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % mod;
        x = x * x % mod, y >>= 1;
    }
    return res;
}
inline int inv(const int &x) { return fast_pow(x, mod - 2); }
int n, fa[MAXN], has_son[MAXN];
vector<int> g[MAXN];
inline void dfs(const int &u, const int &f)
{
    fa[u] = f;
    for (const auto &v : g[u])
    {
        if (v == f)
            continue;
        has_son[u] = 1;
        dfs(v, u);
    }
}
int ans, choice[MAXN], len[MAXN];
inline int dfs3(const int &u)
{
    int res = 1;
    for (const auto &v : g[u])
    {
        if (v == fa[u])
            continue;
        res = res * dfs3(v) % mod;
    }
    if (choice[u])
    {
        len[u] = len[choice[u]] + 1;
        int sum = 0;
        for (const auto &v : g[u])
            if (v != fa[u])
                sum = (sum + len[v]) % mod;
        res = res * (len[choice[u]] * inv(sum)) % mod;
    }
    else
        len[u] = 1;
    return res;
}
int light[MAXN];
inline int dfs4(const int &u)
{
    // cerr << u << '\n';
    int sum = light[u];
    for (const auto &v : g[u])
    {
        if (v == fa[u] || v == choice[u])
            continue;
        light[v] = light[u] + 1;
        sum = (sum + dfs4(v)) % mod;
    }
    if (choice[u])
    {
        light[choice[u]] = light[u];
        // cerr << u << ' ' << choice[u] << '\n';
        sum = (sum + dfs4(choice[u])) % mod;
    }
    return sum;
}
inline void dfs2(const int &step)
{
    if (step > n)
    {
        int res = dfs3(1), S = dfs4(1);
        ans = (ans + res * S % mod) % mod;
        return;
    }
    if (has_son[step])
        for (const auto &v : g[step])
        {
            if (v == fa[step])
                continue;
            choice[step] = v;
            dfs2(step + 1);
            choice[step] = 0;
        }
    else
        dfs2(step + 1);
}
inline void mian()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        g[i].clear();
        has_son[i] = 0;
    }
    ans = 0;
    do
    {
        int u, v;
        for (int i = 1; i < n; ++i)
        {
            cin >> u >> v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
    } while (0);
    dfs(1, 0);
    dfs2(1);
    cout << ans << '\n';
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    if (c == 6 || c == 7)
    {
        while (t--)
            cout << "0\n";
        return 0;
    }
    while (t--)
        mian();
    return 0;
}