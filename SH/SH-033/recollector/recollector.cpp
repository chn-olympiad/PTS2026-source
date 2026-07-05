#include <bits/stdc++.h>
using namespace std;
const int N = 5005, mod = 998244353;
inline int qpow(int a, int b) {
    int s = 1;
    while (b) {
        if (b & 1) s = 1ll * s * a % mod;
        a = 1ll * a * a % mod, b >>= 1;
    }
    return s;
}
int n, inv[N], sz[N], f[N][N], s[N][N], g[N], ans[N];
vector<int> e[N];
void dfs(int u, int fa) {
    sz[u] = 0, s[u][0] = 1;
    if (u != 1 && e[u].size() == 1) return sz[u] = 1, f[u][1] = 1, void();
    for (int v : e[u]) if (v != fa) {
        dfs(v, u);
        for (int i = 0; i <= sz[u] + sz[v]; i++) g[i] = 0;
        for (int i = 0; i <= sz[u]; i++) for (int j = 0; j <= sz[v]; j++) g[i + j] = (g[i + j] + 1ll * s[u][i] * f[v][j]) % mod;
        sz[u] += sz[v];
        for (int i = 0; i <= sz[u]; i++) s[u][i] = g[i];
    }
    for (int v : e[u]) if (v != fa) {
        int p = 0; while (!f[v][p]) ++p;
        int a = qpow(f[v][p], mod - 2);
        for (int i = 0; i <= sz[u] - sz[v]; i++) {
            int x = s[u][p + i];
            for (int j = p + 1; j <= min(p + i, sz[v]); j++) x = (x + mod - 1ll * f[v][j] * g[p + i - j] % mod) % mod;
            g[i] = 1ll * x * a % mod;
        }
        for (int i = 0; i <= sz[u] - sz[v]; i++) for (int j = 0; j <= sz[v]; j++) {
            ans[v] = (ans[v] + 1ll * g[i] * f[v][j] % mod * i % mod * inv[i + j]) % mod;
            f[u][j + 1] = (f[u][j + 1] + 1ll * g[i] * f[v][j] % mod * j % mod * inv[i + j]) % mod;
        }
    }
    ++sz[u];
}
void solve() {
    cin >> n;
    if (n == 1) return cout << 0 << '\n', void();
    inv[1] = 1; for (int i = 2; i <= n; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
    dfs(1, 0);
    int res = 0;
    for (int i = 2; i <= n; i++) res = (res + 1ll * ans[i] * sz[i]) % mod;
    cout << res << '\n';
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= sz[i]; j++) f[i][j] = 0;
        ans[i] = 0;
    }
}
int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T; cin >> c >> T;
    while (T--) solve();
    cerr << 1000.0 * clock() / CLOCKS_PER_SEC << '\n';
}