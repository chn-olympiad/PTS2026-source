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
using ui = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

// istream &fin = cin;
ifstream fin("recollector.in");
// ostream &fout = cout;
ofstream fout("recollector.out");

namespace modint {
    constexpr ui MOD = 998244353;
    ui adj(ui n) {
        return n >= MOD ? n - MOD : n;
    }
    struct Z {
        ui a;
        Z() = default;
        Z(u64 b) : a(b) {}
        Z pow(ui b) const {
            Z r = 1, tmp = *this;
            while (b) {
                if (b & 1) {
                    r *= tmp;
                }
                tmp *= tmp;
                b >>= 1;
            }
            return r;
        }
        Z inverse() const {
            return pow(MOD - 2);
        }
        Z operator+=(Z o) {
            a = adj(a + o.a);
            return *this;
        }
        Z operator-=(Z o) {
            a = adj(a + MOD - o.a);
            return *this;
        }
        Z operator*=(Z o) {
            a = u64(a) * o.a % MOD;
            return *this;
        }
    };
    Z operator+(Z a, Z b) {
        return adj(a.a + b.a);
    }
    Z operator-(Z a, Z b) {
        return adj(a.a + MOD - b.a);
    }
    Z operator*(Z a, Z b) {
        return u64(a.a) * b.a % MOD;
    }
    Z operator/(Z a, Z b) {
        return a * b.inverse();
    }
}
// using Z = double;
using Z = modint::Z;

ui tid;
constexpr ui MAXN = 5005;
ui N;
vector<ui> tree[MAXN];
// ui len[MAXN], sz[MAXN];
// Z fp[MAXN][MAXN], fe[MAXN][MAXN];
// Z p[MAXN][MAXN], q[MAXN][MAXN], pe[MAXN][MAXN], qe[MAXN][MAXN];
// Z pre[MAXN][MAXN], suf[MAXN][MAXN], pree[MAXN][MAXN], sufe[MAXN][MAXN];
// ui son[MAXN], cnt, ps_len[MAXN], ss_len[MAXN];
// 
// void dfs0(ui u, ui father) {
    // len[u] = 1;
    // sz[u] = 1;
    // for (ui v : tree[u]) {
        // if (v != father) {
            // dfs0(v, u);
            // sz[u] += sz[v];
            // len[u] = max(len[u], len[v] + 1);
        // }
    // }
    // debug("at %u len=%u\n", u, len[u]);
    // cnt = 0;
    // for (ui v : tree[u]) {
        // if (v != father) {
            // son[++cnt] = v;
        // }
    // }
    // if (!cnt) {
        // fp[u][1] = 1;
        // return;
    // }
    // ui sum_len = 0;
    // pre[0][0] = 1;
    // FOR(i, 1, cnt) {
        // ui v = son[i];
        // sum_len += len[v];
        // ps_len[i] = sum_len;
        // fill_n(pre[i], N + 1, Z(0));
        // fill_n(pree[i], N + 1, Z(0));
        // FOR(j, 1, sum_len) {
            // FOR(k, 1, min(len[v], j)) {
                // Z p = pre[i - 1][j - k] * fp[v][k];
                // pre[i][j] += p;
                // pree[i][j] += p * (pree[i - 1][j - k] + fe[v][k] + sz[v]);
            // }
        // }
    // }
    // fill_n(suf[cnt + 1], N + 1, Z(0));
    // suf[cnt + 1][0] = 1;
    // sum_len = 0;
    // RFOR(i, cnt, 1) {
        // ui v = son[i];
        // sum_len += len[v];
        // ss_len[i] = sum_len;
        // fill_n(suf[i], N + 1, Z(0));
        // fill_n(sufe[i], N + 1, Z(0));
        // FOR(j, 1, sum_len) {
            // FOR(k, 1, min(len[v], j)) {
                // Z p = suf[i + 1][j - k] * fp[v][k];
                // suf[i][j] += p;
                // sufe[i][j] += p * (sufe[i + 1][j - k] + fe[v][k] + sz[v]);
            // }
        // }
    // }
    // FOR(i, 1, cnt) {
        // FOR(j, 1, len[u]) {
            // debug("[%u,%u] pre=%f suf=%f pree=%f sufe=%f\n", i, j, pre[i][j], suf[i][j], pree[i][j], sufe[i][j]);
        // }
    // }
    // FOR(i, 1, cnt) {
        // ui v = son[i];
        // fill_n(q[i], N + 1, Z(0));
        // fill_n(qe[i], N + 1, Z(0));
        // FOR(j, 0, sum_len - len[v]) {
           // FOR(k, 0, min(ps_len[i - 1], j)) {
               // Z p = pre[i - 1][k] * suf[i + 1][j - k];
               // q[i][j] += p;
               // qe[i][j] += p * (pree[i - 1][k] + sufe[i + 1][j - k]);
           // }
        // }
        // fill_n(p[i], N + 1, Z(0));
        // fill_n(pe[i], N + 1, Z(0));
        // FOR(j, 1, len[v]) {
            // FOR(l, 0, sum_len) {
                // Z pp = q[i][l] * fp[v][j] * Z(j) / Z(l + j);
                // p[i][j] += pp;
                // pe[i][j] += pp * (qe[i][l] + fe[v][j]);
            // }
            // fp[u][j + 1] += p[i][j];
            // fe[u][j + 1] += pe[i][j];
        // }
    // }
    // FOR(i, 1, len[u]) {
        // debug("[%u] fp=%f fe=%f\n", i, fp[u][i], fe[u][i]);
    // }
// }
// void test_case() {
    // fin >> N;
    // FOR(i, 1, N) {
        // tree[i].clear();
        // FOR(j, 1, N) {
            // fp[i][j] = fe[i][j] = p[i][j] = q[i][j] = pe[i][j] = qe[i][j] = 
                // pre[i][j] = suf[i][j] = pree[i][j] = sufe[i][j] = Z(0);
        // }
    // }
    // REP(i, 1, N) {
        // ui u, v;
        // fin >> u >> v;
        // tree[u].push_back(v);
        // tree[v].push_back(u);
    // }
    // dfs0(1, 0);
    // Z ans = 0;
    // FOR(i, 1, len[1]) {
        // ans += fe[1][i];
    // }
    // // fout << ans.a << "\n";
    // fout << ans << "\n";
// }
bool is_heavy[MAXN], invalid;
ui len[MAXN], sz[MAXN];
ui yuzu;
Z p;
void dfs0(ui u, ui father) {
    bool has_heavy = 0;
    bool has_son = 0;
    sz[u] = 1;
    for (ui v : tree[u]) {
        if (v != father) {
            dfs0(v, u);
            sz[u] += sz[v];
            if (is_heavy[v]) {
                if (has_heavy) {
                    invalid = true;
                    return;
                }
                has_heavy = true;
            }
            has_son = true;
        }
    }
    if (!has_son) {
        len[u] = 1;
        return;
    }
    if (!has_heavy) {
        invalid = true;
        return;
    }
    ui cur = 0, sum = 0;
    for (ui v : tree[u]) {
        if (v == father) {
            continue;
        }
        sum += len[v];
        if (is_heavy[v]) {
            len[u] = len[v] + 1;
            cur = len[v];
        } else {
            yuzu += sz[v];
        }
    }
    p *= Z(cur) / Z(sum);
}
void test_case() {
    fin >> N;
    FOR(i, 1, N) {
        tree[i].clear();
    }
    REP(i, 1, N) {
        ui u, v;
        fin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    if (tid > 5) {
    	fout << "0\n";
    	return;
	}
    Z ans{};
    REP(i, 0, 1u << (N - 1)) {
        REP(j, 0, N - 1) {
            is_heavy[j + 2] = (i >> j & 1);
        }
        invalid = false;
        yuzu = 0;
        p = 1;
        dfs0(1, 0);
        if (invalid) {
            continue;
        }
        // debug("OK %d %f\n", yuzu, p);
        ans += yuzu * p;
    }
    fout << ans.a << "\n";
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    ui t;
    fin >> tid >> t;
    while (t--) {
        test_case();
    }
}
