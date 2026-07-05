#include <bits/stdc++.h>
using namespace std;
const int N = 5050, mod = 998244353;
int ic, T, n;
vector<int> to[N];
int dp[N][N], f[N], g[N], h[N], len[N], ans, siz[N], inv[N];
// int chk[N];
int qow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = 1ll * res * a % mod;
        b >>= 1, a = 1ll * a * a % mod;
    }
    return res;
}
inline void Add(int &x, int y) {
    x += y;
    if (x >= mod) x -= mod;
}
void dfs(int u, int fa) {
    int sz = 0; bool lf = 1;
    len[u] = siz[u] = 1;
    for (int v : to[u]) if (v != fa) {
        dfs(v, u), len[u] = max(len[u], len[v] + 1);
        if (!sz) for (int i = 1; i <= len[v]; ++i) dp[u][i] = dp[v][i];
        else {
            for (int i = 1; i <= sz; ++i) g[i] = dp[u][i], dp[u][i] = 0;
            for (int i = sz + 1; i <= sz + len[v]; ++i) dp[u][i] = 0;
            for (int i = 1; i <= sz; ++i) for (int j = 1; j <= len[v]; ++j) {
                Add(dp[u][i + j], 1ll * g[i] * dp[v][j] % mod);
            }
        }
        sz += len[v], siz[u] += siz[v], lf = 0;
    }
    if (u != 1) Add(ans, siz[u]);
    for (int i = 1; i <= sz; ++i) f[i] = dp[u][i], dp[u][i] = 0;
    dp[u][sz + 1] = 0;
    if (lf) {
        dp[u][1] = 1;
        return;
    }
    for (int v : to[u]) if (v != fa) {
        if (sz == len[v]) {
            for (int i = 1; i <= len[v]; ++i) Add(dp[u][i + 1], dp[v][i]);
            Add(ans, mod - siz[v]);
            continue;
        }
        for (int i = 1; i <= len[v]; ++i) g[i] = dp[v][i];
        int p = sz - len[v], iv = qow(g[len[v]], mod - 2);
        for (int i = 0; i < p; ++i) {
            int res = f[sz - i];
            int psm = 0;
            for (int j = min(i, len[v] - 1); j > 0; --j) Add(res, mod - 1ll * g[len[v] - j] * h[p - i + j] % mod);
            h[p - i] = 1ll * res * iv % mod;
        }
        // for (int i = 1; i <= sz; ++i) chk[i] = 0;
        // for (int i = 1; i <= len[v]; ++i) for (int j = 1; j <= p; ++j) Add(chk[i + j], 1ll * g[i] * h[j] % mod);
        // for (int i = 1; i <= sz; ++i) {
        //     if (chk[i] != f[i]) {
        //         printf("** %d\n", v);
        //         for (int i = 1; i <= sz; ++i) printf("%d ", chk[i]); puts("chk");
        //         for (int i = 1; i <= sz; ++i) printf("%d ", f[i]); puts("F");
        //         for (int i = 1; i <= len[v]; ++i) printf("%d ", g[i]); puts("G");
        //         for (int i = 1; i <= p; ++i) printf("%d ", h[i]); puts("H");
        //         exit(0);
        //     }
        // }
        for (int i = 1; i <= len[v]; ++i) for (int j = 1; j <= p; ++j) {
            int res = 1ll * g[i] * h[j] % mod * i % mod * inv[i + j] % mod;
            Add(dp[u][i + 1], res), Add(ans, mod - 1ll * res * siz[v] % mod);
        }
    }
    return;
}
void solve() {
    scanf("%d", &n), ans = 0;
    for (int i = 1, u, v; i < n; ++i) scanf("%d%d", &u, &v), to[u].emplace_back(v), to[v].emplace_back(u);
    dfs(1, 1);
    printf("%d\n", ans);
    for (int i = 1; i <= n; ++i) to[i].clear();
    return;
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for (int i = 0; i < N; ++i) inv[i] = qow(i, mod - 2);
    scanf("%d%d", &ic, &T);
    while (T--) solve();
    return 0;
}