#include <cstdio>
#include <vector>
using namespace std;
const int mod = 998244353;
int pow_mod(int n, int p, int mod) {
    int res = 1;
    for (; p; p >>= 1, n = 1ll * n * n % mod) {
        if (p & 1) {
            res = 1ll * res * n % mod;
        }
    }
    return res;
}
int get_inv(int n, int mod) {
    return pow_mod(n, mod - 2, mod);
}
int inv[5010];
void init() {
    inv[1] = 1;
    for (int i = 2; i <= 5000; i++) {
        inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
    }
}
int c, t, n, u, v;
int siz[5010], maxdep[5010];
int dp[5010][5010], sum[5010], tmp[5010];
vector<int> G[5010];
int ans;
void dfs(int u, int fa) {
    siz[u] = 1;
    maxdep[u] = 1;
    for (int v : G[u]) {
        if (v != fa) {
            dfs(v, u);
            siz[u] += siz[v];
            maxdep[u] = max(maxdep[u], maxdep[v] + 1);
        }
    }
    int cntu = 0;
    sum[0] = 1;
    for (int v : G[u]) {
        if (v != fa) {
            for (int i = 0; i <= cntu + maxdep[v]; i++) {
                tmp[i] = 0;
            }
            for (int i = 0; i <= cntu; i++) {
                for (int j = 1; j <= maxdep[v]; j++) {
                    tmp[i + j] = (tmp[i + j] + 1ll * sum[i] * dp[v][j]) % mod;
                }
            }
            for (int i = 0; i <= cntu + maxdep[v]; i++) {
                sum[i] = tmp[i];
            }
            cntu += maxdep[v];
        }
    }
    int cnt = 0;
    for (int v : G[u]) {
        if (v != fa) {
            ++cnt;
            for (int i = 0; i <= cntu - maxdep[v]; i++) {
                tmp[i] = 0;
            }
            // printf("%d b : ", v);
            // for (int i = 0; i <= cntu; i++) {
            //     printf("%d ", sum[i]);
            // }
            // printf("\n");
            int iv = get_inv(dp[v][maxdep[v]], mod);
            for (int i = cntu - maxdep[v]; i >= 0; i--) {
                tmp[i] = 1ll * sum[i + maxdep[v]] * iv % mod;
                for (int j = 1; j <= maxdep[v]; j++) {
                    sum[i + j] = (sum[i + j] - 1ll * tmp[i] * dp[v][j] % mod + mod) % mod;
                }
            }
            // printf("%d t : ", v);
            // for (int i = 0; i <= cntu - maxdep[v]; i++) {
            //     printf("%d ", tmp[i]);
            // }
            // printf("\n");
            int sm = 0;
            for (int j = 1; j <= maxdep[v]; j++) {
                for (int i = 0; i <= cntu - maxdep[v]; i++) {
                    dp[u][j + 1] = (dp[u][j + 1] + 1ll * dp[v][j] * inv[i + j] % mod * j % mod * tmp[i]) % mod;
                    sm = (sm + 1ll * dp[v][j] * inv[i + j] % mod * j % mod * tmp[i]) % mod;
                }
            }
            ans = (ans + 1ll * (1 - sm + mod) * siz[v] % mod) % mod;
            for (int i = 0; i <= cntu - maxdep[v]; i++) {
                for (int j = 1; j <= maxdep[v]; j++) {
                    sum[i + j] = (sum[i + j] + 1ll * tmp[i] * dp[v][j]) % mod;
                }
            }
            // printf("%d e : ", v);
            // for (int i = 0; i <= cntu; i++) {
            //     printf("%d ", sum[i]);
            // }
            // printf("\n");
        }
    }
    if (cnt == 0) {
        dp[u][1] = 1;
    }
    // int s = 0;
    // printf("%d : ", u);
    // for (int i = 1; i <= maxdep[u]; i++) {
    //     printf("%d ", dp[u][i]);
    //     s = (s + dp[u][i]) % mod;
    // }
    // printf(": %d\n", s);
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    init();
    scanf("%d%d", &c, &t);
    while (t--) {
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) {
            G[i].clear();
            for (int j = 0; j <= n; j++) {
                dp[i][j] = 0;
            }
        }
        for (int i = 1; i < n; i++) {
            scanf("%d%d", &u, &v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        ans = 0;
        dfs(1, -1);
        printf("%d\n", ans);
    }
    return 0;
}
