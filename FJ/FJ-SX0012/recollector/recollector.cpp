#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const int MAXN = 5e3 + 10;
const int mod = 998244353;

inline void cadd(int &x, int y) { x += y, x < mod || (x -= mod); }

int inv[MAXN];

vector<int> g[MAXN]; int d[MAXN], sz[MAXN];

int pre[MAXN][MAXN], suf[MAXN][MAXN], pl[MAXN], sl[MAXN];

int dp[MAXN][MAXN], tmp[MAXN], ans, sum;

void dfs(int u, int fa = 0) {
    d[u] = 1, sz[u] = 1;
    for (int i = 0; i < g[u].size(); i++) {
        if (g[u][i] == fa) { g[u].erase(g[u].begin() + i); break; }
    }
    if (g[u].empty()) return dp[u][1] = 1, void();
    for (int v : g[u]) {
        if (v == fa) continue; dfs(v, u), sz[u] += sz[v];
        d[u] = max(d[u], d[v] + 1);
    }
    int len = g[u].size(); pre[0][0] = 1, pl[0] = 0;
//    printf("now:%d\n", u);
//    for (int v : g[u]) printf("%d ", v); puts("");
//    puts("pre:");
    for (int i = 0; i < len - 1; i++) {
        int v = g[u][i]; pl[i + 1] = pl[i] + d[v];
        for (int j = 0; j <= pl[i + 1]; j++) pre[i + 1][j] = 0;
        for (int j = 1; j <= d[v]; j++) {
            int x = dp[v][j]; if (!x) continue;
            for (int k = 0; k <= pl[i]; k++) {
                pre[i + 1][j + k] = (pre[i + 1][j + k] + (ll)x * pre[i][k]) % mod;
            }
        }
//        for (int j = 1; j <= pl[i + 1]; j++) printf("%d ", pre[i + 1][j]); puts("");
    }
    suf[len][0] = 1, sl[len] = 0;
//    puts("suf:");
    for (int i = len - 1; i; i--) {
        int v = g[u][i]; sl[i] = sl[i + 1] + d[v];
        for (int j = 0; j <= sl[i]; j++) suf[i][j] = 0;
        for (int j = 1; j <= d[v]; j++) {
            int x = dp[v][j]; if (!x) continue;
            for (int k = 0; k <= sl[i + 1]; k++) {
                suf[i][j + k] = (suf[i][j + k] + (ll)x * suf[i + 1][k]) % mod;
            }
        }
//        for (int j = 1; j <= sl[i]; j++) printf("%d ", suf[i][j]); puts("");
    }
    for (int i = 0; i < len; i++) {
        int v = g[u][i], tl = pl[i] + sl[i + 1];
        for (int j = 0; j <= tl; j++) tmp[j] = 0;
        for (int j = 0; j <= pl[i]; j++) {
            for (int k = 0; k <= sl[i + 1]; k++) {
                tmp[j + k] = (tmp[j + k] + (ll)pre[i][j] * suf[i + 1][k]) % mod;
            }
        }
//        for (int k = 0; k <= tl; k++) printf("%d %d:%d\n", v, k, tmp[k]);
        int cnt = 0;
        for (int j = 1; j <= d[v]; j++) {
            int x = dp[v][j], y = 0; if (!x) continue;
            for (int k = 0; k <= tl; k++) {
                int w = (ll)j * inv[j + k] % mod * x % mod * tmp[k] % mod;
                cadd(dp[u][j + 1], w), cadd(cnt, w);
            }
        }
//        printf("cnt:%d\n", cnt);
        ans = (ans + (ll)cnt * sz[v]) % mod;
    }
//    for (int j = 1; j <= d[u]; j++) printf("%d ", dp[u][j]); puts("");
}

int T, n;

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    inv[1] = 1;
    for (int i = 2; i <= 5000; i++) inv[i] = (ll)(mod - mod / i) * inv[mod % i] % mod;
    for (scanf("%*d%d", &T); T--; ) {
        scanf("%d", &n), memset(dp, 0, sizeof dp);
        if (!n) { puts("0"); continue; } ans = sum = 0;
        for (int i = 1; i <= n; i++) g[i].clear();
        for (int i = 1, u, v; i < n; i++) {
            scanf("%d%d", &u, &v);
            g[u].emplace_back(v), g[v].emplace_back(u);
        }
        dfs(1);
        for (int i = 2; i <= n; i++) sum += sz[i];
        printf("%d\n", sum < ans ? sum - ans + mod : sum - ans);
    }
}

/*
g++ ./recollector.cpp -o recollector -O2 -std=c++14
./recollector

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/