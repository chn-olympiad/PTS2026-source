#include <cstdio>
#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;

char ST;

const int mod = 998244353;

inline int add(int a, int b) { return a += b, a >= mod ? a - mod : a; }
inline int sub(int a, int b) { return a -= b, a < 0 ? a + mod : a; }
inline int mul(int a, int b) { return (int)((unsigned long long)a * b % mod); }
inline int pow(int a, int b) {
    int r = 1;
    for (; b; b >>= 1, a = mul(a, a))
        if (b & 1) r = mul(r, a);
    return r;
}
inline int inv(int x) {
    if (!x) throw;
    return pow(x, mod - 2);
}
inline void toadd(int &a, int b) { a = add(a, b); }
inline int mul(int a, int b, int c) {
    unsigned long long x = a;
    x = x * b % mod;
    x = x * c % mod;
    return (int) x;
}

const int N = 5e3 + 10;

int Tid;
int n;
vector<int> e[N];

namespace yzh {

int f[N][N];
int g[N][N];
int h[2][N][N], r[2][N][N];
int siz[N], mxd[N];
int Inv[N];
int F[N], G[N];

void dfs(int u, int fa) {
    if (fa) {
        e[u].erase(find(e[u].begin(), e[u].end(), fa));
    }
    mxd[u] = 1;
    for (int v : e[u]) {
        dfs(v, u);
        mxd[u] = max(mxd[u], mxd[v] + 1);
    }
    siz[u] = 1;
    if (e[u].empty()) {
        f[u][1] = 1;
        g[u][1] = 0;
        return;
    }
    if (e[u].size() == 1u) {
        int v = e[u][0];
        siz[u] += siz[v];
        for (int i = 2; i <= mxd[u]; ++i) {
            f[u][i] = f[v][i - 1];
            g[u][i] = g[v][i - 1];
        }
        return;
    }
    int cson = (int)e[u].size();

    for (int i = 0; i <= n; ++i) {
        h[0][0][i] = r[0][0][i] = 0;
    }
    h[0][0][0] = 1;
    for (int ci = 1; ci <= cson; ++ci) {
        int v = e[u][ci - 1];
        for (int i = 0; i <= siz[u] + siz[v]; ++i) {
            h[0][ci][i] = r[0][ci][i] = 0;
        }
        for (int t = 1; t <= siz[v]; ++t)
            for (int i = 0; i <= siz[u]; ++i) {
                toadd(h[0][ci][i + t], mul(h[0][ci - 1][i], f[v][t]));
                toadd(r[0][ci][i + t], add(mul(r[0][ci - 1][i], f[v][t]), mul(h[0][ci - 1][i], g[v][t])));
            }
        siz[u] += siz[v];
    }
    siz[u] = 1;
    for (int i = 0; i <= n; ++i) {
        h[1][cson + 1][i] = r[1][cson + 1][i] = 0;
    }
    h[1][cson + 1][0] = 1;
    for (int ci = cson; ci; --ci) {
        int v = e[u][ci - 1];
        for (int i = 0; i <= siz[u] + siz[v]; ++i) {
            h[1][ci][i] = r[1][ci][i] = 0;
        }
        for (int t = 1; t <= siz[v]; ++t)
            for (int i = 0; i <= siz[u]; ++i) {
                toadd(h[1][ci][i + t], mul(h[1][ci + 1][i], f[v][t]));
                toadd(r[1][ci][i + t], add(mul(r[1][ci + 1][i], f[v][t]), mul(h[1][ci + 1][i], g[v][t])));
            }
        siz[u] += siz[v];
    }
    int ps = 0, pr = 0;
    for (int v : e[u]) pr += mxd[v];
    for (int ci = 1; ci <= cson; ++ci) {
        int v = e[u][ci - 1];
        pr -= mxd[v];
        for (int i = 0; i <= ps + pr; ++i) {
            F[i] = G[i] = 0;
        }
        for (int t = 0; t <= ps; ++t) {
            for (int k = 0; k <= pr; ++k) {
                toadd(F[t + k], mul(h[0][ci - 1][t], h[1][ci + 1][k]));
                toadd(G[t + k], mul(r[0][ci - 1][t], h[1][ci + 1][k]));
                toadd(G[t + k], mul(h[0][ci - 1][t], r[1][ci + 1][k]));
            }
        }
        for (int l = 2; l <= mxd[v] + 1; ++l) {
            int shci = 0, srci = 0;
            for (int i = 0; i <= ps + pr; ++i) {
                toadd(shci, mul(F[i], Inv[i + l - 1]));
                toadd(srci, mul(G[i], Inv[i + l - 1]));
            }
            toadd(f[u][l], mul(f[v][l - 1], l - 1, shci));
            toadd(g[u][l], mul(siz[u] - siz[v] - 1, f[v][l - 1], mul(l - 1, shci)));
            toadd(g[u][l], mul(g[v][l - 1], l - 1, shci));
            toadd(g[u][l], mul(f[v][l - 1], l - 1, srci));
        }
        ps += mxd[v];
    }

    // saved
    // int ps = 0, pr = 0;
    // for (int v : e[u]) pr += mxd[v];
    // for (int ci = 1; ci <= cson; ++ci) {
    //     int v = e[u][ci - 1];
    //     pr -= mxd[v];
    //     for (int l = 2; l <= mxd[v] + 1; ++l) {
    //         int shci = 0, srci = 0;
    //         for (int t = 0; t <= ps; ++t) {
    //             for (int k = 0; k <= pr; ++k) {
    //                 toadd(shci, mul(h[0][ci - 1][t], h[1][ci + 1][k], Inv[t + k + l - 1]));
    //                 toadd(srci, mul(r[0][ci - 1][t], h[1][ci + 1][k], Inv[t + k + l - 1]));
    //                 toadd(srci, mul(h[0][ci - 1][t], r[1][ci + 1][k], Inv[t + k + l - 1]));
    //             }
    //         }
    //         toadd(f[u][l], mul(f[v][l - 1], l - 1, shci));
    //         toadd(g[u][l], mul(siz[u] - siz[v] - 1, f[v][l - 1], mul(l - 1, shci)));
    //         toadd(g[u][l], mul(g[v][l - 1], l - 1, shci));
    //         toadd(g[u][l], mul(f[v][l - 1], l - 1, srci));
    //     }
    //     ps += mxd[v];
    // }

    // printf("\nu = %d\n", u);
    // for (int i = 1; i <= mxd[u]; ++i) {
    //     printf("%d: %d %d\n", i, f[u][i], g[u][i]);
    // }
}

void solve() {
    Inv[1] = 1;
    for (int i = 2; i <= n; ++i) {
        Inv[i] = mul(mod - mod / i, Inv[mod % i]);
    }
    for (int i = 1; i <= n; ++i) {
        siz[i] = 0;
        for (int j = 1; j <= n; ++j) {
            f[i][j] = g[i][j] = 0;
        }
    }
    dfs(1, 0);
    int ans = 0;
    for (int i = 1; i <= mxd[1]; ++i) {
        toadd(ans, g[1][i]);
    }
    printf("%d\n", ans);

    // for (int u = 1; u <= n; ++u) {
    //     printf("u = %d, mxd = %d, siz = %d\nsons: ", u, mxd[u], siz[u]);
    //     for (int v : e[u]) printf("%d ", v);
    //     puts("");
    // }
    // exit(0);
}

}

namespace sub1 {

bool check() {
    if (Tid) return Tid <= 2;
    return n <= 8;
}

const int N = 20;

int fa[N];
void dfs(int u) {
    if (fa[u]) {
        e[u].erase(find(e[u].begin(), e[u].end(), fa[u]));
    }
    for (int v : e[u]) {
        fa[v] = u;
        dfs(v);
    }
}
int ans;
bool ish[N];
int hson[N];
int len[N], Inv[N];
void redfs(int u) {
    for (int v : e[u])
        redfs(v);
    len[u] = len[hson[u]] + 1;
}
void sou(int i) {
    if (i == n + 1) {
        int sum = 0;
        for (int u = 1; u <= n; ++u) {
            int x = u;
            while (x > 1) {
                sum += !ish[x];
                x = fa[x];
            }
        }
        redfs(1);
        int gl = 1;
        for (int u = 1; u <= n; ++u) {
            if (!hson[u]) continue;
            int ss = 0;
            for (int v : e[u])
                ss += len[v];
            gl = mul(gl, mul(len[hson[u]], Inv[ss]));
        }
        toadd(ans, mul(gl, sum));
        return;
    }
    int k = (int)e[i].size();
    if (k == 0) return hson[i] = 0, sou(i + 1);
    for (int j = 0; j < k; ++j) {
        int v = e[i][j];
        ish[v] = 1;
        hson[i] = v;
        sou(i + 1);
        ish[v] = 0;
    }
}

void solve() {
    Inv[1] = 1;
    for (int i = 2; i <= n; ++i) {
        Inv[i] = mul(mod - mod / i, Inv[mod % i]);
    }
    for (int i = 1; i <= n; ++i) {
        ish[i] = 0;
    }
    fa[1] = 0;
    dfs(1);
    ans = 0;
    sou(1);
    printf("%d\n", ans);
}

}

void solve() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) {
        e[i].clear();
    }
    for (int i = 1, u, v; i < n; ++i) {
        scanf("%d%d", &u, &v);
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
#ifndef XuYueming
    if (sub1::check()) return sub1::solve();
#endif
    yzh::solve();
}

char ED;

int main() {
    fprintf(stderr, "%.2lfMB\n", (double)(&ST - &ED) / 1024. / 1024);
#ifndef XuYueming
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
#endif
    int t;
    scanf("%d%d", &Tid, &t);
    while (t--) {
        solve();
    }
    return 0;
}

// g++ -Wall -Wextra -Wconversion -Wshadow -O2 -std=gnu++14 -static -DXuYueming recollector.cpp -o recollector
