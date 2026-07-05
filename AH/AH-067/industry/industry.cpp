#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read() {
    int f = 1, x = 0; char ch = getchar();
    while (!isdigit(ch)) { if (ch == '-') f = -1; ch = getchar(); }
    while (isdigit(ch)) x = x * 10 + ch - '0', ch = getchar();
    return x * f;
}
const int N = 1e5 + 55;
int c, n, m, s, t, ox, oy, r;
int dep[N], top[N], wkid[N], siz[N], ff[N];
vector<int> to[N];
void dfs1(int u, int fa, int d) {
    dep[u] = d, siz[u] = 1, ff[u] = fa;
    for (int v : to[u])
        if (v != fa) {
            dfs1(v, u, d + 1);
            siz[u] += siz[v];
            if (siz[v] > siz[wkid[u]]) wkid[u] = v;
        }
}
void dfs2(int u, int fa, int Top) {
    top[u] = Top;
    if (wkid[u] == 0) return;
    dfs2(wkid[u], u, Top);
    for (int v : to[u])
        if (v != fa && v != wkid[u])
            dfs2(v, u, v);
}
int LCA(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] > dep[top[y]]) swap(x, y);
        y = ff[top[y]];
    }
    return dep[x] > dep[y] ? y : x;
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    c = read(), n = read();
    for (int i = 1;i < n;i++) {
        int u = read(), v = read();
        to[u].push_back(v);
        to[v].push_back(u);
    }
    dfs1(1, 0, 1);
    dfs2(1, 0, 1);
    m = read();
    while (m--) {
        s = read(), t = read();
        ox = read(), oy = read(), r = read();
        //if (r == 1) {
            if (ox == 0 && oy == 0) cout << (s == t) << "\n";
            else if ((ox + oy) == 1) cout << "1\n";
            else cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << "\n";
        //} else {

        //}
    }
    return 0;
}
