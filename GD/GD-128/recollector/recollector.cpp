#include <bits/stdc++.h>
#define IOS ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
using namespace std;
const int N = 5010, mod = 998244353;
int T, n, inv[N << 1], f[N][N], s[2][N], sz[N], ans, dep[N];
vector<int> g[N];
void add(int& x, int y) {
    x = 1ll * (x + y) % mod;
}
int qpow(int x, int y = mod - 2) {
    int ret = 1;
    for (; y; y >>= 1, x = 1ll * x * x % mod)
        if (y & 1)
            ret = 1ll * ret * x % mod;
    return ret;
}
void init() {
    for (int i = 1; i < N << 1; i++)
        inv[i] = qpow(i);
}
void dfs(int u, int fa) {
    sz[u] = 1;
    for (int v : g[u]) {
        if (v == fa)
            continue;
        dfs(v, u);
        dep[u] = max(dep[u], dep[v]);
        sz[u] += sz[v];
    }
    dep[u]++;
    if (sz[u] == 1)
        f[u][1] = 1;
    for (int v : g[u]) {
        if (v == fa)
            continue;
        for (int i = 0; i <= sz[u]; i++)
            s[0][i] = s[1][i] = 0;
        sz[u] = 1;
        s[0][0] = 1;
        int now = 0;
        for (int vv : g[u]) {
            if (vv == fa or vv == v)
                continue;
            for (int i = sz[u]; ~i; i--) {
                for (int j = 1; j <= sz[vv]; j++)
                    add(s[now ^ 1][i + j], 1ll * s[now][i] * f[vv][j] % mod);
                s[now][i] = 0;
            }
            now ^= 1;
            sz[u] += sz[vv];
        }
        sz[u] += sz[v];
        vector<int> vec;
        for (int i = 0; i <= sz[u] - sz[v]; i++) {
            if (s[now][i])
                vec.push_back(i);
        }
        for (int i = 1; i <= min(sz[u], dep[u]); i++)
            for (int j : vec) {
                add(f[u][i], 1ll * f[v][i - 1] * (i - 1) % mod * s[now][j] % mod * inv[i + j - 1] % mod);
                add(ans, 1ll * f[v][i - 1] * (i - 1) % mod * s[now][j] % mod * inv[i + j - 1] % mod * (sz[u] - sz[v] - 1) % mod);
            }
    }
}
void clear() {
    ans = 0;
    for (int i = 0; i <= n; i++) {
        g[i].clear();
        dep[i] = 0;
        s[0][i] = s[1][i] = sz[i] = 0;
        for (int j = 0; j <= n; j++)
            f[i][j] = 0;
    }
}
void solve() {
    clear();
    cin >> n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    cout << ans << "\n";
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    IOS;
    init();
    cin >> T >> T;
    while (T--)
        solve();
    return 0;
}