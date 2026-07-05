#include <bits/stdc++.h>
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
using ll = long long;
const int M = 5005, P = 998244353;
int n;
vector<int> g[M];
int son[M], depth[M], dep[M], fa[M], sz[M];
void dfs(int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    sz[u] = 1;
    if (f) g[u].erase(find(g[u].begin(), g[u].end(), f));
    for (auto v : g[u]) {
        dfs(v, u);
        if (depth[v] > depth[u]) {
            depth[u] = depth[v];
            // son[u] = v;
        }
        sz[u] += sz[v];
    }
    depth[u]++;
}
inline void add(ll &a, ll b) {
    if (b >= P) b -= P;
    if ((a += b) >= P) a -= P;
}
ll dp[M][M];
ll dp2[M][M];
ll rec[M][M];
ll rec2[M][M];
ll rec3[M][M];
ll rec4[M][M];
ll tmp[M];
ll tmp2[M];
ll tmp3[M], tmp4[M], tmp5[M];
ll Rec[M], Rec2[M], Rec3[M];
ll inv[M], fac[M];
ll qpow(ll a, ll b) {
    ll res = 1;
    for (; b; b >>= 1) {
        if (b & 1) (res *= a) %= P;
        (a *= a) %= P;
    }
    return res;
}
int sum[M], sum2[M];
void dfs2(int u) {
    // if (son[u]) dfs2(son[u]);
    if (g[u].empty()) {
        dp[u][1] = 1;
        return ;
    }
    int mxpre = 0;
    int sm = 0;
    // memset(rec, 0, sizeof(rec));
    // memset(rec2, 0, sizeof(rec2));
    // memset(rec3, 0, sizeof(rec3));
    // memset(rec4, 0, sizeof(rec4));
    for (auto v : g[u]) dfs2(v);
    memset(sum, 0, sizeof(sum));
    memset(sum2, 0, sizeof(sum2));
    for (int i = 0; i <= g[u].size() + 1; i++) {
        for (int j = 0; j <= n; j++) {
            rec[i][j] = rec2[i][j] = rec3[i][j] = rec4[i][j] = 0;
        }
    }
    rec[0][0] = 1;
    for (int I = 0; I < g[u].size(); I++) {
        int v = g[u][I];
        for (int i = 1; i <= depth[v]; i++) {
            for (int j = sm; j >= 0; j--) {
                add(rec[I + 1][j + i], rec[I][j] * dp[v][i] % P);
                // if (I + 1 == 1 && j + i == 1 && u == 1) {
                //     debug("du:%lld\n", dp[v][i]);
                // }
                add(rec2[I + 1][j + i], (rec2[I][j] + sz[v] + dp2[v][i]) % P);
            }
        }
        sm += depth[v];
        sum[I] = sm;
    }
    sm = 0;
    rec3[g[u].size() + 1][0] = 1;
    for (int I = g[u].size() - 1; I >= 0; I--) {
        int v = g[u][I];
        for (int i = 1; i <= depth[v]; i++) {
            for (int j = sm; j >= 0; j--) {
                add(rec3[I + 1][j + i], rec3[I + 2][j] * dp[v][i] % P);
                add(rec4[I + 1][j + i], (rec4[I + 2][j] + sz[v] + dp2[v][i]) % P);
            }
        }
        sm += depth[v];
        sum2[I] = sm;
    }
    // ll ans = 0;
    // for (int i = 0; i <= sm; i++) add(ans, rec[g[u].size()][i]);
    // debug("%lld\n", ans);
    // if (u == 1) {
    //     debug("%lld %lld\n", rec[1][0], rec[1][1]);
    // }
    for (int I = 0; I < g[u].size(); I++) {
        int v = g[u][I];
        for (int i = 0; i <= (I == 0 ? 0 : sum[I - 1]); i++) {
            for (int j = 0; j <= sum[I + 1]; j++) {
                for (int k = 1; k <= depth[v]; k++) {
                    // if (v == 3) {
                    //     assert(j == 0);
                    //     if (i <= 1) assert(rec[I][i] == 0);
                    //     else {
                    //         assert(i == 2 && j == 0);
                    //         // debug("oo:%lld\n", rec[I][i] * rec3[I + 2][j] % P * dp[v][k] % P * inv[i + j + k] % P);
                    //     }
                    // }
                    ll p;
                    add(dp[u][k + 1], p = rec[I][i] * rec3[I + 2][j] % P * dp[v][k] % P * k % P * inv[i + j + k] % P);
                    add(dp2[u][k + 1], (rec2[I][i] + rec4[I + 2][j] + dp2[v][k]) % P * p % P);
                }
            }
        }
    }
    // for (auto v : g[u]) {
    //     dfs2(v);
    //     memset(tmp, 0, sizeof(tmp));
    //     memset(tmp2, 0, sizeof(tmp2));
    //     memset(tmp3, 0, sizeof(tmp3));
    //     memset(tmp4, 0, sizeof(tmp4));
    //     memset(tmp5, 0, sizeof(tmp5));
    //     for (int i = 1; i <= depth[v]; i++) {
    //         for (int j = sm; j >= 0; j--) {
    //             add(tmp[j + i], rec[j] * dp[v][i] % P);
    //             add(tmp2[j + i], (rec2[j] + dp2[v][i] + sz[v]) % P);
    //             add(tmp4[i], rec[j] * dp[v][i] % P);
    //             add(tmp3[i], rec[j] * dp[v][i] % P * (j + i) % P);
    //             add(tmp5[i], rec2[j] + dp2[v][i]);
    //         }
    //         for (int j = 1; j <= mxpre; j++) {
    //             add(tmp4[j], rec2[j] * dp[v][i] % P);
    //             add(tmp3[j], rec[j] * dp[v][i] % P + rec2[j] * dp[v][i] % P * i % P);
    //             add(tmp5[j], dp2[v][i] + sz[v]);
    //         }
    //     }
    //     memcpy(rec, tmp, sizeof(rec));
    //     memcpy(rec2, tmp2, sizeof(rec2));
    //     memcpy(Rec, tmp3, sizeof(Rec));
    //     memcpy(Rec2, tmp4, sizeof(Rec2));
    //     memcpy(Rec3, tmp5, sizeof(Rec3));
    //     sm += depth[v];
    //     mxpre = max(mxpre, depth[v]);
    // }
    // for (int i = 1; i <= mxpre; i++) {
    //     dp[u][i + 1] = Rec[i];
    //     dp2[u][i + 1] = Rec3[i] * qpow(Rec[i], P - 2) % P;
    // }
    if (u == 1) {
        for (int i = 1; i <= depth[u]; i++) debug("%lld %lld\n", dp[u][i], dp2[u][i]);
    }
}
void solve() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) g[i].clear();
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    dfs(1, 0);
    dfs2(1);
    ll sum = 0;
    for (int i = 1; i <= depth[1]; i++) {
        add(sum, dp2[1][i]);
    }
    printf("%lld\n", sum);
}
signed main() {
    // freopen("input.in", "r", stdin);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    debug("%lld\n", 117 * qpow(20, P - 2) % P);
    fac[0] = 1;
    for (int i = 1; i < M; i++) fac[i] = fac[i - 1] * i % P;
    inv[M - 1] = qpow(fac[M - 1], P - 2);
    for (int i = M - 1; i; i--) inv[i - 1] = inv[i] * i % P;
    for (int i = M - 1; i; i--) (inv[i] *= fac[i - 1]) %= P;
    int t, tc;
    scanf("%d%d", &tc, &t);
    while (t--) solve();
    return 0;
}