#include <bits/stdc++.h>

using namespace std;

#define ll long long

const int N = 5005;
const int mod = 998244353;

ll f[N][N], ans, g[N], p[N], inv[N];
int sz[N], len[N], c, T, n;
vector<int> e[N];

ll ksm(ll a, int b) {
    ll res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        b >>= 1;
        a = a * a % mod;
    }
    return res;
}

void dfs(int u, int fa) {
    sz[u] = 1;
    ll sum = 0; int mx = 0, son = 0;
    for (int v : e[u]) if (v != fa) {
        son++;
        dfs(v, u);
        sum += p[v];
        sz[u] += sz[v];
        mx = max(mx, len[v]);
    }
    len[u] = mx + 1;
    if (son == 0) return f[u][1] = 1, void();
    for (int t : e[u]) if (t != fa) {
        g[0] = 1;
        int all = 0;
        for (int v : e[u]) if (v != fa) {
            if (v == t) continue;
            for (int i = 0; i <= all; i++) {
                for (int j = 0; j <= len[v]; j++) {
                    (p[i + j] += g[i] * f[v][j]) %= mod;
                }
            }
            all += len[v];
            for (int i = 0; i <= all; i++) g[i] = p[i], p[i] = 0;
        }
        // if (u == 1) {
        //     printf("the t is: %d\n", t);
        //     for (int i = 0; i <= all; i++) {
        //         printf("%d ", g[i]);
        //     }
        //     printf("\n");
        // }
        for (int i = 0; i <= all; i++) {
            if (!g[i]) continue;
            for (int j = 0; j <= len[t]; j++) {
                if (!f[t][j]) continue;
                ll tmp = f[t][j] * j % mod * inv[j + i] % mod * g[i] % mod;
                (f[u][j + 1] += tmp) %= mod;
                // if (tmp) printf("!!: %d %d %d\n", f[t][j], j + i, g[i]);
                (ans += (sz[u] - sz[t] - 1) * tmp) %= mod;
            }
        }
        memset(g, 0, sizeof(g));
        for (int i = 0; i <= all; i++) g[i] = 0;
    }
    // printf("ans chenge: %d %d\n", u, ans);
    // printf("NodeL %d\n", u);
    // for (int i = 1; i <= len[u]; i++) {
    //     printf("%d ", f[u][i]);
    // }
    // printf("\n");
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    inv[0] = inv[1] = 1;
    for (int i = 2; i < N; i++) {
        inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    }
    scanf("%d%d", &c, &T);
    while (T--) {
        scanf("%d", &n);
        memset(g, 0, sizeof(g));
        memset(f, 0, sizeof(f));
        ans = 0;
        for (int i = 1; i < n; i++) {
            int a, b;
            scanf("%d%d", &a, &b);
            e[a].push_back(b);
            e[b].push_back(a);
        }
        dfs(1, 0);
        printf("%lld\n", ans);
        for (int i = 1; i <= n; i++) e[i].clear();
    }
    return 0;
}