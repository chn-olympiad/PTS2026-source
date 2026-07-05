/*
Why T1 is expectation?????
What can I say?
8 points! How red I am!
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005, M = N << 1 | 1, mod = 998244353;
int n, T, c, h[N], e[M], ne[M], idx;
int siz[N], son[N], dep[N], f[N];
double dp[N];
void add(int a, int b) {
    e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;
}
int qik(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
void dfs1(int u, int fa) {
    siz[u] = dep[u] = 1;
    for (int i = h[u]; ~i; i = ne[i]) {
        int j = e[i];
        if (j == fa) continue;
        dfs1(j, u);
        siz[u] += siz[j];
        if (siz[j] > siz[son[u]]) son[u] = j;
        // dep[u] = max(dep[u], dep[j] + 1);
    }
    dep[u] = dep[son[u]] + 1;
}
void dfs_dp(int u, int fa) {
    int sum = 0;
    for (int i = h[u]; ~i; i = ne[i]) if (e[i] != fa) sum += dep[e[i]];
    for (int i = h[u]; ~i; i = ne[i]) {
        int j = e[i];
        if (j == fa) continue;
        f[j] = (f[u] * dep[j] % mod * qik(sum, mod - 2) % mod + (f[u] + 1) * (sum - dep[j]) % mod * qik(sum, mod - 2)) % mod;
        dp[j] = dp[u] * dep[j] / sum + (dp[u] + 1) * (sum - dep[j]) / sum;
        dfs_dp(j, u);
    }
}
signed main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    while (T -- ) {
        memset(h, -1, sizeof h);
        cin >> n;
        for (int i = 1; i < n; i ++ ) {
            int a, b; cin >> a >> b;
            add(a, b), add(b, a);
        }
        dfs1(1, 0);
        dfs_dp(1, 0);
        int ans = 0;
        for (int i = 1; i <= n; i ++ ) ans = (ans + f[i]) % mod;
        cout << ans << '\n';
        // for (int i = 1; i <= n; i ++ ) cout << dp[i] << '\n';
    }
    return 0;
}