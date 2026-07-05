#include <bits/stdc++.h>
//#define int long long
#define pb push_back
#define pf push_front
#define ppb pop_back
#define ppf pop_front
#define pii pair<int, int>
#define pdd pair<double, double>
#define mod 998244353
#define Mod 1000000007
#define inf INT_MAX
#define INF 0x3f3f3f3f
#define LL long long
#define ULL unsigned long long
using namespace std;
const int N = 1e5 + 10;
int n, m, cas, idx;
int siz[N], fa[N], dep[N], top[N], son[N], dfn[N];
vector<int> e[N];
void solve1() {
    int rt = 0;
    for (int i = 1; i <= n; i++) if (e[i].size() == n - 1) rt = i;
    while (m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (ox == 0 && oy == 0) {
            if (s == t) cout << "1\n";
            else if (s != rt && t != rt) cout << (r <  3 ? 0 : 1) << '\n';
            else cout << (r == 1 ? 0 : 1) << '\n';
        } else if (ox ^ oy == 1) {
            if (s == t) cout << "1\n";
            else if (s != rt && t != rt) {
                if (r == 1) cout << "1\n";
                else if (r == 2) cout << "2\n";
                else cout << "3\n";
            } else cout << (r == 1 ? 1 : 2) << '\n';
        } else {
            if (s == t) cout << "1\n";
            else if (s != rt && t != rt) {
                if (r == 1) cout << "3\n";
                else if (r == 2) cout << "7\n";
                else cout << "9\n";
            } else cout << (r == 1 ? 2 : 4) << '\n';
        }
    }
}
void dfs1(int u) {
    siz[u] = 1;
    for (auto v : e[u]) {
        if (dep[v]) continue;
        dep[v] = dep[u] + 1, fa[v] = u;
        dfs1(v), siz[u] += siz[v];
        if (siz[v] > siz[son[u]]) son[u] = v;
    }
}
void dfs2(int u, int x) {
    top[u] = x, dfn[u] = ++idx;
    if (son[u]) dfs2(son[u], x);
    for (auto v : e[u])
        if (v != fa[u] && v != son[u])
            dfs2(v, v);
}
int lca(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    return dep[x] < dep[y] ? x : y;
}
void solve2() {
    dep[1] = 1, dfs1(1), dfs2(1, 1);
    while (m--) {
        int x, y, ox, oy, r;
        cin >> x >> y >> ox >> oy >> r;
        if (ox & oy) {
            int LCA = lca(x, y);
            int dis = dep[x] + dep[y] - (dep[LCA] << 1) + 1;
            cout << dis << '\n';
        } else if ((!(ox | oy)) && (x != y)) cout << "0\n";
        else cout << "1\n";
    }
}
void solve34() {
    dep[1] = 1, dfs1(1), dfs2(1, 1);
    while (m--) {
        int x, y, ox, oy, r;
        cin >> x >> y >> ox >> oy >> r;
        if (x == y) cout << "1\n";
        else {
            int LCA = lca(x, y);
            int dis = dep[x] + dep[y] - (dep[LCA] << 1) + 1;
            cout << (dis == 2 ? 1 : 0) << '\n';
        }
    }
}
int get(int x) {
    int t = x, tmp = 0;
    while (t) tmp++, t /= 10;
    int f = 1;
    for (int i = 1; i <= tmp; i++) f *= 10;
    return f + x;
}
void dfs(int u, int fa) {
    siz[u] = 1;
    for (auto v : e[u]) {
        if (v == fa) continue;
        dfs(v, u), siz[u] += siz[v];
    }
}
void solve56() {
    while (m--) {
        int x, y, ox, oy, r;
        cin >> x >> y >> ox >> oy >> r;
        dfs(x, 0);
        int ans = 1;
        for (int i = 1; i <= n; i++) if (siz[i] > siz[y]) ans++;
        cout << (ans <= r) << '\n';
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        e[u].pb(v), e[v].pb(u);
    }
    cin >> m;
    if (cas == 1) solve1();
    if (cas == 2) solve2();
    if (cas == 3 || cas == 4) solve34();
    if (cas == 5 || cas == 6) solve56();
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> cas;
    while (T--) solve();
    return 0;
}
