#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll mod = 998244353;
const int N = 5005;
int n, h[N], sz[N];
int f[N][N], g[N][N], s[N][N], s2[N][N];
ll inv[N], p[N], sum[N], tmp[N];
vector<int> e[N], e2[N];
ll qpow(ll a, ll b) {
    ll res = 1;
    while (b) {
        if (b & 1)
            res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
void init(int u, int fa) {
    for (auto v : e2[u]) {
        if (v == fa)
            continue;
        e[u].push_back(v);
        init(v, u);
    }
}
void dfs(int u, int fa) {
    h[u] = 1;
    for (auto v : e[u]) {
        dfs(v, u);
        h[u] = max(h[u], h[v] + 1);
    }
    s[0][0] = g[u][0] = 1;
    for (int t = 0, v; t < e[u].size(); t++) {
        v = e[u][t];
        for (int i = 0; i <= sz[u]; i++) {
            for (int j = 1; j <= h[v]; j++)
               tmp[i + j] = (tmp[i + j] + 1ll * g[u][i] * f[v][j]) % mod;
        }
        sz[u] += sz[v];
        for (int i = 0; i <= sz[u]; i++)
            s[t][i] = g[u][i] = tmp[i], tmp[i] = 0;
    }
    for (int i = 0; i <= sz[u]; i++)
        g[u][i] = 0;
    s2[e[u].size()][0] = g[u][0] = 1;
    sz[u] = 0;
    for (int t = e[u].size() - 1, v; t >= 0; t--) {
        v = e[u][t];
        for (int i = 0; i <= sz[u]; i++) {
            for (int j = 1; j <= h[v]; j++)
               tmp[i + j] = (tmp[i + j] + 1ll * g[u][i] * f[v][j]) % mod;
        }
        sz[u] += sz[v];
        for (int i = 0; i <= sz[u]; i++)
            s2[t][i] = g[u][i] = tmp[i], tmp[i] = 0;
    }
    for (int nsz = 0, t = 0, v; t < e[u].size(); t++) {
        v = e[u][t];
        if (t == 0) {
            for (int i = 0; i <= sz[u]; i++)
                tmp[i] = s2[t + 1][i];
        }
        else if (t == e[u].size() - 1) {
            for (int i = 0; i <= sz[u]; i++)
                tmp[i] = s[t - 1][i];
        }
        else {
            for (int i = 0; i <= nsz; i++) {
                for (int j = 0; j <= sz[u] - nsz - sz[v]; j++)
                    tmp[i + j] = (tmp[i + j] + s[t - 1][i] * s2[t + 1][j] % mod) % mod;
            }
        }
        for (int i = 1; i <= h[v]; i++) {
            for (int j = i; j <= sz[u]; j++)
                p[v] = (p[v] + 1ll * f[v][i] * tmp[j - i] % mod * i % mod * inv[j] % mod) % mod;
        }
        for (int i = 1; i <= h[v]; i++)
            f[u][i + 1] = (f[u][i + 1] + 1ll * f[v][i] * p[v]) % mod;
        for (int i = 0; i <= sz[u]; i++)
            tmp[i] = 0;
        nsz += sz[v];
    }
    sz[u]++;
    for (int i = 0; i <= e[u].size(); i++) {
        for (int j = 0; j <= sz[u]; j++)
            s[i][j] = s2[i][j] = 0;
    }
    if (e[u].size() == 0)
        f[u][1] = 1;
}
void dfs2(int u, int fa) {
    sum[u] = sum[fa] + (mod + 1 - p[u]) % mod;
    for (auto v : e[u]) {
        if (v == fa)
            continue;
        dfs2(v, u);
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        e2[u].push_back(v), e2[v].push_back(u);
    }
    for (int i = 1; i <= n; i++)
        inv[i] = qpow(i, mod - 2);
    init(1, 0);
    dfs(1, 0), p[1] = 1;
    dfs2(1, 0);
    ll ans = 0;
    for (int i = 1; i <= n; i++)
        ans = (ans + sum[i]) % mod;
    cout << ans << '\n';
    for (int i = 1; i <= n; i++) {
        e2[i].clear(), e[i].clear(), sz[i] = h[i] = p[i] = sum[i] = 0;
        for (int j = 0; j <= n; j++)
            s[i][j] = s2[i][j] = f[i][j] = g[i][j] = 0;
    }
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T >> T;
    while (T--)
        solve();
    return 0;
}
/*
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/