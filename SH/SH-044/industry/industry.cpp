#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
std::vector<int> G[N];
int c, n, m, u, v, d[N], f[N][17];
void dfs(int x, int fa) {
    d[x] = d[fa] + 1, f[x][0] = fa;
    for (int i = 1; (1 << i) <= d[x]; i++) {
        f[x][i] = f[f[x][i - 1]][i - 1];
    }
    for (auto &y : G[x]) {
        if (y != fa) dfs(y, x);
    }
}
inline int lca(int u, int v) {
    if (d[u] < d[v]) swap(u, v);
    while (d[u] > d[v]) {
        u = f[u][__lg(d[u] - d[v])];
    }
    if (u == v) return u;
    for (int k = __lg(d[u]); k >= 0; k--) {
        if (f[u][k] != f[v][k]) {
            u = f[u][k], v = f[v][k];
        }
    }
    return f[u][0];
}
inline int dis(int u, int v) {
    return d[u] + d[v] - 2 * d[lca(u, v)];
}
namespace Sub2 {
    inline void solve(void) {
        int s, t, ox, oy, r;
        while (m--) {
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                cout << (s == t) << '\n';
            } else if (ox == 0 && oy == 1) {
                cout << "1\n";
            } else if (ox == 1 && oy == 0) {
                cout << "1\n";
            } else {
                cout << dis(s, t) + 1 << '\n';
            }
        }
    }
}
namespace Sub3 {
    int ans[N], mx[N];
    vector<pair<int, int>> qry[N];
    void dfs0(int x, int fa) {
        mx[x] = 0;
        for (auto &y : G[x]) {
            if (y == fa) continue;
            dfs0(y, x), mx[x] = max(mx[x], mx[y] + 1);
        }
    }
    void dfs1(int x, int fa, int t) {
        int cur = t;
        for (auto &y : G[x]) {
            if (y != fa) cur = max(cur, mx[y] + 1);
        }
        for (auto &[y, i] : qry[x]) {
            if (y == fa) {
                ans[i] = (t == cur);
            } else {
                ans[i] = (mx[y] + 1 == cur);
            }
        }
        int m = -1e9, s = -1e9;
        for (auto &y : G[x]) {
            if (y == fa) continue;
            if (mx[y] > m) {
                s = m, m = mx[y];
            } else if (mx[y] > s) {
                s = mx[y];
            }
        }
        t = max(t, 0);
        for (auto &y : G[x]) {
            if (y == fa) continue;
            if (mx[y] == m) {
                dfs1(y, x, max(t + 1, s + 2));
            } else {
                dfs1(y, x, max(t + 1, m + 2));
            }
        }
    }
    inline void solve(void) {
        int s, t, ox, oy, r;
        for (int i = 1; i <= m; i++) {
            cin >> s >> t >> ox >> oy >> r;
            if (s == t) {
                ans[i] = 1;
            } else if (dis(s, t) == 1) {
                qry[s].push_back({t, i});
            }
        }
        dfs0(1, 0), dfs1(1, 0, -1e9);
        for (int i = 1; i <= m; i++) {
            cout << ans[i] << '\n';
        }
    }   
}
inline void optimizeIO(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    optimizeIO(), cin >> c >> n;
    for (int i = 1; i < n; i++) {
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin >> m, dfs(1, 0);
    if (c == 2) {
        Sub2::solve();
    } else if (c == 3 || c == 4) {
        Sub3::solve();
    }
    return 0;
}
