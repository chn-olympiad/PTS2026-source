#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::cerr;

using i64 = long long;

const int N = 5050, mod = 998244353;

int c, n, f[N][N], g[N][N], h[N][N], t[N], ans[N], siz[N], len[N], inv[2 * N];
std::vector<int> gr[N];

int pw(int x, int y) {
    int r = 1;
    for (; y; x = 1LL * x * x % mod, y >>= 1) if (y & 1) r = 1LL * r * x % mod;
    return r;
}

void dfs(int u, int fa) {
    ans[u] = 0, siz[u] = 1, len[u] = 1;
    std::vector<int> vc;
    for (int v : gr[u]) if (v != fa) {
        vc.emplace_back(v);
        dfs(v, u);
        ans[u] = (ans[u] + ans[v]) % mod;
        siz[u] += siz[v];
        len[u] = std::max(len[u], len[v] + 1);
    }
    if (vc.size() == 0) return f[u][1] = 1, void();
    for (int i = 0; i <= len[u]; i++) f[u][i] = 0;
    int s = 0;
    g[0][0] = 1;
    for (int i = 0; i < vc.size(); i++) {
        int v = vc[i];
        s += len[v];
        for (int j = 1; j <= len[v]; j++) {
            for (int k = 0; k <= s - len[v]; k++) {
                g[i + 1][j + k] = (g[i + 1][j + k] + 1LL * g[i][k] * f[v][j]) % mod;
            }
        }
    }
    s = 0;
    h[vc.size()][0] = 1;
    for (int i = vc.size(); i; i--) {
        int v = vc[i - 1];
        s += len[v];
        for (int j = 1; j <= len[v]; j++) {
            for (int k = 0; k <= s - len[v]; k++) {
                h[i - 1][j + k] = (h[i - 1][j + k] + 1LL * h[i][k] * f[v][j]) % mod;
            }
        }
    }
    // cerr << 1LL * g[0][0] * h[1][1] << "\n";
    // cerr << g[0][0] << "\n";
    int pr = 0;
    for (int i = 0; i < vc.size(); i++) {
        int v = vc[i];
        for (int j = 0; j <= s - len[v]; j++) {
            t[j] = 0;
            for (int k = 0; k <= pr; k++) {
                t[j] = (t[j] + 1LL * g[i][k] * h[i + 1][j - k]) % mod;
            }
            // cerr << t[j] << "\n";
            // t[j] = pw(t[j], mod - 2);
        }
        for (int j = 1; j <= len[v]; j++) {
            for (int k = 0; k <= s - len[v]; k++) {
                int tp = 1LL * j * inv[k + j] % mod * t[k] % mod * f[v][j] % mod;
                f[u][j + 1] = (f[u][j + 1] + tp) % mod;
                ans[u] = (ans[u] + 1LL * tp * (siz[u] - siz[v] - 1)) % mod;
            }
        }
        pr += len[v];
    }
    for (int i = 0; i <= vc.size(); i++) {
        for (int j = 0; j <= s; j++) {
            g[i][j] = h[i][j] = 0;
        }
    }
}

void solve() {
    cin >> n;
    for (int u, v, i = 1; i < n; i++) {
        cin >> u >> v;
        gr[u].emplace_back(v);
        gr[v].emplace_back(u);
    }
    dfs(1, 0);
    cout << ans[1] << "\n";
    for (int i = 1; i <= n; i++) gr[i].clear();
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 1; j <= n; j++) {
    //         cerr << f[i][j] << " \n"[j == n];
    //     }
    // }
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for (int i = 1; i < 2 * N; i++) inv[i] = pw(i, mod - 2);
    int T;
    cin >> c >> T;
    while (T--) solve();
}

/*

0 1
3
1 2
1 3

*/