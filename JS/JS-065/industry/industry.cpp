#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5, M = N << 1 | 1, K = 21;
int c, n, m, dep[N], f[N][K], siz[N], depth[N];
int h[N], e[M], ne[M], idx;
void add(int a, int b) {e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;}
void dfs_pre(int u, int fa) {
    siz[u] = 1, f[u][0] = fa, dep[u] = dep[fa] + 1, depth[u] = 1;
    for (int i = 1; i < K; i ++ ) f[u][i] = f[f[u][i - 1]][i - 1];
    for (int i = h[u]; ~i; i = ne[i]) {
        int j = e[i];
        if (j == fa) continue;
        dfs_pre(j, u);
        siz[u] += siz[j];
        depth[u] = max(depth[u], depth[j] + 1);
    }
}
int LCA(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int i = K - 1; i >= 0; i -- ) 
        if (dep[f[a][i]] >= dep[b]) a = f[a][i];
    if (a == b) return a;
    for (int i = K - 1; i >= 0; i -- ) 
        if (f[a][i] != f[b][i]) a = f[a][i], b = f[b][i];
    return f[a][0];
}
int dist(int a, int b) {
    int lca = LCA(a, b);
    // cout << a << ' ' << b << ' ' << lca << '\n';
    return dep[a] + dep[b] - dep[lca] * 2 + 1;
}
void solve_A() {
    int core;
    for (int i = 1; i <= n; i ++ )
        if (ne[h[i]] != -1) core = i;
    while (m -- ) {
        int s, t, ox, oy, r, ans = 0;
        cin >> s >> t >> ox >> oy >> r;
        if (r >= 1) {
            if (ox == 0 && oy == 0 && s != t) ;
            else ans ++ ;
            if ((ox == 0 && s != core) || (ox == 1 && (s != core || t != core))) {
                if ((oy == 0 && t == core) || (oy == 1 && s != t) || (oy == 1 && s == core && t == core)) ans ++;
            }
        }
        if (r >= 2) {
            if ((ox == 0 && s == core) || (ox == 1 && s != t) || (ox == 1 && s == core && t == core)) {
                if (oy == 0) ans ++ ;
                else ans += dist(s, t);
            }
            if ((ox == 0 && s != core) || (ox == 1 && (s != core || t != core))) {
                int mul = 1;
                if (ox == 1 && s != t && s != core && t != core) mul = 2;
                if ((oy == 0 && t == core) || (oy == 1 && s != t) || (oy == 1 && s == core && t == core)) ans += mul;
            }
        }cout << ans << '\n';
    }
}
void solve_B() {
    dfs_pre(1, 0);
    // for (int i = 1; i <= n; i ++ ) {
    //     for (int j = 0; j < K; j ++ ) cout << f[i][j] << ' ';
    //     cout << '\n';
    // }
    while (m -- ) {
        int s, t, ox, oy, r, ans = 0;
        cin >> s >> t >> ox >> oy >> r;
        if (ox == 1 && oy == 1) {
            ans = dist(s, t);
        } else if (ox == 0 && oy == 0) {
            if (s == t) ans = 1;
        } else ans = 1;
        cout << ans << '\n';
    }
}
void solve_C(){
    while (m -- ) {
        int s, t, ox, oy, r, ans;
        cin >> s >> t >> ox >> oy >> r;
        if (s == t) ans = 0;
        else {
            ans = 0;
            int tmp = e[h[s]], fl = 0;
            for (int i = h[s]; ~i; i = ne[i]) {
                int j = e[i];
                if (j == t) fl = 1;
                if (depth[j] > depth[tmp] || (depth[j] == depth[tmp] && siz[j] > siz[tmp])) tmp = j;
            }
            if (fl && tmp == t) ans = 1;
        } cout << ans << '\n';
    }
}
int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    memset(h, -1, sizeof h);
    cin >> c >> n;
    for (int i = 1; i < n; i ++ ) {
        int a, b; cin >> a >> b;
        add(a, b), add(b, a);
    } cin >> m;
    if (c == 1) solve_A();
    else if (c == 2) solve_B();
    else if (c == 3 || c == 4) solve_C();
    return 0;
}
/*
OK, it's time to start writing article.
*/