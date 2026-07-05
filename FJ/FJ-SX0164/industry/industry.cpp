#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5, M = 2e3 + 5;
int c, n, u, v, m, s, t, ox, oy, r;
int f[M][M], fa[N], son[N], num[N], tr[N];
int d[N], g[N][25];
vector<int> e[N];
void dfs(int u, int father) {
    fa[u] = father;
    for (int v : e[u]) {
        if(v == father) continue;
        son[u] = 1;
        dfs(v, u);
    }
}
void ddfs(int u, int fat) {
    d[u] = d[fat] + 1;
    g[u][0] = fat;
    for (int i = 1; i <= 20; i++) g[u][i] = g[g[u][i - 1]][i - 1];
    for (int v : e[u]) {
        if(v == fat) continue;
        ddfs(v, u);
    }
}
int lca(int x, int y) {
    if(d[x] < d[y]) swap(x, y);
    for (int i = 20; i >= 0; i--) {
        if(d[g[x][i]] >= d[y]) x = g[x][i];
    } if(x == y) return x;
    for (int i = 20; i >= 0; i--) {
        if(g[x][i] != g[y][i]) x = g[x][i], y = g[y][i];
    } return g[x][0];
}
int dis(int x, int y) {
    return d[x] + d[y] - 2 * d[lca(x, y)] + 1;
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> n;
    for (int i = 1; i < n; i++) {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(c == 1) {
        cin >> m;
        int top = 0;
        for (int i = 1; i <= n; i++) {
            if((int)e[i].size() == n - 1) top = i;
        }
        while(m --) {
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) {
                if(s == t) cout << "1\n";
                else if(s == top && 2 <= r) cout << "1\n";
                else if(t == top && 2 <= r) cout << "1\n";
                else if(3 <= r) cout << "1\n";
                else cout << "0\n";
            } else if(ox == 0 && oy == 1) {
                if(s == t) cout << "1\n";
                else if(s == top) cout << (1 <= r) + (2 <= r) << '\n';
                else if(t == top) cout << (1 <= r) + (2 <= r) << '\n';
                else cout << (1 <= r) + (2 <= r) + (3 <= r) << '\n';
            } else if(ox == 1 && oy == 0) {
                if(s == t) cout << "1\n";
                else if(s == top) cout << (1 <= r) + (2 <= r) << '\n';
                else if(t == top) cout << (1 <= r) + (2 <= r) << '\n';
                else cout << (1 <= r) + (2 <= r) + (3 <= r) << '\n';
            } else {
                if(s == t) cout << "1\n";
                else if(s == top) cout << 2 * (1 <= r) + 2 * (2 <= r) << '\n';
                else if(t == top) cout << 2 * (1 <= r) + 2 * (2 <= r) << '\n';
                else cout << 3 * (1 <= r) + 4 * (2 <= r) + 2 * (3 <= r) << '\n';
            }
        } return 0;
    }
    if(c == 2) {
        ddfs(1, 0);
        cin >> m;
        while(m --) {
            cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) {
                if(s == t) cout << "1\n";
                else cout << "0\n";
            } else if(ox == 0 || oy == 0) cout << "1\n";
            else cout << dis(s, t) << '\n';
        }
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) fa[j] = son[j] = num[j] = tr[i] = 0;
        dfs(i, 0);
        queue<int> q;
        for (int j = 1; j <= n; j++) {
            if(!son[j]) q.push(j), f[i][j] = 1, num[1] ++;
        } while(!q.empty()) {
            int u = q.front(); q.pop();
            if(!fa[u]) continue;
            f[i][fa[u]] = max(f[i][fa[u]], f[i][u] + 1);
            q.push(fa[u]);
        }
        int o = 0;
        for (int j = 1; j <= n; j++) num[f[i][j]] ++;
        for (int j = n; j >= 1; j--) tr[j] = o + 1, o += num[j];
        for (int j = 1; j <= n; j++) f[i][j] = tr[f[i][j]];
    }
    cin >> m;
    while(m --) {
        cin >> s >> t >> ox >> oy >> r;
        if(f[s][t] <= r) cout << "1\n";
        else cout << "0\n";
    }
    return 0;
}
