#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 1e5 + 10;

int c, n, m, dep[N], fa[N][20];
vector<int> g[N];

void dfs(int u, int f) {
    fa[u][0] = f, dep[u] = dep[f] + 1;
    for (int v : g[u]) if (v != f) dfs(v, u);
}

int Lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    int d = dep[x] - dep[y];
    for (int i = 0; i < 20; i++) {
        if (d & (1 << i)) x = fa[x][i];
    }
    if (x == y) return x;
    for (int i = 19; i >= 0; i--) {
        if (fa[x][i] != fa[y][i]) {
            x = fa[x][i], y = fa[y][i];
        }
    }
    return fa[x][0];
}

int Dis(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[Lca(x, y)] + 1;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }
    if (c == 1) {
        int rt = 0;
        for (int i = 1; i <= n; i++) if (g[i].size() == n - 1) rt = i;

        cin >> m;
        while (m--) {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if (!ox && !oy) {
                cout << (t == rt ? r >= 2 - (s == rt) : r >= 3 - (s == rt)) << '\n';
            } else if (ox && !oy) {
                int cnt = 0;
                if (s == rt && t == rt) cnt = r >= 1;
                else if (s == rt && t != rt) cnt = (r >= 1) + (r >= 2);
                else if (s != rt && t == rt) cnt = (r >= 1) + (r >= 2);
                else cnt = (r >= 1) + (r >= 2) + (r >= 3);
                cout << cnt << '\n';
            } else if (!ox && oy) {
                int cnt = 0;
                if (s == rt && t == rt) cnt = r >= 1;
                else if (s == rt && t != rt) cnt = (r >= 1) + (r >= 2);
                else if (s != rt && t == rt) cnt = (r >= 1) + (r >= 2);
                else cnt = (r >= 1) + (r >= 2) + (r >= 3);
                cout << cnt << '\n';
            } else {
                int cnt = 0;
                if (s == rt && t == rt) cnt = r >= 1;
                else if (s == rt && t != rt) cnt = (r >= 1) * 2 + (r >= 2) * 2;
                else if (s != rt && t == rt) cnt = (r >= 1) * 2 + (r >= 2) * 2;
                else cnt = (r >= 1) * 3 + (r >= 2) * 4 + (r >= 3) * 2;
                cout << cnt << '\n';
            }
        }       
    } else if (c == 2) {
        dfs(1, 0), cin >> m;
        for (int i = 1; i < 20; i++) {
            for (int j = 1; j <= n; j++) fa[j][i] = fa[fa[j][i - 1]][i - 1];
        }
        while (m--) {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if (ox && oy) cout << Dis(s, t) << '\n';
            else if (!ox && !oy) cout << (s == t) << '\n';
            else cout << "1\n";
        } 
    }
    return 0;
}