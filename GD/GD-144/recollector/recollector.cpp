#include <bits/stdc++.h>

using namespace std;

constexpr int N = 5005, mod = 998244353;

int qpow(int a, int b) {
    int res = 1;
    for (; b; b >>= 1, a = 1ll * a * a % mod)
        if (b & 1) res = 1ll * res * a % mod;
    return res;
}

int n;
vector<int> g[N];

int dep[N], siz[N];

int mxdep[N];
int len[N];

int ans;

void dfs(int u, int fa) {
    siz[u] = 1;
    mxdep[u] = dep[u] = dep[fa] + 1;
    int sum = 0;
    for (auto v: g[u]) {
        if (v == fa) continue;
        dfs(v, u);
        mxdep[u] = max(mxdep[u], mxdep[v]);
        siz[u] += siz[v];
        len[v] = mxdep[v] - dep[u];
        sum += len[v];
    }
    // debug("calculating at node %d\n", u);
    for (auto v: g[u]) {
        if (v == fa) continue;
        int p = 1ll * (sum - len[v]) * qpow(sum, mod - 2) % mod;

        // debug("v = %d, p = %d/%d\n", v, sum - len[v], sum);

        ans = (ans + 1ll * siz[v] * p) % mod;
        // debug("ans += %d * %d/%d\n", siz[v], sum - len[v], sum);
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // debug("%d/%d = %d\n", 117, 20, 117ll * qpow(20, mod - 2) % mod);
    // debug("%d/%d = %d\n", 8, 3, 8ll * qpow(3, mod - 2) % mod);
    int cid, tt;
    cin >> cid >> tt;
    while (tt--) {
        cin >> n;
        for (int i = 1, u, v; i < n; i++) {
            cin >> u >> v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }

        ans = 0;
        dfs(1, 0);

        cout << ans << "\n";

        for (int i = 1; i <= n; i++)
            g[i].clear();
    }
    return 0;
}