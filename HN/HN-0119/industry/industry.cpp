#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
const int LOG = 18;
int ancestor[MAXN][LOG], dep[MAXN], n, m;
vector<int> tree[MAXN];

void dfs(int u, int fa) {
    ancestor[u][0] = fa;
    for (int i = 1; i < LOG; ++i) {
        ancestor[u][i] = ancestor[ancestor[u][i - 1]][i - 1];
    }
    for (int v : tree[u]) {
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int k = dep[u] - dep[v];
    for (int i = 0; i < LOG; ++i) {
        if (k & (1 << i)) {
            u = ancestor[u][i];
        }
    }
    if (u == v) return u;
    for (int i = LOG - 1; i >= 0; --i) {
        if (ancestor[u][i] != ancestor[v][i]) {
            u = ancestor[u][i], v = ancestor[v][i];
        }
    }
    return ancestor[u][0];
}

int dist(int u, int v) {
    return dep[u] + dep[v] - dep[lca(u, v)] * 2 + 1;
}

int Root;
vector<int> sons[MAXN];
bool sorted[MAXN];
int hig[MAXN];

void dfs2(int u, int fa) {
    sons[u].clear();
    hig[u] = 1;
    for (int v : tree[u]) {
        if (v == fa) continue;
        dfs2(v, u);
        hig[u] = max(hig[u], hig[v] + 1);
        for (int w : sons[v]) sons[u].push_back(w);
        sons[u].push_back(v);
    }
}

const int N = 2005;
int vis[N][N];
bool comp[N][N];
int com[N][N];
bool sam[N][N];
int Tim = 0;

bool same(int, int);
bool compare(int, int);

bool same(int u, int v) {
    if (com[u][v] == Tim) return sam[u][v];
    if (hig[u] != hig[v]) return false;
    if (u == v) return true;
    if (sons[u].empty() && sons[v].empty()) {
        return true;
    } else if (sons[u].empty() || sons[v].empty()) {
        return false;
    } else if (sons[u].size() != sons[v].size()) {
        return false;
    }
    if (!sons[u].empty() && !sorted[u]) {
        sort(sons[u].begin(), sons[u].end(), compare);
        sorted[u] = true;
    }
    if (!sons[v].empty() && !sorted[v]) {
        sort(sons[v].begin(), sons[v].end(), compare);
        sorted[v] = true;
    }

    com[u][v] = Tim;
    for (int i = 0; i < sons[u].size(); ++i) {
        if (!same(sons[u][i], sons[v][i])) {
            return sam[u][v] = false;
        }
    }
    return sam[u][v] = true;
}

bool compare(int u, int v) {
    if (vis[u][v] == Tim) return comp[u][v];
    if (hig[u] != hig[v]) return hig[u] > hig[v];
    if (u == v) return false;
    if (sons[u].empty()) return false;
    if (sons[v].empty()) return true;

    vis[u][v] = Tim;
    int l = lca(u, v);
    if (l == u) return comp[u][v] = true;
    if (l == v) return comp[u][v] = false;

    if (!sons[u].empty() && !sorted[u]) {
        sort(sons[u].begin(), sons[u].end(), compare);
        sorted[u] = true;
    }
    if (!sons[v].empty() && !sorted[v]) {
        sort(sons[v].begin(), sons[v].end(), compare);
        sorted[v] = true;
    }

    for (int i = 0; i < min(sons[u].size(), sons[v].size()); ++i) {
        if (!same(sons[u][i], sons[v][i])) {
            return comp[u][v] = compare(sons[u][i], sons[v][i]);
        }
    }

    return comp[u][v] = sons[u].size() > sons[v].size();
}

void GetDep(int u, int fa) {
    for (int v : tree[u]) {
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        GetDep(v, u);
    }
}

int rt;
vector<int> getpath(int u, int v) {
    vector<int> ans;
    if (dep[u] > dep[v]) swap(u, v);
    if (dep[u] == 1 && u == v) {
        ans.push_back(u);
    } else if (dep[u] == 1) {
        ans.push_back(u);
        ans.push_back(v);
    } else if (u == v) {
        ans.push_back(u);
    } else {
        ans.push_back(u);
        ans.push_back(rt);
        ans.push_back(v);
    }
    return ans;
}

bool check(int x, int y, int r) {
    int rk;
    if (dep[x] == 1) {
        if (x == y) rk = 1;
        else rk = 2;
    } else {
        if (x == y) rk = 1;
        else if (y == rt) rk = 2;
        else rk = 3;
    }
    // cout << x << ' ' << y << ' ' << r << ' ' << rk << '\n';
    return rk <= r;
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c;
    cin >> c;
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    if (c == 1) {
        int MaxId = 1;
        for (int i = 2; i <= n; ++i) {
            if (tree[i].size() > tree[MaxId].size()) {
                MaxId = i;
            }
        }

        dep[MaxId] = 1;
        rt = MaxId;
        GetDep(rt, 0);

        cin >> m;
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;

            vector<int> X, Y;
            if (ox == 0) X.push_back(s);
            else X = getpath(s, t);

            if (oy == 0) Y.push_back(t);
            else Y = getpath(s, t);

            int ans = 0;
            for (int x : X) {
                for (int y : Y) {
                    // cout << x << ' ' << y << '\n';
                    if (check(x, y, r)) {
                        ++ans;
                    }
                }
            }

            cout << ans << '\n';
        }

        return 0;
    }

    dep[1] = 1;
    dfs(1, 0);

    cin >> m;
    while (m--) {
        ++Tim;
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (r == 1) {
            if (ox == 0 && oy == 0) cout << (s == t ? 1 : 0) << '\n';
            if (ox == 0 && oy == 1) cout << 1 << '\n';
            if (ox == 1 && oy == 0) cout << 1 << '\n';
            if (ox == 1 && oy == 1) cout << dist(s, t) << '\n';
        } else if (ox == 0 && oy == 0) {
            dfs(s, 0);
            dfs2(s, 0);
            int ans = 1;
            for (int i = 1; i <= n; ++i) {
                sorted[i] = false;
            }
            for (int i = 1; i <= n; ++i) {
                ans += compare(i, t);
            }
            cout << (ans <= r) << '\n';
        }
    }
}