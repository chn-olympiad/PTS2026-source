#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;
using ull = unsigned long long;

const int kn = 5010, mod = 998244353;
int n, inv[kn];
vector<int> graph[kn];
int h[kn], siz[kn];
int dp[kn][kn], ans, f[kn], g[kn];

int modpow(int b, ll e) {
    int ans = 1;
    for (; e > 0; e >>= 1) {
        if (e & 1)
            ans = (ll)ans * b % mod;
        b = (ll)b * b % mod;
    }
    return ans;
}

int modinv(int a) {
    return modpow(a, mod - 2);
}

template <class F>
int fast_sum(int l, int r, ull ans, F get) {
    for (; l + 17 <= r; l += 18) {
        rep (i, l, l + 17)
            ans += get(i);
        ans %= mod;
    }
    rep (i, l, r)
        ans += get(i);
    return ans % mod;
}

void dfs(int u, int fa) {
    h[u] = siz[u] = 1;
    for (int v : graph[u])
        if (v != fa) {
            dfs(v, u);
            h[u] = max(h[u], h[v] + 1);
            siz[u] += siz[v];
        }
    if (sz(graph[u]) == 1) {
        dp[u][1] = 1;
        return;
    }
    memset(f, 0, sizeof(f));
    f[0] = 1;
    int sum = 0;
    for (int v : graph[u]) {
        if (v == fa)
            continue;
        for (int i = sum + h[v]; i >= 0; --i) {
            f[i] = fast_sum(max(1, i - sum), min(i, h[v]), 0, [&](int j) -> ull {
                return (ull)dp[v][j] * f[i - j];
            });
        }
        sum += h[v];
    }
    for (int v : graph[u]) {
        if (v == fa)
            continue;
        assert(dp[v][h[v]]);
        int mul = modinv(dp[v][h[v]]);
        for (int i = sum; i >= h[v]; --i) {
            int res = fast_sum(max(0, i - (sum - h[v])), min(i, h[v] - 1), f[i], [&](int j) -> ull {
                return (ull)(mod - dp[v][j]) * g[i - j];
            });
            g[i - h[v]] = (ll)res * mul % mod;
        }
        int tot = 0;
        rep (i, 1, h[v]) {
            int prob = fast_sum(0, sum - h[v], 0, [&](int j) -> ull {
                return (ull)g[j] * inv[i + j];
            });
            prob = (ll)prob * i % mod * dp[v][i] % mod;
            dp[u][i + 1] = (dp[u][i + 1] + prob) % mod;
            tot = (tot + prob) % mod;
        }
        ans = (ans + (ll)(mod + 1 - tot) * siz[v]) % mod;
    }
    // cerr << "u: " << u << " h[u] before trim: " << h[u] << "\n";
    // cerr << "dp[u]: ";
    // rep (i, 1, h[u])
    //     cerr << dp[u][i] << " \n"[i == h[u]];
    while (h[u] >= 1 && !dp[u][h[u]])
        --h[u];
    assert(h[u] >= 1);
}

void proc() {
    cin >> n;
    // cerr << "n: " << n << "\n";
    if (n == 1) {
        cout << 0 << "\n";
        return;
    }
    rep (i, 1, n)
        graph[i].clear();
    rep (i, 1, n - 1) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    inv[1] = 1;
    rep (i, 2, n)
        inv[i] = (ll)inv[mod % i] * (mod - mod / i) % mod;
    memset(dp, 0, sizeof(dp));
    ans = 0;
    dfs(1, 0);
    cout << ans << "\n";
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c, t;
    cin >> c >> t;
    while (t--)
        proc();
}