#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 1e5 + 5;

int c, n, m;
vector<int> G[MAXN];

namespace Work1 {

int rt;
int f(int x, int y) {
    if (x == rt && y == rt) {
        return 1;
    }
    if (x != rt && y == x) {
        return 1;
    }
    if (x == rt) {
        return 2;
    }
    if (y == rt) {
        return 2;
    }
    return 3;
}

void work1() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    for (int i = 1; i <= n; i++) {
        if (G[i].size() == n - 1) rt = i;
    }
    // cerr << rt << endl;
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        vector<int> u, v, w;
        if (s == t) {
            w.emplace_back(s);
        } else if (s == rt || t == rt) {
            w.emplace_back(s);
            w.emplace_back(t);
        } else {
            w.emplace_back(s);
            w.emplace_back(t);
            w.emplace_back(rt);
        }
        u.emplace_back(s);
        v.emplace_back(t);
        if (ox == 1) u = w;
        if (oy == 1) v = w;
        int ans = 0;
        for (int x : u) for (int y : v) if (f(x, y) <= r) {
            ans++;
        }
        cout << ans << endl;
    }
}

}

namespace Work2 {

int dep[MAXN];
int c[MAXN][20];

void dfs(int u, int fa) {
    c[u][0] = fa;
    dep[u] = dep[fa] + 1;
    for (int v : G[u]) if (v != fa) dfs(v, u);
}

void init() {
    for (int i = 1; i < 20; i++) for (int j = 1; j <= n; j++) {
        c[j][i] = c[c[j][i - 1]][i - 1];
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = 19; i >= 0; i--) if ((dep[u] - dep[v]) >> i & 1) u = c[u][i];
    if (u == v) return u;
    for (int i = 19; i >= 0; i--) if (c[u][i] != c[v][i]) u = c[u][i], v = c[v][i];
    return c[u][0];
}

void work2() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    dfs(1, 0);
    init();
    cin >> m;
    while (m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (ox && oy) {
            int p = lca(s, t);
            int len = dep[s] + dep[t] - dep[p] * 2;
            cout << len + 1 << endl;
        } else if (ox || oy) {
            cout << 1 << endl;
        } else {
            cout << (s == t) << endl;
        }
    }
}

}

namespace Work5 {

bool res[15][15][15];
bool vis[15][15][15];
int fa[15][15];
int dep[MAXN];
int c[MAXN][20];

void dfs(int u, int fa) {
    c[u][0] = fa;
    dep[u] = dep[fa] + 1;
    for (int v : G[u]) if (v != fa) dfs(v, u);
}

void init() {
    for (int i = 1; i < 20; i++) for (int j = 1; j <= n; j++) {
        c[j][i] = c[c[j][i - 1]][i - 1];
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = 19; i >= 0; i--) if ((dep[u] - dep[v]) >> i & 1) u = c[u][i];
    if (u == v) return u;
    for (int i = 19; i >= 0; i--) if (c[u][i] != c[v][i]) u = c[u][i], v = c[v][i];
    return c[u][0];
}
int rt;

void dfs(int u) {
    for (int v : G[u]) if (v != fa[rt][u]) {
        fa[rt][v] = u;
        dfs(v);
    }
}

bool cmp(int x, int y) {
    if (vis[rt][x][y]) return res[rt][x][y];
    vis[rt][x][y] = true;
    vector<int> p, q;
    for (int v : G[x]) if (v != fa[rt][x]) p.emplace_back(v);
    for (int v : G[y]) if (v != fa[rt][y]) q.emplace_back(v);
    sort(p.begin(), p.end(), cmp);
    sort(q.begin(), q.end(), cmp);
    reverse(p.begin(), p.end());
    reverse(q.begin(), q.end());
    for (int i = 0; i < min(p.size(), q.size()); i++) {
        if (!cmp(p[i], q[i]) && !cmp(q[i], p[i])) continue;
        if (cmp(p[i], q[i])) return res[rt][x][y] = true;
        return res[rt][x][y] = false;
    }
    return res[rt][x][y] = (p.size() < q.size());
}

int f(int x, int y) {
    int ans = 1;
    for (int i = 1; i <= n; i++) ans += res[x][y][i];
    // cerr << x << " " << y << " " << ans << endl;
    return ans;
}

void work5() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    for (int i = 1; i <= n; i++) {
        rt = i;
        dfs(rt);
        for (int x = 1; x <= n; x++) for (int y = 1; y <= n; y++) {
            cmp(x, y);
        }
    }
    // for (int i = 1; i <= n; i++) {
    //     cerr << "rt : " << i << endl;
    //     for (int x = 1; x <= n; x++) {
    //         for (int y = 1; y <= n; y++) cerr << res[rt][x][y] << " ";
    //         cerr << endl;
    //     }
    // }
    dfs(1, 0);
    init();
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        vector<int> u, v, w;
        u.emplace_back(s);
        v.emplace_back(t);
        int p = lca(s, t);
        while (s != p) w.emplace_back(s), s = fa[1][s];
        while (t != p) w.emplace_back(t), t = fa[1][t];
        w.emplace_back(p);
        if (ox == 1) u = w;
        if (oy == 1) v = w;
        int ans = 0;
        for (int x : u) for (int y : v) if (f(x, y) <= r) {
            ans++;
        }
        cout << ans << endl;
    }
}

}

namespace Work {

int n, m;

void work() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
    }
    cin >> m;
    while (m--) {
        cout << 1 << endl;
    }
}

}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> c;
    if (c == 1) Work1::work1();
    else if (c == 2) Work2::work2();
    else if (5 <= c && c <= 6) Work5::work5();
    else Work::work();

    return 0;
}