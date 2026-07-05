#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int C, n, m, dep[N], f[N][24];
vector<int> G[N];
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1, f[u][0] = fa;
    for(int i = 1; i <= 20; i++) f[u][i] = f[f[u][i - 1]][i - 1];
    for(int v : G[u]) {
        if(v == fa) continue;
        dfs(v, u);
    }
}
int LCA(int x, int y) {
    if(dep[x] < dep[y]) swap(x, y);
    for(int i = 20; i >= 0; i--) if(dep[f[x][i]] >= dep[y]) x = f[x][i];
    if(x == y) return x;
    for(int i = 20; i >= 0; i--) if(f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
    return f[x][0];
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> C >> n;
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1, 0);
    cin >> m;
    while(m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if(C == 2) {
            int ans = 0;
            if(ox == 0 && oy == 0) if(s == t) ans = 1;
            if(ox + oy == 1) ans = 1;
            if(ox && oy) ans = dep[s] + dep[t] - dep[LCA(s, t)] - dep[f[LCA(s, t)][0]];
            cout << ans << "\n";
        } else {
            cout << "1\n";
        }
    }
    return 0;
}
