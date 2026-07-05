#include <bits/stdc++.h>
#define int long long
using namespace std;
bool Mbeg;
typedef long long i64;
typedef unsigned long long u64;
const int N(1e5 + 5);
int n, m;
vector<int> G[N];
struct Ask {
    int x, y, ox, oy, r, id;
} Q[N];
namespace C1 {
    void solve() {
        int rt = 1;
        while (rt < n && G[rt].size() == 1) rt++;
        for (int i = 1; i <= m; i++) {
            auto &[x, y, ox, oy, r, id] = Q[i];
            vector<int> l(0);
            if (x == y) l.push_back(x);
            else {
                l.push_back(x);
                l.push_back(y);
                l.push_back(rt);
                sort(l.begin(), l.end());
                l.erase(unique(l.begin(), l.end()), l.end());
            }
            vector<int> lx = ox ? l : vector<int>{x};
            vector<int> ly = oy ? l : vector<int>{y};
            int ans = 0;
            for (auto &X: lx) {
                for (auto &Y: ly) {
                    int val = 0;
                    if (X == rt) val = Y == rt ? 1 : 2;
                    else {
                        if (X == Y) val = 1;
                        else if (Y == rt) val = 2;
                        else val = 3;
                    }
                    ans += val <= r;
                }
            }
            cout << ans << '\n';
        }
    }
}
namespace C2 {
    int fa[N][20], dep[N];
    void dfs(int u, int f=0) {
        for (int i = 1; i < 20; i++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
        for (auto &v: G[u]) {
            if (v == f) continue;
            fa[v][0] = u;
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
    }
    int lca(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y);
        for (int i = 19; ~i; i--) {
            if (dep[fa[x][i]] >= dep[y])
                x = fa[x][i];
        }
        if (x == y) return x;
        for (int i = 19; ~i; i--)
            if (fa[x][i] != fa[y][i])
                x = fa[x][i],
                y = fa[y][i];
        return fa[x][0];
    }
    void solve() {
        dfs(1);
        for (int i = 1; i <= m; i++) {
            auto &[x, y, ox, oy, r, id] = Q[i];
            int lc = lca(x, y);
            int len = dep[x] + dep[y] - 2 * dep[lc] + 1;
            if (ox == 1 && oy == 1) cout << len << "\n";
            else if (ox == 1 || oy == 1) cout << "1\n";
            else cout << (x == y) << '\n';
        }
    }
}
namespace C58 {
    vector<int> sx[2005];
    bitset<2005> CMP[2005], vis[2005];
    int rt;
    static inline bool cmp(int x, int y) {
        if (vis[x][y]) return CMP[x][y];
        vis[x][y] = vis[y][x] = 1;
        int minl = min(sx[x].size(), sx[y].size());
        for (int i = 0; i < minl; i++) {
            if (cmp(sx[x][i], sx[y][i])) return CMP[x][y] = 1, CMP[y][x] = 0, 1;
        }
        CMP[x][y] = (sx[x].size() > sx[y].size());
        CMP[y][x] = (sx[y].size() > sx[x].size());
        return CMP[x][y];
    }
    static inline void dfs(int u, int f=0) {
        for (auto &v: G[u]) {
            if (v == f) continue;
            dfs(v, u);
            sx[u].emplace_back(v);
        }
        for (auto &v: G[u]) {
            if (v == f) continue;
            for (auto &vv: sx[v]) sx[u].emplace_back(vv);
        }
        sort(sx[u].begin(), sx[u].end(), cmp);
    }
    int ans[2005];
    void solve() {
        sort(Q + 1, Q + m + 1, [](Ask x, Ask y){return x.x<y.x;});
        for (int i = 1, j = 1; i <= n; i++) {
            if (j <= m && Q[j].x == i) {
                rt = i;
                for (int k = 1; k <= n; k++) sx[k].clear(), vis[k] = 0;
                dfs(rt, 0);
                while (j <= m && Q[j].x == i) {
                    int rk = 1;
                    for (int z = 1; z <= n; z++) rk += cmp(z, Q[j].y);
                    ans[Q[j].id] = rk <= Q[j].r;
                    j++;
                }
            }
        }
        for (int i = 1; i <= m; i++) cout << ans[i] << '\n';
    }
}
void work(int kase, int tid) {
    cin >> n;
    for (int i = 1; i <= n; i++) G[i].clear();
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        G[x].emplace_back(y);
        G[y].emplace_back(x);
    }
    cin >> m;
    for (int i = 1; i <= m; i++) {
        auto &[x, y, ox, oy, r, id] = Q[i];
        id = i;
        cin >> x >> y >> ox >> oy >> r;
    }
    if (kase == 1) return C1::solve();
    if (kase == 2) return C2::solve();
    if (5 <= kase && kase <= 8) return C58::solve();
}
bool Med;
signed main() {
    size_t mem = &Med-&Mbeg;
    assert(mem < 1024*1024ull*1024);
    cerr << mem*1.0/1024/1024 << " MB\n";
    cin.tie(0), cout.tie(0)->sync_with_stdio(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c, T=1;
    cin >> c;
    clock_t bg = clock();
    for (int i = 1; i <= T; i++) work(c, i);
    cerr << (clock()-bg)*1.0/CLOCKS_PER_SEC << "s\n";
    return 0;
}
