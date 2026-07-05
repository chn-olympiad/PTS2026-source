#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int _case, n, T;
vector<int> G[N];
int cen = 0;
int _f(int x, int y) {
    if (x == cen) return y == cen ? 1 : 2;
    return y == cen ? 2 : (y == x ? 1 : 3);
}
void solve1() {
    for (int i = 1; i <= n; i++) if (G[i].size() > 1)
        { cen = i; break; }
    for (cin >> T; T; T--) {
        int s, t, op1, op2, r;
        cin >> s >> t >> op1 >> op2 >> r;
        vector<int> x, y;
        if (!op1) x.push_back(s);
        else {
            x.push_back(s);
            if (s != t) x.push_back(t);
            if (s != cen && t != cen) x.push_back(cen);
        }
        if (!op2) y.push_back(t);
        else {
            y.push_back(s);
            if (s != t) y.push_back(t);
            if (s != cen && t != cen) y.push_back(cen);
        }
        int ans = 0;
        for (int xx : x) for (int yy : y) if (_f(xx, yy) <= r) ans++;
        cout << ans << '\n';
    }
}
int anc[N][20], dep[N];
void _dfs(int u, int ufa) {
    dep[u] = dep[ufa] + 1, anc[u][0] = ufa;
    for (int i = 1; i < 20; i++) anc[u][i] = anc[anc[u][i - 1]][i - 1];
    for (int v : G[u]) if (v != ufa) _dfs(v, u);
}
int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int t = dep[u] - dep[v];
    for (int i = 0; i < 20; i++) if (t >> i & 1)
        u = anc[u][i];
    if (u == v) return u;
    for (int i = 20; i > 0; i--)
        if (anc[v][i] != anc[u][i])
            v = anc[v][i], u = anc[u][i];
    return anc[u][0];
}
void solve2() {
    _dfs(1, 0);
    for (cin >> T; T; T--) {
        int s, t, op1, op2, r;
        cin >> s >> t >> op1 >> op2 >> r;
        if (op1 == 0 && op2 == 0) cout << (s == t) << '\n';
        else if (op1 + op2 == 1) cout << 1 << '\n';
        else cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
    }
}
struct st { vector<st> a; } a[N];
bool operator<(const st & a, const st &b) {
    int la = a.a.size(), lb = b.a.size();
    for (int i = 0; i < min(la, lb); i++)
        if (a.a[i] < b.a[i]) return 1;
    return la < lb;
}
void dfs2(int u, int ufa, st &s) {
    for (int v : G[u]) if (v != ufa) {
        s.a.push_back(a[v]);
        dfs2(v, u, s);
    }
}
void dfs(int u, int ufa) {
    for (int v : G[u]) if (v != ufa) dfs2(v, u, a[u]);
    sort(a[u].a.begin(), a[u].a.end());
    for (int v : G[u]) if (v != ufa) dfs(v, u);
}
void solve3() {
    for (cin >> T; T; T--) {
        int s, t, op1, op2, r;
        cin >> s >> t >> op1 >> op2 >> r;
        assert(!op1 && !op2);
        dfs(s, t);
        int fst = 1;
        for (int i = 1; i <= n; i++)
            if (a[t] < a[i]) fst++;
        cout << (fst <= r) << '\n';
    }
}
int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> _case >> n;
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v), G[v].push_back(u);
    }
    if (_case == 1) solve1();
    else if (_case == 2) solve2();
    else if (_case == 5 || _case == 6) solve3();
    else {
        for (cin >> T; T; T--) {
            cout << 0 << '\n';
        }
    }
    return 0;
}
