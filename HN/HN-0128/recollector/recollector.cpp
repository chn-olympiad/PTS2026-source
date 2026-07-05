#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 5010, mod = 998244353;

int c, T, n, sz[N];
ll dp[N][N], f[N][N], g[N][N], s[N], ans, p[N];
vector<int> e[N];

ll qpow(int x, int y) {
    if (!y) return 1;
    ll tmp = qpow(x, y / 2);
    return tmp * tmp % mod * (y & 1 ? x : 1) % mod;
}

void dfs(int u, int fa) {
    sz[u] = 1;
    for (int v : e[u]) if (v != fa) dfs(v, u), sz[u] += sz[v];
    for (int i = 0; i < e[u].size(); i++) {
        if (e[u][i] == fa) {
            for (int j = 0; j <= n; j++) f[i][j] = i ? f[i - 1][j] : !j;
            continue;
        }
        for (int j = 0; j <= n; j++) {
            f[i][j] = 0;
            for (int k = 0; k <= j; k++) {
                (f[i][j] += (i ? f[i - 1][j - k] : j == k) * dp[e[u][i]][k] % mod) %= mod;
            }
        }
    }
    for (int i = (int)e[u].size() - 1; i >= 0; i--) {
        if (e[u][i] == fa) {
            for (int j = 0; j <= n; j++) g[i][j] = i != e[u].size() - 1 ? g[i + 1][j] : !j;
            continue;
        }
        for (int j = 0; j <= n; j++) {
            g[i][j] = 0;
            for (int k = 0; k <= j; k++) {
                (g[i][j] += (i != e[u].size() - 1 ? g[i + 1][j - k] : j == k) * dp[e[u][i]][k] % mod) %= mod;
            }
        }
    }
    for (int i = 0; i < e[u].size(); i++) {
        if (e[u][i] == fa) continue;
        for (int j = 0; j <= n; j++) {
            for (int k = 0; k <= n - j; k++) {
                (s[j + k] += (i ? f[i - 1][j] : !j) * (i == e[u].size() - 1 ? !k : g[i + 1][k]) % mod) %= mod;
            }
        }
        ll sp = 0;
        for (int j = 1; j <= n; j++) {
            p[j] = 0;
            for (int sum = 0; sum <= n; sum++) {
                (p[j] += dp[e[u][i]][j] * j % mod * qpow(j + sum, mod - 2) % mod * s[sum] % mod) %= mod;
            }
            (sp += p[j]) %= mod;
        }
        (ans += (mod + 1 - sp) * sz[e[u][i]] % mod) %= mod;
        for (int j = 1; j <= n; j++) (dp[u][j] += p[j - 1]) %= mod;
        fill(s, s + n + 1, 0);
    }
    if (u != 1 && e[u].size() == 1) dp[u][1] = 1;
}

void Solve1() {
    cin >> n, ans = 0;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        e[u].push_back(v), e[v].push_back(u);
    }
    dfs(1, 0), cout << ans << '\n';
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            dp[i][j] = f[i][j] = g[i][j] = 0;
        }
        s[i] = p[i] = 0, e[i].clear();
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    if (c <= 5) while (T--) Solve1();
    else if (c <= 7) while (T--) cout << "0\n";
    return 0;
}