# include <bits/stdc++.h>
using namespace std;
const int MAXN = 5e3 + 10, PR = 998244353;
int c, T, sz[MAXN], ans;
int inv[MAXN], mxd[MAXN], son[MAXN];
int fast_pow(int x, int y, int res = 1) {
    while (y) {
        if (y & 1) res = 1ll * res * x % PR;
        x = 1ll * x * x % PR;
        y >>= 1;
    }
    return res;
}
void init(int n) {
    for (int i = 1; i <= n; i++) {
        inv[i] = fast_pow(i, PR - 2);
    }
}
int n, f[MAXN][MAXN], g[MAXN][MAXN], h[MAXN][2][MAXN];
vector <int> vec[MAXN];
void mul(int u, int v, int n, int m) {
    for (int i = n; i >= 0; i--) {
        for (int j = m; j >= 1; j--) {
            g[u][i + j] = (g[u][i + j] + 1ll * g[u][i] * f[v][j]) % PR;
        }
        g[u][i] = 0;
    }
}
int tmp[MAXN];
void div(int u, int v, int n, int m) {
    for (int i = 0; i <= n - m; i++) tmp[i] = 0;
    int id = 1;
    while (f[v][id] == 0) id++;
    int inv = fast_pow(f[v][id], PR - 2);
    for (int i = 0; i <= n - m; i++) {
        tmp[i] = 1ll * g[u][i + id] * inv % PR;
        for (int j = 1; j <= m; j++) g[u][i + j] = (g[u][i + j] - 1ll * tmp[i] * f[v][j]) % PR;
    }
    for (int i = 0; i <= n - m; i++) g[u][i] = tmp[i];
}
void dfs(int u, int fa) {
    sz[u] = 1;
    g[u][0] = 1;
    for (int v : vec[u]) {
        if (v == fa) continue;
        dfs(v, u);
        mul(u, v, sz[u], sz[v]);
        sz[u] += sz[v];
    }
    if (sz[u] == 1) {
        f[u][1] = 1;
        return ;
    }
    // if (u == 2) {
    //     for (int i = 0; i <= sz[u]; i++) cout << g[u][i] << " " ;
    //     cout << endl ;
    // }
    for (int v : vec[u]) {
        if (v == fa) continue;
        div(u, v, sz[u], sz[v]);
        // if (u == 2) {
        //     cout << v << ": " << endl ;
        //     for (int i = 0; i <= sz[u] - sz[v]; i++) cout << g[u][i] << " ";
        //     cout << endl; 
        // }
        for (int i = 1; i<= sz[v]; i++){ 
            for (int j = 0; j <= sz[u] - sz[v]; j++) {
                f[u][i + 1] = (f[u][i + 1] + 1ll * f[v][i] * g[u][j] % PR * i % PR * inv[i + j]) % PR;
            }
        }
        mul(u, v, sz[u] - sz[v], sz[v]);
        // if (u == 2) {
        //     cout << v << ": " << endl ;
        //     for (int i = 0; i <= sz[u]; i++) cout << g[u][i] << " ";
        //     cout << endl; 
        // }
    }
}
void dfs2(int u, int fa) {
    bool flag = 0;
    sz[u] = 1;
    // g[u][0][0] = 1;
    h[u][0][0] = 1;
    for (int v : vec[u]) {
        if (v == fa) continue;
        dfs2(v, u);
        flag=  1;
        for (int i = 1; i >= 0; i--) {
            for (int j = sz[u]; j >= 0; j--) {
                for (int k = sz[v]; k; k--) {
                    h[u][i][j + k] = (h[u][i][j + k] + 1ll * h[u][i][j] * f[v][k]) % PR;
                    if (i == 0) h[u][1][j + k] = (h[u][1][j + k] + 1ll * h[u][0][j] * f[v][k] % PR * k % PR * sz[v]) % PR;
                }
                h[u][i][j] = 0;
            }
        }
        sz[u] += sz[v];
    }
    for (int k = 0; k <= sz[u]; k++) {
        ans = (ans + 1ll * h[u][1][k] * inv[k]) % PR;
    }
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin >> c >> T;
    init(MAXN - 10);
    while (T--) {
        memset(f, 0, sizeof f);
        memset(g, 0, sizeof g);
        memset(h, 0, sizeof h);
        cin >> n;
        for (int i = 1; i <= n; i++) vec[i].clear();
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            vec[u].push_back(v);
            vec[v].push_back(u);
        }
        ans = 0;
        dfs(1, 0);
        dfs2(1, 0);
        // for (int i = 1; i <= n; i++) {
        //     for (int j = 1; j <= n; j++) cout << f[i][j] << " " ;
        //     cout << endl ;
        // }
        int sum = 0;
        for (int i = 2; i <= n; i++) {
            sum += sz[i];
        }
        cout << (sum - ans + PR) % PR << endl ;
    }
    return 0;
}