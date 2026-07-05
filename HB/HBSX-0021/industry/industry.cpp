#include <bits/stdc++.h>
#define loop(i, a, b) for(int i = (a) ; i <= (b) ; i++)
#define rloop(i, a, b) for(int i = (a) ; i >= (b) ; i--)
#define chkmax(a, b) (a = max(a, b))
#define chkmin(a, b) (b = min(a, b))
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 1e5 + 5;
int n, m;
vector<int> a[N];
namespace subtask1 {
    int rt, ans = 0;
    int query(int x, int y) {
        if(x == y) return 1;
        if(x == rt) return 2;
        else {
            if(y == rt) return 2;
            else return 3;
        }
    }
    void update(int x, int y, int r) {
        if(query(x, y) <= r) ans++;
    }
    void solve() {
        loop(i, 1, n) if(a[i].size() == n - 1) rt = i;
        while(m--) {
            ans = 0;
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) update(s, t, r);
            else if(ox == 0 && oy == 1) {
                if(t == s) {
                    update(s, t, r);
                } else if(t == rt) {
                    update(s, s, r);
                    update(s, t, r);
                } else {
                    update(s, s, r);
                    update(s, rt, r);
                    update(s, t, r);
                }
            } else if(ox == 1 && oy == 0) {
                swap(s, t);
                if(t == s) {
                    update(s, t, r);
                } else if(t == rt) {
                    update(s, s, r);
                    update(s, t, r);
                } else {
                    update(s, s, r);
                    update(s, rt, r);
                    update(s, t, r);
                }
            } else {
                if(s == t) {
                    update(s, t, r);
                } else if(s == rt || t == rt) {
                    update(s, s, r);
                    update(s, t, r);
                    update(t, s, r);
                    update(t, t, r);
                } else {
                    update(s, s, r);
                    update(s, rt, r);
                    update(s, t, r);
                    update(rt, s, r);
                    update(rt, rt, r);
                    update(rt, t, r);
                    update(t, s, r);
                    update(t, rt, r);
                    update(t, t, r);
                }
            }
            cout << ans << '\n';
        }
    }
}
namespace subtask2 {
    const int logN = 18;
    int dfn[N], dep[N], fa[N][logN], tot;
    void dfs(int u, int f) {
        dfn[u] = ++tot;
        dep[u] = dep[f] + 1;
        fa[u][0] = f;
        loop(i, 1, logN - 1) fa[u][i] = fa[fa[u][i - 1]][i - 1];
        for(int v : a[u]) {
            if(v == f) continue;
            dfs(v, u);
        }
    }
    int lca(int u, int v) {
        if(u == v) return u;
        if(dfn[u] > dfn[v]) swap(u, v);
        rloop(i, logN - 1, 0) if(dfn[fa[v][i]] > dfn[u]) v = fa[v][i];
        return fa[v][0];
    }
    int dist(int u, int v) {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }
    void solve() {
        dfs(1, 0);
        while(m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 & oy == 0) {
                if(s == t) {
                    cout << 1 << '\n';
                } else {
                    cout << 0 << '\n';
                }
            } else if(ox == 0 && oy == 1) {
                cout << 1 << '\n';
            } else if(ox == 1 && oy == 0) {
                cout << 1 << '\n';
            } else {
                cout << dist(s, t) + 1 << '\n';
            }
        }
    }
}
void solve(int id) {
    cin >> n;
    loop(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        a[u].push_back(v), a[v].push_back(u);
    }
    cin >> m;
    if(id == 1) subtask1::solve();
    else if(id == 2) subtask2::solve();
    else subtask2::solve();
}
signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int id; cin >> id;
    solve(id);
    return 0;
}