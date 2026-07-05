#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 5005, MOD = 998244353;
int n;
vector<int> t[MAXN], chd[MAXN];
int sz[MAXN], mxdep[MAXN];
int f[MAXN][MAXN], fsum[MAXN], g[MAXN][MAXN], gsum[MAXN], dp[MAXN][MAXN];
int inv[MAXN], ans;
ll qpow(ll b, ll e) {
    b %= MOD;
    ll res = 1;
    while (e) {
        if (e & 1) {
            res = res * b % MOD;
        }
        b = b * b % MOD;
        e >>= 1;
    }
    return res;
}
void dfs(int u, int fu) {
    sz[u] = 1;
    mxdep[u] = 1;
    for (int v : t[u]) {
        if (v != fu) {
            dfs(v, u);
            chd[u].push_back(v);
            sz[u] += sz[v];
            mxdep[u] = max(mxdep[u], mxdep[v] + 1);
        }
    }
    if (chd[u].empty()) {
        dp[u][1] = 1;
        return;
    }
    f[0][0] = 1;
    fsum[0] = 0;
    for (int i = 0; i < (int)chd[u].size(); i++) {
        int v = chd[u][i];
        fsum[i + 1] = fsum[i] + mxdep[v];
        for (int j = 0; j <= fsum[i + 1]; j++) {
            f[i + 1][j] = 0;
            for (int ii = 0; ii <= fsum[i] && ii <= j; ii++) {
                f[i + 1][j] = (f[i + 1][j] + (ll)f[i][ii] * dp[v][j - ii] % MOD) % MOD;
            }
        }
    }
    gsum[(int)chd[u].size() + 1] = 0;
    g[(int)chd[u].size() + 1][0] = 1;
    for (int i = (int)chd[u].size() - 1; i >= 0; i--) {
        int v = chd[u][i];
        gsum[i + 1] = gsum[i + 2] + mxdep[v];
        for (int j = 0; j <= gsum[i + 1]; j++) {
            g[i + 1][j] = 0;
            for (int ii = 0; ii <= gsum[i + 2] && ii <= j; ii++) {
                g[i + 1][j] = (g[i + 1][j] + (ll)g[i + 2][ii] * dp[v][j - ii] % MOD) % MOD;
            }
        }
    }
    for (int j = 0; j <= mxdep[u]; j++) {
        dp[u][j] = 0;
    }
    for (int i = 1; i <= (int)chd[u].size(); i++) {
        int v = chd[u][i - 1];
        for (int j = 1; j <= mxdep[u]; j++) {
            int p = 0;
            for (int ii = 0; ii <= fsum[i - 1]; ii++) {
                for (int jj = 0; jj <= gsum[i + 1]; jj++) {
                    p = (p + (ll)f[i - 1][ii] * g[i + 1][jj] % MOD * (j - 1) % MOD * inv[ii + jj + j - 1] % MOD) % MOD;
                }
            }
            ans = (ans + (ll)(MOD + 1 - p) % MOD * dp[v][j - 1] % MOD * sz[v] % MOD) % MOD;
            dp[u][j] = (dp[u][j] + (ll)p * dp[v][j - 1] % MOD) % MOD;
        }
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        t[i].clear();
        chd[i].clear();
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) {
        inv[i] = qpow(i, MOD - 2);
    }
    ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            dp[i][j] = 0;
        }
    }
    dfs(1, 0);
    cout << ans << '\n';
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int c, T;
    cin >> c >> T;
    while (T--) {
        solve();
    }
    return 0;
}