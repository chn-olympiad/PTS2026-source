#include <bits/stdc++.h>
namespace FastI {
    char buf[1 << 20], *p1{}, *p2{};
    inline char gc() {
        if (p1 == p2) p2 = (p1=buf) + fread(buf, 1, sizeof buf, stdin);
        if (p1 == p2) return 0;
        return *p1++;
    }
    template<typename T> inline void in(T &x) {
        char ch = gc();
        while (ch < '0' || ch > '9') ch = gc();
        for (x = 0; ch >= '0' && ch <= '9'; ch = gc())
            x = (x << 3) + (x << 1) + (ch ^ '0');
    }
} using FastI::in;
constexpr int N = 100005;
std::vector<int> g[N];
struct Query { int s, t, ox, oy, r; } q[N];
struct BF1 {
    constexpr static int N = 2005;
    int rank[N][N];
    int dep[N], fa[N];
    void dfs(int u) {
        dep[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u]) continue;
            fa[v] = u; dfs(v);
            dep[u] = std::max(dep[u], dep[v] + 1);
        }
    }
    inline bool greater(const std::vector<int>& a, const std::vector<int>& b) {
        int n = std::min(a.size(), b.size());
        for (int i = 0; i < n; i++)
            if (a[i] < b[i]) return true;
            else if (a[i] > b[i]) return false;
        return a.size() > b.size();
    }
    inline void operator()(int n, int m) {
        for (int rt = 1; rt <= n; rt++) {
            fa[rt] = 0; dfs(rt);
            std::vector<std::vector<int>> all(n+1), prep(n+1);
            for (int i = 1; i <= n; i++)
                all[dep[i]].push_back(i);
            int currk = n;
            for (int d = 1; d <= dep[rt]; d++) {
                for (int u : all[d]) {
                    prep[u].reserve(g[u].size());
                    for (int v : g[u]) {
                        if (v == fa[u]) continue;
                        prep[u].push_back(rank[rt][v]);
                    }
                    std::sort(prep[u].begin(), prep[u].end());
                }
                std::sort(all[d].begin(), all[d].end(), [&](int x, int y) { return greater(prep[x], prep[y]); });
                auto it = all[d].rbegin();
                while (it != all[d].rend()) {
                    auto fur = it;
                    while (fur != all[d].rend() && prep[*fur] == prep[*it]) ++fur, --currk;
                    while (it != fur) rank[rt][*it++] = currk+1;
                }
            }
        }
        for (int i = 1; i <= m; i++) {
            putchar(rank[q[i].s][q[i].t] <= q[i].r | '0');
            putchar('\n');
        }
    }
};
struct BF2 {
    inline void operator()(int n, int m) {
        int Com = -1;
        for (int i = 1; i <= n; i++)
            if (g[i].size() > 1) { Com = i; break; }
        for (int i = 1; i <= m; i++) {
            std::vector<int> X, Y;
            X.push_back(q[i].s);
            Y.push_back(q[i].t);
            if (q[i].ox) {
                if (q[i].s != q[i].t) X.push_back(q[i].t);
                if (q[i].s != Com && q[i].t != Com) X.push_back(Com);
            }
            if (q[i].oy) {
                if (q[i].s != q[i].t) Y.push_back(q[i].s);
                if (q[i].s != Com && q[i].t != Com) Y.push_back(Com);
            }
            int cnt = 0;
            for (int x : X) for (int y : Y) {
                int rk = 0;
                if (y == x) rk = 1;
                else if (y == Com) rk = 2;
                else rk = (x == Com) ? 2 : 3;
                if (rk <= q[i].r) ++cnt;
            }
            printf("%d\n", cnt);
        }
    }
};
struct BF3 {
    constexpr static int K = 16;
    int st[N][K+1]{}, dep[N]{}, dfn[N]{}, ts=0;
    inline int calc(int u, int v) const {
        return dfn[u] < dfn[v] ? u : v;
    }
    inline void buildST(int n) {
        for (int k = 1; k <= K; k++)
            for (int i = 1; i + (1<<k) - 1 <= n; i++)
                st[i][k] = calc(st[i][k-1], st[i+(1<<k-1)][k-1]);
    }
    inline int lca(int u, int v) const {
        if (u == v) return u;
        u = dfn[u], v = dfn[v];
        if (u > v) std::swap(u, v);
        int k = std::__lg(v - u++);
        return calc(st[u][k], st[v - (1 << k) + 1][k]);
    }
    void dfs(int u, int pre) {
        dfn[u] = ++ts;
        st[ts][0] = pre;
        for (int v : g[u]) {
            if (v == pre) continue;
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
    }
    inline int count(int x, int y) const {
        return dep[x] + dep[y] - 2*dep[lca(x, y)] + 1;
    }
    inline void operator()(int n, int m) {
        dfs(1, 0);
        buildST(n);
        for (int i = 1; i <= m; i++) {
            if (q[i].ox && q[i].oy) printf("%d\n", count(q[i].s, q[i].t));
            else printf("%d\n", 1 - (!q[i].ox && !q[i].oy && q[i].s != q[i].t));
        }
    }
};
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int TestId, n, m;
    in(TestId);
    in(n);
    for (int u, v, i = 1; i < n; i++) {
        in(u), in(v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    in(m);
    for (int i = 1; i <= m; i++)
        in(q[i].s), in(q[i].t), in(q[i].ox), in(q[i].oy), in(q[i].r);
    switch (TestId) {
        case 1:                         { BF2 sol; sol(n, m); break; }
        case 2:                         { BF3 sol; sol(n, m); break; }
        case 5: case 6: case 7: case 8: { BF1 sol; sol(n, m); break; }
    }
    return 0;
}