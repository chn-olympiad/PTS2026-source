#include <bits/stdc++.h>
using namespace std;
namespace solve1 {
    const int N = 1e5 + 5; 
    int d[N]; 
    void main() {
        int n; cin >> n; 
        for (int i = 1, u, v; i < n; i++) 
            cin >> u >> v, d[u]++, d[v]++;
        int id = 0;
        for (int i = 1; i <= n; i++)
            if (d[i] == n - 1) id = i;
        int q; cin >> q; int cnt = 0;
        while (q--) {
            int s, t, ox, oy, r; 
            cin >> s >> t >> ox >> oy >> r;
            vector <int> X, Y;
            if (ox == 1 && s ^ t) {
                X.push_back(s), X.push_back(t);
                if (d[s] == 1 && d[t] == 1) X.push_back(id);
            } else X.push_back(s);
            if (oy == 1 && s ^ t) {
                Y.push_back(s), Y.push_back(t);
                if (d[s] == 1 && d[t] == 1) Y.push_back(id);
            } else Y.push_back(t);
            r = min(r, 3); int ans = 0; 
            for (auto i : X)
                for (auto j : Y) {    
                    if (i == id) ans += r >= 2 || j == id;
                    else {
                        if (r == 3) ans++;
                        else if (r == 2) ans += j == id || j ==i;
                        else ans += j == i; 
                    }
                }
            cout << ans << '\n';
        }
    }
}
namespace solve2 {
    const int N = 1e5 + 5, M = 20;
    vector <int> p[N];
    int f[N][M], dfn[N], ts, d[N]; 
    void dfs(int k, int fa) {
        f[dfn[k] = ++ts][0] = fa, d[k] = d[fa] + 1;
        for (auto i : p[k])
            if (i ^ fa) dfs(i, k);
    }
    inline int chmax(int x, int y) {
        return dfn[x] < dfn[y] ? x : y; 
    }
    inline int lca(int x, int y) {
        if (x == y) return x; x = dfn[x], y = dfn[y];
        if (x > y) swap(x, y); int k = __lg(y - x);
        return chmax(f[x + 1][k], f[y - (1 << k) + 1][k]);
    }
    inline int dis(int x, int y) {
        return d[x] + d[y] - 2 * d[lca(x, y)] + 1; 
    }
    void main() {
        int n; cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v; cin >> u >> v;
            p[u].push_back(v);
            p[v].push_back(u);
        }
        dfs(1, 0);
        for (int j = 1; j < M; j++)
            for (int i = 1; i + (1 << j) - 1 <= n; i++)
                f[i][j] = chmax(f[i][j - 1], f[i + (1 << j - 1)][j - 1]);
        int q, cnt =0; cin >> q;
        while (q--) {
            int s, t, ox, oy, r; cnt++; 
            cin >> s >> t >> ox >> oy >> r;
            if (ox && oy) cout << dis(s, t) << '\n';
            else if (ox || oy) cout << "1\n";
            else cout << (s == t) << '\n'; 
        }
    }
}
namespace solve3 {
    const int N = 105;
    const int INF = 0x3f3f3f3f; 
    vector <int> p[N], g[N][N];
    int n, f[N][N][N], o;
    inline int cp(int x, int y) {
        if (f[o][x][y] != INF) return f[o][x][y];
        int n = g[o][x].size(), m = g[o][y].size(); 
        for (int i = 0; i < min(n, m); i++) {
            int t = cp(g[o][x][i], g[o][y][i]);
            if (t) return f[o][x][y] = t;
        }
        return f[o][x][y] = n == m ? 0 : n < m ? -1 : 1; 
    }
    bool cmp(int x, int y) { return cp(x, y) == 1; }
    void dfs(int k, int fa) {
        for (auto i : p[k])
            if (i ^ fa) dfs(i, k), g[o][k].push_back(i);
        sort(g[o][k].begin(), g[o][k].end(), cmp);
    }
    struct Tree {
        int rt, a[N], rk[N];        
        void init(int r) {
            memset(f[r], 0x3f, sizeof(f[r])); o = r, dfs(r, 0); 
            for (int i = 1; i <= n; i++) a[i] = i; 
            sort(a + 1, a + 1 + n, cmp); rk[a[1]] = 1; 
            for (int i = 2; i <= n; i++) 
                rk[a[i]] = (!cp(a[i - 1], a[i]) ? rk[a[i - 1]] : i);
        }
    } T[N]; 
    void main() {
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v; cin >> u >> v;
            p[u].push_back(v), p[v].push_back(u); 
        }
        for (int i = 1; i <= n; i++) T[i].init(i);
        int q; cin >> q;
        while (q--) {
            int s, t, ox, oy, r;  
            cin >> s >> t >> ox >> oy >> r;
            cout << (T[s].rk[t] <= r) << '\n';
        }
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout); 
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int c; cin >> c;
    if (c == 1) solve1::main(); 
    else if (c == 2) solve2::main();
    else solve3::main();  
    return 0; 
}