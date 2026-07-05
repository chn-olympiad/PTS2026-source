#include <bits/stdc++.h>
using namespace std;
vector<int> e[300005]; int fa[300005][20], dep[300005], rk[2005][2005]; int sum[2005], cnt[2005];
void dfs(int now, int _fa) {
    fa[now][0] = _fa; dep[now] = dep[_fa] + 1;
    for(auto x : e[now]) if(x != _fa) dfs(x, now);
} int lca(int u, int v) {
    if(dep[u] < dep[v]) swap(u, v);
    for(int i = 19;i >= 0;i--)
        if(dep[fa[u][i]] >= dep[v]) u = fa[u][i];
    if(u == v) return u;
    for(int i = 19;i >= 0;i--)
        if(fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
    return fa[u][0];  
} int dis(int u, int v) {
    return dep[u] + dep[v] - 2 * dep[lca(u, v)];
} void dfs2(int u, int f) {
    sum[u] = 1; cnt[u] = 0;
    for(auto x : e[u]) if(x != f) dfs2(x, u), sum[u] += sum[x], cnt[u]++;
} struct node {
    int s; int id;
    bool operator < (const node& y) const {
        return (s != y.s ? s > y.s : cnt[id] > cnt[y.id]);
    }
} a[2005]; int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int C, n; cin >> C >> n;
    for(int i = 1, u, v;i < n;i++)
        cin >> u >> v,
        e[u].push_back(v), e[v].push_back(u);
    int m; cin >> m;
    if(C == 2) {
        dfs(1, 0);
        for(int i = 1;i <= 19;i++)
            for(int j = 1;j <= n;j++)
                fa[j][i] = fa[fa[j][i-1]][i-1];
        while(m--) {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if(ox == 0 && oy == 0) cout << (s == t) << endl;
            else if((ox + oy) == 1) cout << 1 << endl;
            else cout << dis(s, t) + 1 << endl;
        }
    } else {
        for(int r = 1;r <= n;r++) {
            dfs2(r, 0); 
            for(int i = 1;i <= n;i++) a[i].id = i, a[i].s = sum[i];
            sort(a+1, a+n+1); int now = 0;
            for(int i = 1;i <= n;i++) {
                if(i == 1 || a[i].s != a[i-1].s || cnt[a[i].id] != cnt[a[i-1].id]) rk[r][a[i].id] = ++now;
                else rk[r][a[i].id] = rk[r][a[i-1].id], ++now;
            }
            // if(r == 16) for(int i = 1;i <= n;i++) cout << rk[r][i] << " \n"[i == n];
        } while(m--) {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            cout << (rk[s][t] <= r) << endl;
        }
    }
    return 0;
}