#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int c, n, m, s, t, ox, oy, r, p, e, hd[N], to[N << 1], nxt[N << 1], fa[N][20], dep[N];
vector<int> T[N];

void adde(int u, int v) {
    to[++e] = v;
    nxt[e] = hd[u];
    hd[u] = e;
}

void dfs(int u, int f) {
    T[u].clear();
    for (int i = hd[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v != f) {
            T[u].push_back(v);
            dfs(v, u);
        }
    }
}

int cmp1(int u, int v) {
    int du = T[u].size(), dv = T[v].size();
    for (int i = 0; i < min(du, dv); i++) {
        int res = cmp1(T[u][i], T[v][i]);
        if (res != 0) return res;
    }
    if (du == dv) return 0;
    if (du > dv) return 1;
    return -1;
}

bool cmp(int u, int v) {
    return (cmp1(u, v) >= 0);
}

bool ck(int x, int y) {
    int rk;
    if (x == y) return 1;
    if (x == p || y == p) rk = 2;
    else rk = 3;
    return (rk <= r);
}

void dfs1(int u, int f) {
    fa[u][0] = f;
    for (int i = hd[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v != f) {
            dep[v] = dep[u] + 1;
            dfs1(v, u);
        }
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int k = 19; k >= 0; k--) if (dep[fa[u][k]] >= dep[v]) u = fa[u][k];
    if (u == v) return u;
    for (int k = 19; k >= 0; k--) if (fa[u][k] != fa[v][k]) u = fa[u][k], v = fa[v][k];
    return fa[u][0];
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        adde(u, v), adde(v, u);
    }
    for (int i = 1; i <= n; i++) {
        if (nxt[hd[i]]) {
            p = i;
            break;
        }
    }
    dfs1(1, 0);
    for (int k = 1; k <= 19; k++) for (int i = 1; i <= n; i++) fa[i][k] = fa[fa[i][k - 1]][k - 1];
    cin >> m;
    while (m--) {
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if (c == 1) {
            if (s == t) {
                printf("1\n");
                continue;
            }
            int ct = 0;
            if (s == p || t == p) {
                ct += ck(s, t);
                if (ox) ct += ck(t, t);
                if (oy) ct += ck(s, s);
                if (ox && oy) ct += ck(t, s);
            }
            else {
                ct += ck(s, t);
                if (ox) ct += ck(p, t) + ck(t, t);
                if (oy) ct += ck(s, p) + ck(s, s);
                if (ox && oy) ct += ck(p, p) + ck(p, s) + ck(t, p) + ck(t, s);
            }
            printf("%d\n", ct);
        }
        else if (c == 2) {
            if (!ox && !oy) {
                if (s == t) printf("1\n");
                else printf("0\n");
            }
            else if (ox && oy) {
                int w = lca(s, t);
                printf("%d\n", dep[s] + dep[t] - dep[w] * 2 + 1);
            }
            else printf("1\n");
        }
        else {
            dfs(s, 0);
            for (int u = 1; u <= n; u++) sort(T[u].begin(), T[u].end(), cmp);
            int rk = 1;
            for (int u = 1; u <= n; u++) if (u != t) {
                rk += (cmp1(u, t) == 1);
            }
            if (rk <= r) printf("1\n");
            else printf("0\n");
        }
    }
    return 0;
}
