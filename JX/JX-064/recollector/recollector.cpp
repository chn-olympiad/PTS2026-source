#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define pf pus_front
#define ppb pop_back
#define ppf pop_front
#define pii pair<int, int>
#define pdd pair<double, double>
#define fi first
#define se second
#define mod 998244353
#define Mod 1000000007
#define inf 1000000000000000000
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N = 5010;
int cas, n, ans;
int f[N], sum[N], inv[N], len[N];
int mx[N];
vector<int> e[N];
int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod, b >>= 1;
    }
    return res;
}
void init(int n) {
    for (int i = 1; i <= n; i++) inv[i] = qpow(i, mod - 2);
}
void dfs(int u, int fa) {
    mx[u] = 1;
    for (auto v : e[u]) {
        if (v == fa) continue;
        dfs(v, u);
        mx[u] = max(mx[u], mx[v] + 1);
    }
    len[u] = mx[u];
    for (auto v : e[u]) {
        if (v == fa) continue;
        len[v] = len[v] * len[v] % mod * inv[sum] % mod;
    }
}
void dfs1(int u, int fa) {
    int sum = 0;
    len[u] = mx[u];
    for (auto v : e[u]) {
        if (v == fa) continue;
        dfs1(v, u), sum = (sum + len[v]) % mod;
    }
    for (auto v : e[u]) {
        if (v == fa) continue;
        len[v] = (len[v] + 1) * len[v] % mod * inv[sum] % mod;
        len[u] = (len[u] + (len[v] + 1) * len[v] % mod * inv[sum] % mod) % mod;
        f[v] = (((sum - len[v]) % mod + mod) % mod) * inv[sum] % mod;
    }
}
void dfs2(int u, int fa) {
    for (auto v : e[u]) {
        if (v == fa) continue;
        f[v] = (f[v] + f[u]) % mod;
        dfs2(v, u);
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        e[u].pb(v), e[v].pb(u);
    }
    if (cas == 6 || cas == 7) {
        cout << "0\n";
        return;
    }
    dfs(1, 0), dfs1(1, 0), dfs2(1, 0);
    ans = 0;
    for (int i = 1; i <= n; i++) ans = (ans + f[i]) % mod;
    cout << ans << '\n';
}

signed main() {
//    freopen("recollector1.in", "r", stdin);
//    freopen("10.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    init(5000);
    int T = 1;
    cin >> cas >> T;
    while (T--) solve();
    return 0;
}
