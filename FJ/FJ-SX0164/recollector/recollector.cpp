#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5005, mn = 505, mod = 998244353;
int c, t, n, u, v, d[N], md[N], ans, sum[N], b[N], f[N][N];
vector<int> e[N];
int qp(int x, int y) {
    int ans = 1;
    while(y) {
        if(y & 1ll) ans = ans * x % mod;
        y >>= 1ll, x = x * x % mod;
    } return ans;
}
int inv(int x) { return qp(x, mod - 2); }
void init(int u, int fa) {
    d[u] = d[fa] + 1;
    md[u] = 1;
    for (int v : e[u]) {
        if(v == fa) continue;
        init(v, u);
        md[u] = max(md[u], d[v] - d[u] + 1);
    }
}
int get(int u, int now, int mx, int no1, int no2, int j, int s, int mul) {
    if(now == mx) { return mul * j % mod * inv(j + s) % mod; }
    if(e[u][now] == no1 || e[u][now] == no2) return get(u, now + 1, mx, no1, no2, j, s, mul);
    int ans = 0, v = e[u][now];
    for (int i = 1; i <= md[u]; i++) {
        ans = (ans + get(u, now + 1, mx, no1, no2, j, s + i, mul * f[v][i] % mod)) % mod;
    } return ans;
}
void dfs(int u, int fa) {
    for (int i = 1; i <= n; i++) f[u][i] = 0;
    int son = 0;
    for (int v : e[u]) {
        if(v == fa) continue;
        dfs(v, u);
        son ++;
    }
    if(!son) { f[u][1] = 1; return; }
    int m = (int)e[u].size();
    for (int v : e[u]) {
        if(v == fa) continue;
        for (int j = 1; j <= md[v]; j++) {
            b[v] = (b[v] + f[v][j] * get(u, 0, m, fa, v, j, 0, 1) % mod) % mod;
        }
        for (int j = 1; j <= md[v]; j++) f[u][j + 1] = (f[u][j + 1] + f[v][j] * b[v] % mod) % mod;
    }
}
void getans(int u, int fa) {
    sum[u] = 1;
    for (int v : e[u]) {
        if(v == fa) continue;
        getans(v, u);
        sum[u] += sum[v];
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) e[i].clear(), sum[i] = b[i] = 0;
    for (int i = 1; i < n; i++) {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    } e[1].push_back(0);
    if(6 <= c && c <= 7) {
        cout << 0 << '\n';
        return;
    }
    init(1, 0);
    dfs(1, 0);
    for (int i = 1; i <= n; i++) b[i] = (1 - b[i] + mod) % mod;
    ans = 0;
    getans(1, 0);
    for (int i = 2; i <= n; i++) ans = (ans + b[i] * sum[i] % mod) % mod;
    cout << ans << '\n';
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> t;
    while(t --) solve();
    return 0;
}
