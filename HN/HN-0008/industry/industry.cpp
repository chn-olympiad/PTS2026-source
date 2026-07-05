#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;

const int kn = 1e5 + 10;
int c, n, m;
vector<int> g[kn];

namespace dag {
const int kn = 2e5 + 10;

int num;

int alloc() {
    return ++num;
}

vector<int> g[kn];

void add_edge(int u, int v) {
    g[u].push_back(v);
}

void clear() {
    rep (i, 1, num)
        g[i].clear();
    num = 0;
}

struct lazy {
    vector<pair<int, int>> stk;

    void init(int x) {
        stk = {{x, 0}};
    }

    int get() {
        auto& [u, k] = stk.back();
        if (sz(g[u]) == k) {
            stk.pop_back();
            return sz(stk) ? 2 : 0;
        }
        stk.push_back({g[u][k++], 0});
        return 1;
    }
};

int cmp(int x, int y) {
    static lazy a, b;
    a.init(x);
    b.init(y);
    int iter = 0;
    while (true) {
        ++iter;
        int i = a.get();
        int j = b.get();
        // if (!i || !j || i != j)
        //     cerr << iter << "\n";
        if (!i && !j)
            return 0;
        if (!i)
            return -1;
        if (!j)
            return 1;
        if (i != j)
            return i < j ? 1 : -1;
    }
}
}

int dn[kn], fa[kn];

void dfs_dn(int u, int fa) {
    ::fa[u] = fa;
    vector<int> tmp;
    for (int v : g[u])
        if (v != fa) {
            dfs_dn(v, u);
            tmp.push_back(dn[v]);
        }
    sort(begin(tmp), end(tmp), [&](int x, int y) -> bool {
        return dag::cmp(x, y) == 1;
    });
    dn[u] = dag::alloc();
    for (int x : tmp)
        dag::add_edge(dn[u], x);
}

int up[kn];

void dfs_up(int u) {
    for (int v : g[u]) {
        if (v == fa[u])
            continue;
        vector<int> tmp;        
        if (fa[u])
            tmp.push_back(up[u]);
        for (int w : g[u])
            if (w != fa[u] && w != v)
                tmp.push_back(dn[w]);
        sort(begin(tmp), end(tmp), [&](int x, int y) -> bool {
            return dag::cmp(x, y) == 1;
        });
        up[v] = dag::alloc();
        for (int x : tmp)
            dag::add_edge(up[v], x);
        dfs_up(v);
    }
}

struct bit {
    int t[2 * kn];

    void update(int ind, int val) {
        for (int x = ind; x <= 2 * n; x += x & -x)
            t[x] += val;
    }

    int query(int ind) {
        int ans = 0;
        for (int x = ind; x > 0; x &= x - 1)
            ans += t[x];
        return ans;
    }
} t;

bool ans[kn];
int cur[kn];
vector<tuple<int, int, int>> qry[kn];

void solve(int u) {
    for (auto [v, r, id] : qry[u])
        ans[id] = ((2 + t.query(cur[v] - 1)) <= r);
    rep (v, 1, n)
        if (v != u)
            cerr << "f(" << u << ", " << v << ") = " << 2 + t.query(cur[v] - 1) << "\n";
    for (int v : g[u]) {
        if (v == fa[u])
            continue;
        t.update(dn[v], -1);
        t.update(up[v], 1);
        cur[u] = up[v];
        solve(v);
        cur[u] = dn[u];
        t.update(dn[v], 1);
        t.update(up[v], -1);
    }
}

namespace lca {
int dep[kn], fa[kn], jump[kn];
int ti, dfn[kn], low[kn];

void dfs(int u, int fa) {
    dfn[u] = ++ti;
    lca::fa[u] = fa;
    int x = jump[fa], y = jump[x];
    jump[u] = dep[fa] - dep[x] == dep[x] - dep[y] ? y : fa;
    for (int v : g[u])
        if (v != fa) {
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
    low[u] = ti;
}

void init() {
    dfs(1, 0);
}

int lca(int u, int v) {
    if (dfn[u] < dfn[v])
        swap(u, v);
    while (dfn[u] > dfn[v])
        u = dfn[jump[u]] > dfn[v] ? jump[u] : fa[u];
    return u;
}

int go(int u, int anc) {
    while (dep[u] - dep[anc] >= 2)
        u = dep[jump[u]] > dep[anc] ? jump[u] : fa[u];
    return u;
}

int dis(int u, int v) {
    return dep[u] + dep[v] - 2 * dep[lca(u, v)];
}

int get_cur(int x, int y) {
    if (dfn[y] <= dfn[x] && low[y] >= dfn[x])
        return up[go(x, y)];
    else
        return dn[y];
}
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> c >> n;
    rep (i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cin >> m;
    if (c == 1) {
        int rt = 1;
        rep (i, 2, n)
            if (sz(g[i]) > sz(g[rt]))
                rt = i;
        auto path = [&](int s, int t) -> vector<int> {
            if (s == t)
                return {s};
            if (s == rt || t == rt)
                return {s, t};
            return {s, rt, t};
        };
        auto f = [&](int x, int y) -> int {
            if (x == rt) {
                if (y == x)
                    return 1;
                return 2;
            }
            if (y == x)
                return 1;
            if (y == rt)
                return 2;
            return 3;
        };
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> xx = ox == 0 ? vector<int>{s} : path(s, t);
            vector<int> yy = oy == 0 ? vector<int>{t} : path(s, t);
            int ans = 0;
            for (int x : xx)
                for (int y : yy)
                    ans += f(x, y) <= r;
            cout << ans << "\n";
        }
        return 0;
    }
    dfs_dn(1, 0);
    dfs_up(1);
    if (c >= 2 && c <= 4) {
        lca::init();
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (s == t) {
                cout << 1 << "\n";
                continue;
            }
            if (r == 1) {
                if (ox == 1 && oy == 1)
                    cout << lca::dis(s, t) + 1 << "\n";
                else
                    cout << (ox || oy) << "\n";
            }
            if (r == 2) {
                int cur = lca::get_cur(s, t);
                bool ok = true;
                if (fa[s])
                    ok &= dag::cmp(cur, up[s]) >= 0;
                for (int u : g[s])
                    if (u != fa[s] && ok)
                        ok &= dag::cmp(cur, dn[u]) >= 0;
                cout << ok << "\n";
                // cerr << ok << "\n";
            }
        }
        return 0;
    }
    // cerr << "--- dfs done\n";
    vector<pair<int, int>> raw;
    rep (i, 2, n)
        raw.push_back({dn[i], i}), raw.push_back({up[i], i + n});
    stable_sort(begin(raw), end(raw), [&](auto x, auto y) {
        return dag::cmp(x.first, y.first) == 1;
    });
    // cerr << "--- sort done\n";
    int rk = 0;
    rep (i, 0, sz(raw) - 1) {
        int id = raw[i].second;
        rk += i == 0 || dag::cmp(raw[i].first, raw[i - 1].first);
        (id <= n ? dn[id] : up[id - n]) = rk;
    }
    // cerr << "--- compress done\n";
    rep (i, 2, n) {
        cur[i] = dn[i];
        t.update(dn[i], 1);
        // cerr << "i: " << i << " dn: " << dn[i] << " up: " << up[i] << "\n";
    }
    rep (i, 1, m) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        // assert(ox == 0 && oy == 0);
        if (s == t) {
            ans[i] = true;
            continue;
        }
        qry[s].push_back({t, r, i});
    }
    solve(1);
    rep (i, 1, m)
        cout << ans[i] << "\n";
}