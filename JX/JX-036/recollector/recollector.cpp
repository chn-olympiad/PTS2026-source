#include <bits/stdc++.h>
using namespace std;

#define int long long
constexpr int MAXN = 5005;
constexpr int MOD = 998244353;
int n;
vector<int> G[MAXN];

int mod(int x) {
    if (x >= MOD) x -= MOD;
    return x;
}

int sz[MAXN];
int f[MAXN][MAXN];
int g[MAXN][MAXN];
int h[MAXN][MAXN];
int height[MAXN];
int inv[MAXN];
int ans;

int qpow(int x, int y) {
    int ans = 1;
    while (y) {
        if (y & 1) ans = ans * x % MOD;
        x = x * x % MOD;
        y >>= 1;
    }
    return ans;
}

void dfs(int u, int fa) {
    sz[u] = 1;
    height[u] = 1;
    if (G[u].size() == 1 && G[u].front() == fa) {
        f[u][1] = 1;
        return;
    }
    int sumheight = 0;
    g[u][0] = 1;
    for (int v : G[u]) if (v != fa) {
        dfs(v, u);
        sz[u] += sz[v];
        height[u] = max(height[u], height[v] + 1);

        for (int i = 0; i <= sumheight; i++) for (int j = 0; j <= height[v]; j++) {
            h[u][i + j] += g[u][i] * f[v][j];
            h[u][i + j] %= MOD;
        }
        sumheight += height[v];
        for (int i = 0; i <= sumheight; i++) {
            g[u][i] = h[u][i];
            h[u][i] = 0;
        }
    }

    // cerr << u << endl;
    // for (int i = 0; i <= sumheight; i++) cerr << g[u][i] << " ";
    // cerr << endl;

    for (int v : G[u]) if (v != fa) {
        int invfn = qpow(f[v][height[v]], MOD - 2);
        for (int i = sumheight - height[v]; i >= 0; i--) {
            h[u][i] = g[u][i + height[v]];
            for (int j = 1; j <= height[v]; j++) {
                h[u][i] -= h[u][i + j] * f[v][height[v] - j] % MOD;
                h[u][i] += MOD;
                h[u][i] = mod(h[u][i]);
            }
            (h[u][i] *= invfn) %= MOD;
        }
        // cerr << u << " " << v << " h!!!" << endl;
        // for (int i = 0; i <= sumheight - height[v]; i++) {
        //     cerr << h[u][i] << " ";
        // }
        // cerr << endl;
        for (int i = 0; i <= sumheight - height[v]; i++) {
            for (int j = 0; j <= height[v]; j++) {
                int p = inv[i + j];
                int tt = f[v][j] * h[u][i] % MOD * j % MOD * p % MOD;
                ans = mod(ans + tt * sz[v] % MOD);
                f[u][j + 1] = mod(f[u][j + 1] + tt);
            }
        }
        for (int i = 0; i <= sumheight; i++) h[u][i] = 0;
    }
    // cerr << "f[" << u << "] = " << endl;
    // for (int i = 0; i <= height[u]; i++) cerr << f[u][i] << " ";
    // cerr << endl;
}

void work() {
    cin >> n;
    for (int i = 1; i <= n; i++) G[i].clear();
    for (int i = 1; i <= n; i++) for (int j = 0; j <= n; j++) g[i][j] = h[i][j] = f[i][j] = 0;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    ans = 0;
    dfs(1, 0);
    // for (int i = 1; i <= n; i++) {
    //     cerr << i << " height : " << height[i] << endl;
    //     for (int j = 0; j <= height[i]; j++) {
    //         cerr << f[i][j] << " ";
    //     }
    //     cerr << endl;
    // }

    ans = (MOD - ans) % MOD;
    // cerr << ans << endl;
    for (int i = 2; i <= n; i++) ans = (ans + sz[i]) % MOD;
    cout << ans << endl;
}

int c, t;

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    for (int i = 1; i <= 5000; i++) {
        inv[i] = qpow(i, MOD - 2);
    }

    cin >> c >> t;
    while (t--) work();

    return 0;
}