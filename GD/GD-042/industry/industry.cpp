#include <bits/stdc++.h>
using namespace std;
namespace Sub1 {
    constexpr int N = 100010;
    int rt;
    int n, m;
    int deg[N];
    int calc(int x, int y, int r) {
        if (x == rt) {
            if (y == rt) return 1;
            else return r >= 2;
        } else {
            if (y == x) return 1;
            if (y == rt) return r >= 2;
            return r >= 3;
        }
    }
    void solve() {
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            deg[u]++, deg[v]++;
        }
        for (int i = 1; i <= n; i++) {
            if (deg[i] == n - 1) rt = i;
        }
        cin >> m;
        for (int i = 1; i <= m; i++) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> S, T;
            if (ox == 0) S.push_back(s);
            else {
                if (s == t) S.push_back(s);
                else if (s == rt || t == rt) S.push_back(s ^ t ^ rt), S.push_back(rt);
                else S.push_back(s), S.push_back(t), S.push_back(rt);
            }
            if (oy == 0) T.push_back(t);
            else {
                if (s == t) T.push_back(s);
                else if (s == rt || t == rt) T.push_back(s ^ t ^ rt), T.push_back(rt);
                else T.push_back(s), T.push_back(t), T.push_back(rt);
            }
            int res = 0;
            for (int s : S) {
                for (int t : T) res += calc(s, t, r);
            }
            cout << res << "\n";
        }
    }
}
namespace Sub2 {
    constexpr int N = 100010;
    vector<int> g[N];
    int dep[N];
    int f[N][17];
    int n, m;
    void dfs(int u, int fa) {
        f[u][0] = fa;
        for (int i = 1; i <= 16; i++) f[u][i] = f[f[u][i - 1]][i - 1];
        dep[u] = dep[fa] + 1;
        for (int v : g[u]) if (v != fa) {
            dfs(v, u);
        }
    }
    int lca(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y);
        for (int i = 16; i >= 0; i--) {
            if (dep[f[x][i]] >= dep[y]) x = f[x][i];
        }
        if (x == y) return x;
        for (int i = 16; i >= 0; i--) {
            if (f[x][i] != f[y][i]) {
                x = f[x][i], y = f[y][i];
            }
        }
        return f[x][0];
    }
    void solve() {
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1, 0);
        cin >> m;
        for (int i = 1; i <= m; i++) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                cout << (s == t) << "\n";
            } else if (ox == 1 && oy == 0) {
                cout << 1 << "\n";
            } else if (ox == 0 && oy == 1) {
                cout << 1 << "\n";
            } else {
                cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << "\n";
            }
        }
    }
}
namespace Sub3 {
    constexpr int N = 2010;
    int n, m;
    vector<int> g[N], e[N], son[N];
    // x 与 y 的状态，-1 表示 x < y，0 表示 x = y，1 表示 x > y
    int cmp(int x, int y) {
        if (e[x].size() != e[y].size()) return e[x].size() > e[y].size() ? 1 : -1;
        for (int i = 0; i < e[x].size(); i++) {
            int res = cmp(e[x][i], e[y][i]);
            if (res != 0) return res;
        }
        return 0;
    }
    void dfs(int u, int fa) {
        son[u].clear();
        for (int v : g[u]) if (v != fa) {
            dfs(v, u);
            for (int x : son[v]) son[u].push_back(x);
            son[u].push_back(v);
        }
        e[u].clear();
        for (int v : son[u]) {
            e[u].push_back(v);
        }
        sort(e[u].begin(), e[u].end(), [&](const auto &x, const auto &y) {
            return cmp(x, y) == 1;
        });
    }
    void solve() {
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        cin >> m;
        for (int i = 1; i <= m; i++) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            for (int j = 1; j <= n; j++) e[j].clear();
            dfs(s, 0);
            int rk = 1;
            for (int j = 1; j <= n; j++) {
                rk += (cmp(j, t) == 1);
            }
            if (rk <= r) cout << "1\n";
            else cout << "0\n";
        }
    }
}
int main() {
    ios::sync_with_stdio(false), cin.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cin >> c;
    if (c == 1) Sub1::solve();
    else if (c == 2) Sub2::solve();
    // 我又没有想过 Day2 翻盘的可能性
    else if (5 <= c && c <= 6) Sub3::solve();
    // 为什么，还要坐在这里呢
    // Day1 已经炸了，进不了队了
    // Day2 完全没有考好，证明自己证明失败了
}
// 或许是我还是爱着 OI 吧
// 对不起
// 谢谢你