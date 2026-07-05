#include <bits/stdc++.h>
#define pii pair<int, int>
using namespace std;
const int N = 200200, M = 20;
int n, m, ic, tot;
vector<int> to[N];
vector<pii> son[N][2];
int len[N][2], id[N][2], fa[N], dfn[N], sz[N], nw, cnt[N], dep[N], ffa[N][M];
pii nd[N];
void dfs(int u) {
    len[u][0] = sz[u] = 1, dfn[u] = ++nw;
    for (int v : to[u]) if (v != fa[u]) {
        ffa[v][0] = u;
        for (int i = 1; i < M; ++i) ffa[v][i] = ffa[ffa[v][i - 1]][i - 1];
        dep[v] = dep[u] + 1, fa[v] = u, son[u][0].emplace_back(v, 0), dfs(v);
        len[u][0] = max(len[u][0], len[v][0] + 1), sz[u] += sz[v];
    }
    return;
}
int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = M - 1; i >= 0; --i) if (dep[ffa[u][i]] >= dep[v]) u = ffa[u][i];
    if (u == v) return u;
    for (int i = M - 1; i >= 0; --i) if (ffa[u][i] != ffa[v][i]) u = ffa[u][i], v = ffa[v][i];
    return ffa[u][0];
}
void dfss(int u) {
    for (int v : to[u]) if (v != fa[u]) {
        len[v][1] = 1;
        for (int w : to[u]) if (w != fa[u] && w != v) {
            son[v][1].emplace_back(w, 0), len[v][1] = max(len[v][1], len[w][0] + 1);
        }
        if (u != 1) son[v][1].emplace_back(u, 1), len[v][1] = max(len[v][1], len[u][1] + 1);
    }
    for (int v : to[u]) if (v != fa[u]) dfss(v);
}
int cmp(int a, int b, int c, int d) {
    int p = son[a][b].size(), q = son[c][d].size();
    for (int i = 0; i < min(p, q); ++i) {
        int u = id[son[a][b][i].first][son[a][b][i].second], v = id[son[c][d][i].first][son[c][d][i].second];
        if (u != v) return u < v;
    }
    if (p == q) return -1;
    return p < q;
}
bool checkanc(int x, int y) {
    return dfn[x] < dfn[y] && dfn[y] + sz[y] <= dfn[x] + sz[x];
}
int qryoo(int x, int y, int rt) {
    if (x == y) return 1;
    if (x == rt) return 2;
    return y == rt ? 2 : 3;
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d%d", &ic, &n);
    for (int i = 1, u, v; i < n; ++i) scanf("%d%d", &u, &v), to[u].emplace_back(v), to[v].emplace_back(u);
    scanf("%d", &m);
    if (ic == 1) {
        int rt = 0;
        for (int i = 1; i <= n; ++i) if (!rt || to[i].size() > to[rt].size()) rt = i;
        for (int _ = 1, s, t, ox, oy, lmt; _ <=m; ++_) {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &lmt);
            vector<int> cx, cy; cx.emplace_back(s), cy.emplace_back(t);
            if (ox) {
                if (s != t) cx.emplace_back(t);
                if (s != rt && t != rt) cx.emplace_back(rt);
            }
            if (oy) {
                if (s != t) cy.emplace_back(s);
                if (s != rt && t != rt) cy.emplace_back(rt);
            }
            int sm = 0;
            for (int x : cx) for (int y : cy) sm += qryoo(x, y, rt) <= lmt;
            printf("%d\n", sm);
        }
        return 0;
    }
    dep[1] = 1, dfs(1), dfss(1);
    if (ic == 2) {
        for (int _ = 1, s, t, ox, oy, lmt; _ <=m; ++_) {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &lmt);
            if (ox == 0 && oy == 0) printf("%d\n", s == t);
            else if (ox == 0 || oy == 0) puts("1");
            else printf("%d\n", dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1);
        }
        return 0;
    }
    for (int i = 1; i <= n; ++i) nd[++tot] = pii(i, 0);
    for (int i = 2; i <= n; ++i) nd[++tot] = pii(i, 1);
    sort(nd + 1, nd + tot + 1, [=](pii x, pii y) -> bool{return len[x.first][x.second] < len[y.first][y.second];});
    for (int l = 1, r; l <= tot; l = r + 1) {
        r = l;
        while (r < tot && len[nd[r + 1].first][nd[r + 1].second] == len[nd[r].first][nd[r].second]) ++r;
        for (int i = l; i <= r; ++i) sort(son[nd[i].first][nd[i].second].begin(), son[nd[i].first][nd[i].second].end(), [=](pii x, pii y) -> bool{return id[x.first][x.second] > id[y.first][y.second];});
        sort(nd + l, nd + r + 1, [=](pii x, pii y) -> bool{return cmp(x.first, x.second, y.first, y.second) == 1;});
        for (int i = l, ix; i <= r; ++i) {
            if (i == l || cmp(nd[i - 1].first, nd[i - 1].second, nd[i].first, nd[i].second) != -1) ix = i;
            id[nd[i].first][nd[i].second] = ix;
            if (nd[i].second == 0) ++cnt[ix];
        }
    }
    cerr << len[1][0] << '\n';
    for (int i = tot - 1; i >= 1; --i) cnt[i] += cnt[i + 1];
    for (int _ = 1, s, t, ox, oy, lmt; _ <=m; ++_) {
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &lmt);
        if (s == t) {
            puts("1");
            continue;
        }
        if (lmt == 1) {
            puts("0");
            continue;
        }
        int val = id[t][0];
        if (checkanc(t, s)) {
            int rr = 0;
            for (int v : to[t]) if (v != fa[t] && (v == s || checkanc(v, s))) {
                rr = v;
                break;
            }
            val = id[rr][1];
        }
        int res = cnt[val + 1] + 1;
        if (s != 1) {
            res += 1 - (id[1][0] > val);
            for (int u = s; u != 1; u = fa[u]) res += (id[u][1] > val) - (id[u][0] > val);
        }
        printf("%d\n", (res <= lmt) ? 1 : 0);
    }
    return 0;
}