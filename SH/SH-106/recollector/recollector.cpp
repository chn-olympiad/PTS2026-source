#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5e3 + 5, mod = 998244353;

vector <int> g[N];
int c, T, n, ans, chs[N], p[N][N], dp[N][N], f[N][N];

int qpow (int x, int y)
{
    if (y == 0) return 1;
    int now = qpow (x, y / 2) % mod;
    if (y % 2 == 1) return now * now % mod * x % mod;
    else    return now * now % mod;
}

void clear()
{
    ans = 0;
    memset (chs, 0, sizeof chs);
    memset (p, 0, sizeof p);
    memset (dp, 0, sizeof dp);
    for (int i = 1; i <= n; i++)
        g[i].clear();
}

void init()
{
    cin >> n;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
}

void find (int u, int fa)
{
    if (g[u].size() == 1)
    {
        dp[u][1] = 1;
        return;
    }
    for (auto v : g[u])
    {
        if (v == fa)    continue;
        find (v, u);
    }
    int cnt = 0;
    memset (f, 0, sizeof f);
    for (auto v : g[u])
    {
        if (v == fa)    continue;
        cnt++;
        if (cnt == 1)
        {
            for (int len = 0; len <= n; len++)
                f[1][len] = dp[v][len] % mod;
        }
        else
        {
            for (int len = 0; len <= n; len++)
                for (int len2 = 0; len2 <= len; len2++)
                {
                    int now = f[cnt - 1][len - len2] * dp[v][len2] % mod;
                    f[cnt][len] = (f[cnt][len] + now) % mod;
                }
        }
    }
    int sum = 0;
    for (int len = 1; len <= n; len++)
    {
        int tmp = qpow(len, mod - 2) % mod;
        int now = f[cnt][len] * tmp % mod;
        sum = (sum + now) % mod;
    }
    for (auto v : g[u])
    {
        if (v == fa)    continue;
        for (int len = 1; len <= n; len++)
        {
            int now = dp[v][len - 1] * (len - 1) % mod * sum % mod;
            chs[v] = (chs[v] + now) % mod;
            dp[u][len] = (dp[u][len] + now) % mod;
        }
    }
}

void calc (int u, int fa)
{
    if (u == 1) p[1][0] = 1;
    else
    {
        int nc = ((1 - chs[u]) % mod + mod) % mod;
        for (int len = 0; len <= n; len++)
        {
            int now1 = 0, now2 = 0;
            if (len >= 1)   now1 = p[fa][len - 1] * nc % mod;
            now2 = p[fa][len] * chs[u] % mod;
            p[u][len] = (now1 + now2) % mod;
            int sum = p[u][len] % mod * len % mod;
            ans = (ans + sum) % mod;
        }
    }
    for (auto v : g[u])
    {
        if (v == fa)    continue;
        calc (v, u);
    }
}

void solve()
{
    clear();
    init();
    find(1, 0);
    chs[1] = 1;
    calc(1, 0);
    ans = (ans % mod + mod) % mod;
    cout << ans << "\n";
}

signed main()
{
    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> T;
    while (T--) solve();
    return 0;
}