#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

char ST;

const int N = 1e5 + 10;

int Tid, n, m;
vector<int> e[N];
struct {
    int u, v;
} E[N];
struct {
    int s, t, ox, oy, r;
} qry[N];

namespace sub1 {

bool check() {
    return Tid == 1;
}

int x;

vector<int> G(int o, int s, int t) {
    if (o == 0) return {s};
    if (s == t) return {s};
    if (s == x || t == x) return {s, t};
    return {s, x, t};
}

int f(int s, int t) {
    if (s == x) {
        return t == x ? 1 : 2;
    } else {
        if (t == s) {
            return 1;
        }
        if (t == x) {
            return 2;
        }
        return 3;
    }
}

void solve() {
    if (n <= 2) x = 1;
    else {
        if (E[1].u == E[2].v) x = E[1].u;
        if (E[1].u == E[2].u) x = E[1].u;
        if (E[1].v == E[2].v) x = E[1].v;
        if (E[1].v == E[2].u) x = E[1].v;
    }
    for (int i = 1; i <= m; ++i) {
        int s, t, ox, oy, r;
        s = qry[i].s;
        t = qry[i].t;
        ox = qry[i].ox;
        oy = qry[i].oy;
        r = qry[i].r;
        vector<int> X, Y;
        X = G(ox, s, t);
        Y = G(oy, t, s);
        int ans = 0;
        for (int a : X)
            for (int b : Y)
                ans += f(a, b) <= r;
        printf("%d\n", ans);
    }
}

}

namespace sub2 {

bool check() {
    return 5 <= Tid && Tid <= 8;
    // for (int i = 1; i <= m; ++i)
    //     if (qry[i].ox || qry[i].oy)
    //         return false;
    // return true;
}

using ull = unsigned long long;

inline ull F1(ull x) {
    return x * x * x * 520 + (x + 651) * 736;
}
inline ull F2(ull x) {
    x += 32156;
    x ^= x >> 3;
    x ^= x << 5;
    return F1(F1(x >> 5 ^ x << 3) * 435) + F1(x + 5201314);
}

int F[N];

int mxd[N];
vector<int> vec[N];
ull ha[N];
void dfs(int u, int fa) {
    mxd[u] = 0;
    ha[u] = F2(1314520);
    for (int v : e[u])
        if (v != fa) {
            dfs(v, u);
            mxd[u] = max(mxd[u], mxd[v] + 1);
            ha[u] += F2(ha[v]);
        }
    vec[mxd[u]].emplace_back(u);
}

int f(int s, int t) {
    for (int i = 0; i <= n; ++i) {
        vec[i].clear();
        F[i] = 0;
    }
    dfs(s, 0);
    int tim = 0;
    for (int i = 0; i <= mxd[s]; ++i) {
        for (int u : vec[i]) {
            sort(e[u].begin(), e[u].end(), [] (int x, int y) {
                return F[x] > F[y];
            });
        }
        sort(vec[i].begin(), vec[i].end(), [] (int x, int y) {
            if (ha[x] == ha[y]) return false;
            int n = (int)min(e[x].size(), e[y].size());
            for (int j = 0; j < n; ++j) {
                int a = e[x][j], b = e[y][j];
                if (F[a] != F[b])
                    return F[a] < F[b];
            }
            return e[x].size() < e[y].size();
        });
        int last = -1;
        for (int x : vec[i]) {
            if (last == -1 || ha[last] != ha[x])
                ++tim;
            F[x] = tim;
            // printf("F[%d] = %d\n", x, tim);
            last = x;
        }
    }
    int x = 1;
    for (int i = 1; i <= n; ++i)
        x += F[i] > F[t];
    return x;
}

void solve() {
    for (int i = 1; i <= m; ++i) {
        int s, t, r;
        s = qry[i].s;
        t = qry[i].t;
        r = qry[i].r;
        int ans = f(s, t) <= r;
        printf("%d\n", ans);
    }
}

}

namespace sub3 {

bool check() {
    if (Tid) return Tid == 2;
    fprintf(stderr, "running sub3!\n");
    return true;
}

const int lgN = __lg(N) + 1;

int dpt[N], fa[N];
int st[lgN][N], idx[N], tim;
void dfs(int u) {
    st[0][idx[u] = ++tim] = u;
    for (int v : e[u]) {
        if (v == fa[u]) continue;
        fa[v] = u;
        dpt[v] = dpt[u] + 1;
        dfs(v);
    }
}
inline int Min(int u, int v) {
    return dpt[u] < dpt[v] ? u : v;
}
inline int lca(int u, int v) {
    if (u == v) return u;
    if ((u = idx[u]) > (v = idx[v])) swap(u, v);
    int p = __lg(v - u++);
    return fa[Min(st[p][u], st[p][v - (1 << p) + 1])];
}

inline int dis(int u, int v) {
    return dpt[u] + dpt[v] - 2 * dpt[lca(u, v)] + 1;
}
int jiao(int u1, int v1, int u2, int v2) {
    int x = lca(u1, u2), y = lca(u1, v2);
    if (dpt[x] < dpt[y]) swap(x, y);
    int z = lca(v1, u2);
    if (dpt[z] > dpt[x]) y = x, x = z;
    else if (dpt[z] > dpt[y]) y = z;
    z = lca(v1, v2);
    if (dpt[z] > dpt[x]) y = x, x = z;
    else if (dpt[z] > dpt[y]) y = z;
    if (x == y) {
        int a = lca(u1, v1), b = lca(u2, v2);
        if (dpt[x] < dpt[a] || dpt[x] < dpt[b]) {
            // printf("(%d, %d) and (%d, %d) = nothing\n", u1, v1, u2, v2);
            return 0;
        }
        // printf("(%d, %d) and (%d, %d) = { %d }\n", u1, v1, u2, v2, x);
        return 1;
    } else {
        // printf("(%d, %d) and (%d, %d) = (%d, %d)\n", u1, v1, u2, v2, x, y);
        return dis(x, y);
    }
}

void solve() {
    tim = 0;
    dfs(1);
    for (int i = 1; i < lgN; ++i)
        for (int j = 1; j + (1 << i) - 1 <= n; ++j)
            st[i][j] = Min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
    for (int i = 1; i <= m; ++i) {
        int s, t, ox, oy;
        s = qry[i].s;
        t = qry[i].t;
        ox = qry[i].ox;
        oy = qry[i].oy;
        int a = ox == 0 ? s : t;
        int b = oy == 0 ? t : s;
        int ans = jiao(s, a, t, b);
        printf("%d\n", ans);
    }
}

}

// namespace sub4 {

// bool check() {
//     if (Tid) return  <= Tid && Tid <= ;
//     fprintf(stderr, "running sub4!\n");
//     return true;
// }

// void solve() {
    
// }

// }

char ED;

int main() {
    fprintf(stderr, "%.2lfMB\n", (double)(&ST - &ED) / 1024. / 1024);
#ifndef XuYueming
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
#endif
    scanf("%d%d", &Tid, &n);
    for (int i = 1, u, v; i < n; ++i) {
        scanf("%d%d", &u, &v);
        E[i] = {u, v};
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    scanf("%d", &m);
    for (int i = 1; i <= m; ++i) {
        scanf("%d%d%d%d%d", &qry[i].s, &qry[i].t, &qry[i].ox, &qry[i].oy, &qry[i].r);
    }
#ifndef XuYueming
    if (sub1::check()) return sub1::solve(), 0;
    if (sub2::check()) return sub2::solve(), 0;
    if (sub3::check()) return sub3::solve(), 0;
#endif
    // if (sub4::check()) return sub4::solve(), 0;
    throw;
    return 0;
}

// g++ -std=gnu++14 -O2 -static -Wall -Wextra -Wconversion -Wshadow -DXuYueming industry.cpp -o industry
