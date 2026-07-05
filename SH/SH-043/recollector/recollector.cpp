#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5005, mod = 998244353;
int T, n, m, ans, jc[N], ny[N], sz[N], dp[N][N], f[N][N], g[N][N], h[N];
vector<int> e[N];

int pw(int a, int x) {
    if (x == 0) return 1;
    int b = pw(a, x >> 1), c = x & 1 ? a : 1;
    return b * b % mod * c % mod;
}

void dfs(int u, int fa) {
    if (fa) {
        auto it = e[u].begin();
        while (*it != fa) it++;
        e[u].erase(it);
    }
    sz[u] = 1;
    if (e[u].size() == 1) {
        dp[u][1] = 1;
        return;
    }
    int m = e[u].size() - 1;
    for (int i = 1; i <= m; i++) {
        int v = e[u][i];
        dfs(v, u);
    }
    f[0][0] = 1;
    for (int i = 1; i <= m; i++) {
        int v = e[u][i];
        for (int x = 0; x <= sz[u]; x++)
            for (int y = 1; y <= sz[v]; y++)
                (f[i][x + y] += f[i - 1][x] * dp[v][y]) %= mod;
        sz[u] += sz[v];
    }
    for (int i = 1; i <= sz[u]; i++)
        g[m][i] = f[m][i];
    int s = sz[u];
    for (int i = m; i; i--) {
        int v = e[u][i], sp = 0;
        for (int x = 1; x <= s; x++) {
            int sum = 0, z = pw(x, mod - 2);
            for (int y = x - s + sz[v]; y <= min(x, sz[v]); y++)
                h[y] = f[i - 1][x - y] * dp[v][y] % mod, (sum += h[y]) %= mod;
            sum = pw(sum, mod - 2);
            for (int y = x - s + sz[v]; y <= min(x, sz[v]); y++) {
                int p = h[y] * sum % mod * g[i][x] % mod;
                (g[i - 1][x - y] += p * (x - y) % mod * z) %= mod;
                int p0 = p * y % mod * z % mod;
                (dp[u][y + 1] += p0) %= mod, (sp += p0) %= mod;
            }
        }
        (ans += (mod + 1 - sp) * sz[v]) %= mod;
        s -= sz[v];
    }
    for (int i = 0; i <= m; i++) {
        memset(f[i], 0, sizeof f[i]);
        memset(g[i], 0, sizeof g[i]);
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    jc[0] = ny[0] = 1;
    for (int i = 1; i < N; i++)
        jc[i] = jc[i - 1] * i % mod;
    ny[N - 1] = pw(jc[N - 1], mod - 2);
    for (int i = N - 2; i; i--)
        ny[i] = ny[i + 1] * (i + 1) % mod;
    for (int i = 1; i < N; i++)
        ny[i] = ny[i] * jc[i - 1] % mod;
    cin >> T >> T;
    while (T--) {
        cin >> n, ans = 0;
        memset(dp, 0, sizeof dp);
        for (int i = 1; i <= n; i++)
            e[i].resize(1, 0);
        for (int i = 1; i < n; i++) {
            int u, v; scanf("%lld%lld", &u, &v);
            e[u].emplace_back(v);
            e[v].emplace_back(u);
        }
        dfs(1, 0);
        cout << ans << '\n';
    }
    return 0;
}

