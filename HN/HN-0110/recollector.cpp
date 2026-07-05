#include <bits/stdc++.h>
#define filetestin
#define filetestout
#define tests
using namespace std;
using i64 = long long;
using ui64 = unsigned long long;
const int N = 5005, mod = 998244353;
int CCCCC, T = 1, n, u, v;
vector <int> e[N];
i64 f[N][N], g[N][N], d[N];
#define pb push_back
i64 qp (i64 a, int b)
{
    i64 res = 1, bas = a;
    while (b)
    {
        if (b & 1)
            res = res * bas % mod;
        bas = bas * bas % mod;
        b >>= 1;
    }
    return res;
}
void dfs (int u, int fa)
{
    d[u] = 1;
    i64 s = 0;
    for (int v : e[u])
        if (v ^ fa)
            dfs (v, u),
            s = (s + d[v]) % mod;
    // cerr << "S" << u << ' ' << s << '\n'; 
    s = qp (s, mod - 2);
    for (int v : e[u])
    {
        if (v == fa)
            continue;
        g[u][v] = 1ll * d[v] * s % mod;
        // cerr << u << ' ' << v << ' ' << g[u][v] << '\n';
        d[u] = (d[u] + 1ll * g[u][v] * d[v] % mod) % mod;
    }
    // cerr << "D" << u << ' ' << d[u] << '\n';
}
void calc (int u, int fa)
{
    for (int v : e[u])
        if (v ^ fa)
        {
            for (int j = 0; j <= n; ++ j)
            {
                f[v][j] = (f[v][j] + 1ll * f[u][j] * g[u][v] % mod) % mod;
                if (j)
                    f[v][j] = (f[v][j] + 1ll * f[u][j - 1] * (1 - g[u][v] + mod) % mod) % mod;
            }
            calc (v, u);
        }
}
void solve ()
{
    cin >> n;
    bool fl = 1;
    for (int i = 1; i < n; ++ i)
        cin >> u >> v,
        e[u].pb (v),
        e[v].pb (u),
        fl &= ((u == i) && (v == i + 1));
    if (fl)
        return cout << "0\n", void ();
    f[1][0] = 1;
    dfs (1, 0);
    calc (1, 0);
    i64 ans = 0;
    for (int i = 1; i <= n; ++ i)
        for (int j = 0; j <= n; ++ j)
            ans = (ans + 1ll * f[i][j] * j % mod) % mod;
    cout << ans << '\n';
    for (int i = 1; i <= n; ++ i)
        for (int j = 0; j <= n; ++ j)
            f[i][j] = 0;
    for (int i = 1; i <= n; ++ i)
        e[i].clear ();
    // cerr << '\n';
}
signed main ()
{
    ios::sync_with_stdio (0);
    cin.tie (0);
    #ifdef filetestin
        freopen ("recollector.in", "r", stdin);
    #endif
    #ifdef filetestout
        freopen ("recollector.out", "w", stdout);
    #endif
    cin >> CCCCC;
    #ifdef tests
        cin >> T;
    #endif
    while (T --)
        solve ();
    return 0;
}