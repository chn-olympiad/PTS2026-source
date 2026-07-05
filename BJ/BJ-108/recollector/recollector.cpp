#include <bits/stdc++.h>
using namespace std;
constexpr unsigned N = 5005;
unsigned ID, T, n, u, v;
unsigned tot, head[N], nxt[N << 1], to[N << 1];
inline void addedge(unsigned x, unsigned y) {
    tot++, nxt[tot] = head[x], head[x] = tot, to[tot] = y;
}
constexpr unsigned mod = 998244353;
unsigned inv_[N << 1];
inline unsigned Inv(unsigned x) {
    unsigned n = mod - 2;
    unsigned res = 1;
    while (n) {
        if (n & 1) res = 1LL * res * x % mod;
        x = 1LL * x * x % mod, n >>= 1;
    }
    return res;
}
unsigned sz[N], maxlen[N], Smax[N];
unsigned long long dp[N][N], f[N][N], sum[N][N];
void Dfs(unsigned x, unsigned fa) {
    sz[x] = maxlen[x] = 1;
    if (!nxt[head[x]] && to[head[x]] == fa) {
        dp[x][1] = 1;
        return;
    }
    for (unsigned i = head[x]; i != 0; i = nxt[i]) {
        unsigned y = to[i];
        if (y == fa) continue;
        Dfs(y, x);
        sz[x] += sz[y];
        maxlen[x] = max(maxlen[x], maxlen[y] + 1);
    }
    for (unsigned i = head[x]; i != 0; i = nxt[i]) {
        unsigned y = to[i];
        if (y == fa) continue;
        unsigned id = 0;
        Smax[y] = 0;
        f[0][0] = 1;
        for (unsigned i = head[x]; i != 0; i = nxt[i]) {
            unsigned z = to[i];
            if (z == y || z == fa) continue;
            id++;
            Smax[y] += maxlen[z];
            for (unsigned s = id; s <= Smax[y]; s++) {
                f[id][s] = 0;
                for (unsigned j = max(Smax[y] - maxlen[z], s) - (Smax[y] - maxlen[z]); j <= maxlen[z] && j <= s - id + 1; j++) {
                    f[id][s] = (f[id][s] + f[id - 1][s - j] * dp[z][j]) % mod;
                }
            }
        }
        for (unsigned s = id; s <= Smax[y]; s++) sum[y][s] = f[id][s];
        for (unsigned j = 1; j <= maxlen[y]; j++) {
            unsigned Sum = 0;
            for (unsigned s = id; s <= Smax[y]; s++)
                Sum = (Sum + sum[y][s] * inv_[j + s]) % mod;
            dp[x][j + 1] = (dp[x][j + 1] + j * dp[y][j] % mod * Sum) % mod;
        }
    }
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
    cin >> ID >> T;
    for (unsigned i = 1; i <= 10000; i++) inv_[i] = Inv(i);
    while (T--) {
        cin >> n;
        tot = 0;
        memset(head, 0, sizeof head);
        memset(dp, 0, sizeof dp);
        memset(sum, 0, sizeof sum);
        for (unsigned i = 1; i < n; i++) {
            cin >> u >> v;
            addedge(u, v), addedge(v, u);
        }
        Dfs(1, 0);
        unsigned ans = 0;
        for (unsigned x = 2; x <= n; x++) {
            unsigned pr = 0;
            for (unsigned t = 0; t <= Smax[x]; t++) {
                unsigned res = 0;
                for (unsigned j = 1; j <= maxlen[x]; j++)
                    res = (res + dp[x][j] * j % mod * inv_[j + t]) % mod;
                pr = (pr + res * sum[x][t]) % mod;
//                printf("x = %d, t = %d, sum[x][t] = %d, res = %d\n", x, t, sum[x][t], res);
            }
            ans = (ans + 1LL * (mod + 1 - pr) * sz[x]) % mod;
//            printf("pr(%d) = %d\n", x, pr);
        }
        cout << ans << endl;
    }
    return 0;
}
