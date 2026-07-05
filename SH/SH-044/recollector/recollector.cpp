#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 5010;
const int P = 998244353;
std::vector<int> G[N];
int c, T, n, u, v, cnt, L[N], R[N];
int E[N], dp[N][N], fac[N], ifac[N], inv[N];
inline void range_add(int l, int r, int v) {
    if (l > r) return;
    E[l] = (E[l] + v) % P;
    E[r + 1] = (E[r + 1] + P - v) % P; 
}
inline i64 power(i64 base, i64 k) {
    i64 ans = 1;
    while (k > 0) {
        if (k & 1) ans = ans * base % P;
        k >>= 1, base = base * base % P;
    }
    return ans;
}
inline void chkmax(int &x, int y) {
    if (x < y) x = y;
}
inline void add(int &x, i64 y) { x = (x + y) % P; }
void dfs1(int x, int fa) {
    L[x] = ++cnt;
    for (auto &y : G[x]) {
        if (y != fa) dfs1(y, x);
    }
    R[x] = cnt;
}
int pre[N][N], suf[N][N], mx[N], r[N];
void dfs2(int x, int fa) {
    if (fa != 0 && G[x].size() == 1) {
        dp[x][1] = mx[x] = 1;
        return;
    }
    int tot = 0;
    std::vector<int> ch{0};
    for (auto &y : G[x]) {
        if (y == fa) continue;
        dfs2(y, x), chkmax(mx[x], mx[y] + 1);
        tot += mx[y], ch.push_back(y); 
    }
    const int k = ch.size() - 1;
    for (int i = 0; i <= k + 1; i++) {
        for (int j = 0; j <= tot; j++) {
            pre[i][j] = suf[i][j] = 0;
        }
    }
    pre[0][0] = suf[k + 1][0] = 1;
    for (int i = 1; i <= k; i++) {
        const int u = ch[i];
        for (int j = 0; j <= tot; j++) {
            if (pre[i - 1][j] == 0) continue;
            int ub = min(mx[u], tot - j);
            for (int k = 0; k <= ub; k++) {
                add(pre[i][j + k], 1ll * dp[u][k] * pre[i - 1][j]);                 
            }
        }
    }
    for (int i = k; i >= 1; i--) {
        const int u = ch[i];
        for (int j = 0; j <= tot; j++) {
            if (suf[i + 1][j] == 0) continue;
            int ub = min(mx[u], tot - j);
            for (int k = 0; k <= ub; k++) {
                add(suf[i][j + k], 1ll * dp[u][k] * suf[i + 1][j]);                 
            }
        }
    }
    for (int i = 1; i <= k; i++) {
        const int u = ch[i];
        for (int j = 0; j <= tot; j++) r[j] = 0;
        for (int j = 0; j <= tot; j++) {
            if (pre[i - 1][j] == 0) continue;
            for (int k = 0; k + j <= tot; k++) {
                add(r[j + k], 1ll * pre[i - 1][j] * suf[i + 1][k]);
            }
        }
        i64 sp = 0;
        for (int s = 0; s <= tot; s++) {
            if (r[s] == 0) continue;
            int ub = min(mx[u], tot - s);
            for (int l = 1; l <= ub; l++) {
                int p = 1ll * r[s] * dp[u][l] % P * l % P * inv[s + l] % P; 
                add(dp[x][l + 1], p), sp += p;
            }
        }
        sp %= P;
        range_add(L[x] + 1, L[u] - 1, sp);
        range_add(R[u] + 1, R[x], sp);
    }
}
inline void solve(void) {
    cin >> n, fac[0] = 1, cnt = 0;
    for (int i = 1; i <= n; i++) {
        G[i].clear(), E[i] = mx[i] = 0;
        fac[i] = 1ll * fac[i - 1] * i % P;
        for (int j = 1; j <= n; j++) {
            dp[i][j] = 0;
        }
    }
    ifac[n] = power(fac[n], P - 2);
    for (int i = n; i >= 1; i--) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
        inv[i] = 1ll * ifac[i] * fac[i - 1] % P;
    }
    for (int i = 1; i < n; i++) {
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if (n == 1) {
        cout << "0\n";
        return;
    }
    int ans = 0;
    dfs1(1, 0), dfs2(1, 0);
    for (int i = 1; i <= n; i++) {
        E[i] = (E[i] + E[i - 1]) % P;
    }
    for (int i = 1; i <= n; i++) {
        ans = (ans + E[i]) % P;
    }
    cout << ans << '\n';
}
inline void optimizeIO(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    optimizeIO(), cin >> c >> T;
    while (T--) solve();
    return 0;
}
