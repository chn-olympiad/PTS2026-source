#include <cstdio>
#include <vector>

constexpr int MAX_N = 5000 + 2;
constexpr int P = 998244353;

int ans;
int sz[MAX_N], inv[MAX_N], h[MAX_N];
int f[MAX_N][MAX_N], g[MAX_N][MAX_N];

std::vector<int> G[MAX_N];

int quickPower(int x, int k) {
    int ret = 1;

    for (; k; k >>= 1, x = 1ll * x * x % P) {
        if (k & 1) {
            ret = 1ll * ret * x % P;
        }
    }

    return ret;
}

int inverse(int x) {
    return quickPower(x, P - 2);
}

void add(int &x, int y) {
    (x += y) >= P && (x -= P);
}

void add(int &x, int y, int z) {
    x = (x + 1ll * y * z) % P;
}

void DFS(int u, int fa) {
    int siz = h[u] = 0;

    sz[u] = g[u][0] = 1;

    for (int v : G[u]) {
        if (v == fa) {
            continue;
        }

        DFS(v, u);

        for (int i = siz + 1; i <= siz + h[v]; i++) {
            g[u][i] = 0;
        }

        for (int i = siz; i >= 0; i--) {
            for (int j = 1; j <= h[v]; j++) {
                add(g[u][i + j], g[u][i], f[v][j]);
            }

            g[u][i] = 0;
        }

        h[u] = std::max(h[u], h[v]);
        sz[u] += sz[v];
        siz += h[v];
    }

    h[u]++;

    for (int i = 1; i <= h[u]; i++) {
        f[u][i] = 0;
    }

    bool fl = false;

    for (int v : G[u]) {
        if (v == fa) {
            continue;
        }

        fl = true;

        int mnVal = 1;

        while (mnVal <= h[v] && !f[v][mnVal]) {
            mnVal++;
        }

        int coe = inverse(f[v][mnVal]);

        for (int i = 0; i <= siz - h[v]; i++) {
            g[u][i] = 1ll * g[u][i + mnVal] * coe % P;

            for (int j = mnVal; j <= h[v]; j++) {
                add(g[u][i + j], g[u][i], P - f[v][j]);

                int cont = 1ll * g[u][i] * inv[i + j] % P * f[v][j] % P;

                add(ans, cont, 1ll * sz[v] * i % P);
                add(f[u][j + 1], cont, j);
            }
        }

        for (int i = siz - h[v]; i >= 0; i--) {
            for (int j = 1; j <= h[v]; j++) {
                add(g[u][i + j], g[u][i], f[v][j]);
            }

            g[u][i] = 0;
        }
    }

    if (!fl) {
        f[u][1] = 1;
    }
}

void solve() {
    int n;
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        G[i].clear();
    }

    inv[1] = 1;

    for (int i = 2; i <= n; i++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }

    for (int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);

        G[u].push_back(v);
        G[v].push_back(u);
    }

    DFS(1, ans = 0);

    printf("%d\n", ans);
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    int t;
    scanf("%*d%d", &t);

    while (t--) {
        solve();
    }

    return 0;
}
