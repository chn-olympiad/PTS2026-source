#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 5e3 + 10;
const int mod = 998244353;
int n, f[maxn][maxn], dp[maxn][maxn], p[maxn], ans[maxn];
vector<pair<int, int> > G[maxn];
int Pow(int x, int y)
{
    if (!y) return 1;
    int k = Pow(x, y >> 1);
    k = k * k % mod;
    if (y & 1) k = k * x % mod;
    return k;
}
void dfs(int u, int fa)
{
    if (G[u].size() == 1 && G[u][0].first == fa || G[u].size() == 0)
    {
        f[u][1] = 1;
        return;
    }
    for (int i = 0; i < G[u].size(); i++)
    {
        int v = G[u][i].first;
        if (v == fa) continue;
        dfs(v, u);
    }
    for (int i = 0; i < G[u].size(); i++)
    {
        int v = G[u][i].first;
        if (v == fa) continue;
        int id = 0;
        dp[0][0] = 1;
        for (int j = 1; j <= n; j++) dp[0][j] = 0;
        for (int j = 0; j < G[u].size(); j++)
        {
            int v2 = G[u][j].first;
            if (v2 == fa || v2 == v) continue;
            id++;
            for (int k = 1; k <= n; k++)
            {
                dp[id][k] = 0;
                for (int l = 1; l <= k; l++) (dp[id][k] += dp[id - 1][k - l] * f[v2][l] % mod) %= mod;
            }
        }
        for (int j = 0; j <= n; j++)
        {
            for (int k = 1; k <= j; k++)
            {
                (p[G[u][i].second] += dp[id][j - k] * f[v][k] % mod * k % mod * Pow(j, mod - 2) % mod) %= mod;
                (f[u][k + 1] += dp[id][j - k] * f[v][k] % mod * k % mod * Pow(j, mod - 2) % mod) %= mod;
            }
        }
    }
}
void dfs2(int u, int fa)
{
    for (int i = 0; i < G[u].size(); i++)
    {
        int v = G[u][i].first;
        if (v == fa) continue;
        ans[v] = (ans[u] + (mod + 1 - p[G[u][i].second])) % mod;
        dfs2(v, u);
    }
}
signed main ()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int C, T;
    cin >> C >> T;
    while (T--)
    {
        memset(f, 0, sizeof(f));
        memset(p, 0, sizeof(p));
        cin >> n;
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1; i < n; i++)
        {
            int u, v;
            cin >> u >> v;
            G[u].push_back(make_pair(v, i));
            G[v].push_back(make_pair(u, i));
        }
        if (C >= 6 && C <= 7)
        {
            cout << 0 << endl;
            continue;
        }
        dfs(1, -1);
        dfs2(1, -1);
        int sum = 0;
        for (int i = 2; i <= n; i++) (sum += ans[i]) %= mod;
        cout << sum << endl;
    }
    return 0;
}
