#include <bits/stdc++.h>

using namespace std;

namespace A {

    const int MAXN = 1e5 + 10;

    vector<int> g[MAXN]; int n, m;

    void solve() {
        scanf("%d", &n);
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d%d", &u, &v);
            g[u].emplace_back(v), g[v].emplace_back(u);
        }
        int rt = 1;
        for (int i = 2; i <= n; i++) if (g[i].size() > g[rt].size()) rt = i;
        scanf("%d", &m);
        for (int s, t, ox, oy, r; m--; ) {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            vector<int> p, q; int ans = 0;
            if (!ox) p.emplace_back(s);
            else if (s == t) p.emplace_back(s);
            else if (s == rt || t == rt) p.emplace_back(s), p.emplace_back(t);
            else p.emplace_back(s), p.emplace_back(t), p.emplace_back(rt);
            if (!oy) q.emplace_back(t);
            else if (s == t) q.emplace_back(t);
            else if (s == rt || t == rt) q.emplace_back(s), q.emplace_back(t);
            else q.emplace_back(s), q.emplace_back(t), q.emplace_back(rt);
            for (int x : p) {
                for (int y : q) {
                    if (x == rt) {
                        if (r >= 2) ans++;
                        else if (y == rt) ans++;
                    } else {
                        if (r >= 3) ans++;
                        else if (r == 2) (x == y || y == rt) && ans++;
                        else if (x == y) ans++;
                    }
                }
            }
            printf("%d\n", ans);
        }
    }

}

namespace rOne {

    const int MAXN = 1e5 + 10;

    vector<int> g[MAXN]; int n, m, d[MAXN], fa[MAXN];

    void init(int u, int f = 0) {
        d[u] = d[f] + 1, fa[u] = f;
        for (int v : g[u]) if (v != f) init(v, u);
    }

    void solve() {
        scanf("%d", &n);
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d%d", &u, &v);
            g[u].emplace_back(v), g[v].emplace_back(u);
        }
        init(1);
        scanf("%d", &m);
        for (int s, t, ox, oy, r; m--; ) {
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (!ox && !oy) { printf("%d\n", s == t); continue; }
            if (!ox || !oy) { puts("1"); continue; }
            int u = s, v = t; if (d[u] < d[v]) swap(u, v);
            for (; d[u] > d[v]; u = fa[u]);
            for (; u != v; u = fa[u], v = fa[v]);
            printf("%d\n", d[s] + d[t] - (d[u] << 1) + 1);
        }
    }
}

namespace smalln {

    typedef unsigned long long ull;

    const int MAXN = 2e3 + 10;

    ull mask = mt19937_64(time(0))();

    inline 
    ull shift(ull x) {
        x ^= mask;
        x ^= x << 7;
        x ^= x >> 13;
        x ^= x << 17;
        return x ^= mask;
    }

    vector<int> g[MAXN]; int n, m, rk[MAXN];

    struct node {
        int l, r, cnt; ull w;
    } t[MAXN * 13]; int rt[MAXN], cnt;

    void insert(int &p, int k, ull x, int l = 1, int r = n) {
        if (!p) p = ++cnt; t[p].cnt++, t[p].w += x;
        if (l == r) return ; int mid = l + r >> 1;
        if (k <= mid) insert(t[p].l, k, x, l, mid);
        else insert(t[p].r, k, x, mid + 1, r);
    }

    int merge(int p, int q, int l = 1, int r = n) {
        if (!p || !q) return p | q; int mid = l + r >> 1;
        t[p].cnt += t[q].cnt, t[p].w += t[q].w;
        t[p].l = merge(t[p].l, t[q].l, l, mid);
        t[p].r = merge(t[p].r, t[q].r, mid + 1, r);
        return p;
    }

    bool comp(int p, int q, int l = 1, int r = n) {
        if (l == r) return t[p].cnt > t[q].cnt; int mid = l + r >> 1;
        if (t[t[p].r].w == t[t[q].r].w) return comp(t[p].l, t[q].l, l, mid);
        return comp(t[p].r, t[q].r, mid + 1, r);
    }

    struct cmp { bool operator () (int u, int v) const { return comp(rt[u], rt[v]); } };

    int d[MAXN]; ull h[MAXN];

    void solve() {
        scanf("%d", &n);
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d%d", &u, &v);
            g[u].emplace_back(v), g[v].emplace_back(u);
        }
        scanf("%d", &m);
        for (int S, T, ox, oy, r, _ = 1; _ <= m; _++) {
            scanf("%d%d%d%d%d", &S, &T, &ox, &oy, &r);
            for (int i = 1; i <= cnt; i++) t[i].l = t[i].r = t[i].cnt = t[i].w = 0;
            for (int i = 1; i <= n; i++) rt[i] = 0, h[i] = 0; cnt = 0;
            for (int i = 1; i <= n; i++) d[i] = g[i].size(); d[S]++;
            priority_queue<int, vector<int>, cmp> q;
            int lst = 0, tot = 1;
            for (int i = 1; i <= n; i++) {
                if (d[i] == 1) q.emplace(i), h[i] = shift(0);
            }
            for (int u; !q.empty(); ) {
                u = q.top(), q.pop();
                if (h[u] != h[lst]) tot++, lst = u; rk[u] = tot;
                for (int v : g[u]) {
                    if (!--d[v]) continue; h[v] += h[u];
                    rt[v] = merge(rt[v], rt[u]), insert(rt[v], rk[u], h[u]);
                    if (d[v] == 1) h[v] = shift(h[v]), q.emplace(v);
                }
            }
            int ans = 1;
            for (int i = 1; i <= n; i++) if (rk[i] > rk[T]) ans++;
            printf("%d\n", ans <= r);
        }
    }
}

int c;

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d", &c);
    if (c == 1) A::solve();
    else if (c == 2) rOne::solve();
    else if (c >= 5 && c <= 8) smalln::solve();
}

/*
g++ industry.cpp -o industry -std=c++14 -O2
./industry
*/