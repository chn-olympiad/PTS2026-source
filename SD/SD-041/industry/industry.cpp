#include <bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) ((void)0)
#endif

#define FOR(i, a, b) for (ui i = a; i <= (b); ++i)
#define REP(i, a, b) for (ui i = a; i < (b); ++i)
#define RFOR(i, a, b) for (ui i = (a) + 1; i-- > (b); )
#define RREP(i, a, b) for (ui i = a; i > (b); --i)

using namespace std;
using namespace literals;
using uc = unsigned char;
using ui = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

// istream &fin = cin;
ifstream fin("industry.in");
// ostream &fout = cout;
ofstream fout("industry.out");

constexpr ui MAXN = 100'005, MAXLOG_N = 17;
ui tc, N, M;
vector<ui> tree[MAXN];
struct Inquiry {
    ui s, t, ox, oy, r;
} querys[MAXN];
ui dep[MAXN], fa[MAXN], num[MAXN], dfn;
pair<ui, ui> st[MAXLOG_N][MAXN];

void dfs0(ui u, ui father) {
    dep[u] = dep[father] + 1;
    fa[u] = father;
    num[u] = ++dfn;
    st[0][dfn] = make_pair(dep[u], father);
    for (ui v : tree[u]) {
        if (v != father) {
            dfs0(v, u);
        }
    }
}
ui get_lca(ui u, ui v) {
    if (u == v) {
        return u;
    }
    if ((u = num[u]) > (v = num[v])) {
        swap(u, v);
    }
    ++u;
    ui k = 31 - __builtin_clz(v - u + 1);
    return min(st[k][u], st[k][v - (1u << k) + 1]).second;
}
ui get_dis(ui u, ui v) {
    return dep[u] + dep[v] - dep[get_lca(u, v)] * 2;
}
namespace solution2 {
    void solve() {
        FOR(i, 1, M) {
            const Inquiry &q = querys[i];
            if (q.ox && q.oy) {
                fout << get_dis(q.s, q.t) + 1 << "\n";
            } else if (q.ox || q.oy) {
                fout << 1 << "\n";
            } else {
                fout << (q.s == q.t) << "\n";
            }
        }
    }
} // ns sol2
namespace solution5 {
    constexpr ui MAXN = 2005;
    int cmp[MAXN * 3][MAXN * 3];
    ui maxd[MAXN * 3];
    vector<ui> maxd_of[MAXN];
    vector<ui> son[MAXN * 3];
    ui zako[MAXN], id[MAXN];

    void dfs0(ui u, ui father) {
        maxd[u] = 1;
        for (ui v : tree[u]) {
            if (v != father) {
                son[u + 2 * N].push_back(v);
                son[u].push_back(v);
                if (father) {
                    son[v + N].push_back(u + N);
                }
                for (ui v1 : tree[u]) {
                    if (v1 != v && v1 != father) {
                        son[v + N].push_back(v1);
                    }
                }
                dfs0(v, u);
                maxd[u] = max(maxd[u], maxd[v] + 1);
            } else {
                son[u + 2 * N].push_back(u + N);
            }
        }
        maxd[u + N * 2] = maxd[u];
    }
    void dfs1(ui u, ui father, ui d) {
        maxd[u + N] = d;
        maxd[u + N * 2] = max(maxd[u + N * 2], d + 1);
        ui ma = d + 1, se = 0;
        for (ui i = 0; i < tree[u].size(); ++i) {
            ui v = tree[u][i];
            if (v == father) {
                continue;
            }
            if (ui len = maxd[v] + 1; len > ma) {
                se = ma;
                ma = len;
            } else if (len > se) {
                se = len;
            }
        }
        for (ui i = 0; i < tree[u].size(); ++i) {
            ui v = tree[u][i];
            if (v == father) {
                continue;
            }
            dfs1(v, u, maxd[v] + 1 == ma ? se : ma);
        }
    }

    int comp(ui u, ui v) {
        if (maxd[u] != maxd[v]) {
            return maxd[u] < maxd[v] ? -1 : 1;
        }
        return cmp[u][v];
    }
    bool comp_fun(ui u, ui v) {
        return comp(u, v) == 1;
    }
    void solve() {
        dfs0(1, 0);
        dfs1(1, 0, 0);
        // FOR(i, 1, N) {
            // debug("%u %u %u\n", maxd[i], maxd[i + N], maxd[i + 2 * N]);
        // }
        FOR(i, 2, N * 3) {
            if (i == 1 || i == 1 + N) {
                continue;
            }
            // debug("%u son:", i);
            // for (ui v : son[i]) {
                // debug(" %u", v);
            // }
            // debug("\n");
            maxd_of[maxd[i]].push_back(i);
        }
        FOR(i, 1, N) {
            for (ui u : maxd_of[i]) {
                sort(son[u].begin(), son[u].end(), comp_fun);
            }
            for (ui u : maxd_of[i]) {
                for (ui v : maxd_of[i]) {
                    ui lcp = 0;
                    while (lcp < son[u].size() && lcp < son[v].size() &&
                            comp(son[u][lcp], son[v][lcp]) == 0) {
                        ++lcp;
                    }
                    if (lcp == son[u].size() && lcp == son[v].size()) {
                        cmp[u][v] = 0;
                    } else if (lcp == son[u].size()) {
                        cmp[u][v] = -1;
                    } else if (lcp == son[v].size()) {
                        cmp[u][v] = 1;
                    } else {
                        cmp[u][v] = comp(son[u][lcp], son[v][lcp]);
                    }
                    // debug("cmp[%u,%u]=%d\n", u, v, cmp[u][v]);
                }
            }
        }
        FOR(i, 1, M) {
            const Inquiry &q = querys[i];
            fill_n(zako + 1, N, 0u);
            for (ui u = fa[q.s], v = q.s; u; v = u, u = fa[u]) {
                zako[u] = v;
            }
            ui rk = 1;
            FOR(j, 1, N) {
                if (j == q.s) {
                    id[j] = j + 2 * N;
                } else if (zako[j]) {
                    id[j] = zako[j] + N;
                } else {
                    id[j] = j;
                }
            }
            FOR(j, 1, N) {
                rk += (comp_fun(id[j], id[q.t]) == 1);
            }
            fout << (rk <= q.r) << "\n";
        }
    }
} // ns sol5
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    fin >> tc >> N;
    REP(i, 1, N) {
        ui u, v;
        fin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    fin >> M;
    FOR(i, 1, M) {
        Inquiry &q = querys[i];
        fin >> q.s >> q.t >> q.ox >> q.oy >> q.r;
    }
    dfs0(1, 0);
    REP(i, 1, MAXLOG_N) {
        for (ui j = 1; j + (1u << i) - 1 <= N; ++j) {
            st[i][j] = min(st[i - 1][j], st[i - 1][j + (1u << (i - 1))]);
        }
    }
    if (tc == 2) {
        solution2::solve();
        return 0;
    }
    if (5 <= tc && tc <= 8) {
        solution5::solve();
        return 0;
    }
}

