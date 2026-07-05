#include <bits/stdc++.h>
#define em emplace_back
using namespace std;

const int N = 1e5 + 5, D = 20;
int n, m, fa[D][N], dep[N];
vector<int> e[N];

/*
void dfs0(int u, int fa) {
    for (const auto& v: e[u]) {
        if (v == fa) continue;
        ++in[u]; dfs0(v, u);
    }
}

void solve() {
    int s, t, ox, oy, r;
    scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);

    memset(in, 0, sizeof(int) * (n + 1));
    dfs0(s, 0);
}
*/

int r01;
void init01() {
    for (int i = 1; i <= n; ++i)
        if ((int)e[i].size() == n - 1) {
            r01 = i;
            break;
        }
}

void solve01(int s, int t, int ox, int oy, int r) {
    int ans = 0;
    if (ox == 0 && oy == 0) {
        int z = 0;
        if (s == r01) {
            if (t == r01) z = 1;
            else z = 2;
        } else {
            if (s == t) z = 1;
            else if (t == r01) z = 2;
            else z = 3;
        }
        ans = z <= r;
    } else if (ox == 0 && oy == 1) {
        if (s == r01) {
            if (t == r01) ans = 1 <= r;
            else ans = (1 <= r) + (2 <= r);
        } else {
            if (t == s) ans = 1 <= r;
            else if (t == r01) ans = (1 <= r) + (2 <= r);
            else ans = (1 <= r) + (2 <= r) + (3 <= r);
        }
    } else if (ox == 1 && oy == 0) {
        if (s == r01) {
            if (t == r01) ans = 1 <= r;
            else ans = (2 <= r) + (1 <= r);
        } else {
            if (t == s) ans = 1 <= r;
            else if (t == r01) ans = (2 <= r) + (1 <= r);
            else ans = (3 <= r) + (2 <= r) + (1 <= r);
        }
    } else {
        if (s == r01) {
            if (t == r01) ans = 1 <= r;
            else ans = (1 <= r) + (2 <= r) + (2 <= r) + (1 <= r);
        } else {
            if (t == s) ans = 1 <= r;
            else if (t == r01) ans = (1 <= r) + (2 <= r) + (2 <= r) + (1 <= r);
            else ans = (1 <= r) + (2 <= r) * 2 + 2 * ((1 <= r) + (2 <= r) + (3 <= r));
        }
    }
    printf("%d\n", ans);
}

void dfs0(int u) {
    for (int i = 1; i < D; ++i) fa[i][u] = fa[i - 1][fa[i - 1][u]];
    for (const auto& v: e[u]) {
        if (v == fa[0][u]) continue;
        fa[0][v] = u; dep[v] = dep[u] + 1;
        dfs0(v);
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = 0; i < D; ++i)
        if ((dep[u] - dep[v]) & (1 << i))
            u = fa[i][u];
    if (u == v) return u;
    for (int i = D - 1; i >= 0; --i)
        if (fa[i][u] != fa[i][v]) {
            u = fa[i][u];
            v = fa[i][v];
        }
    return fa[0][u];
}

void init02() {
    dep[1] = 0;
    dfs0(1);
}

void solve02(int s, int t, int ox, int oy, int r) {
    if (ox == 1 && oy == 1) {
        printf("%d\n", dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1);
    } else {
        printf("1\n");
    }
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    int c; scanf("%d", &c);
    scanf("%d", &n);
    for (int i = 1; i < n; ++i) {
        int u, v; scanf("%d%d", &u, &v);
        e[u].em(v); e[v].em(u);
    }

    if (c == 1) init01();
    if (c == 2) init02();

    scanf("%d", &m);
    while (m--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if (c == 1) solve01(s, t, ox, oy, r);
        if (c == 2) solve02(s, t, ox, oy, r);
    }
    return 0;
}

