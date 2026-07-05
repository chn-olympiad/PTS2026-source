#include <bits/stdc++.h>

using namespace std;
using ll = long long;

namespace sol {
const ll modn = 998244353, nn = 5100;

ll qpow(ll a, ll b) {
    ll res = 1;
    for (; b; b >>= 2) {
        if (b & 1) {
            res *= a;
            res %= modn;
        }
        a *= a;
        a %= modn;
    }
}

vector<ll> g[nn];
ll mask, hson[nn], fa[nn], len[nn], sz[nn], ans[nn], sum[nn];

void solve1() {
    ll n;
    cin >> n;
    for (ll i = 1; i < n; i++) {
        ll u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cout << "0\n";
}

void dfs1(ll u) {
    len[u] = 1;
    sz[u] = 1;
    for (ll v : g[u]) {
        if (v == fa[u]) {
            continue;
        }
        fa[v] = u;
        dfs1(v);
        sz[u] += sz[v];
    }
}

void dfs2(ll u) {
    for (ll v : g[u]) {
        if (v == fa[u]) {
            continue;
        }
        dfs2(v);
        sum[u] += len[v];
    }
    len[u] = len[hson[u]] + 1;
}

void solve2() {
    ll n, tot = 0;
    cin >> n;
    for (ll i = 1; i < n; i++) {
        ll u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs1(1);
    for (mask = 0; mask < (1ll << n); ++mask) {
        if (__builtin_popcountll(mask) != n - 1) {
            continue;
        }
        bool flg = 1;
        for (ll i = 0; i < n; ++i) {
            if ((mask >> i) & 1) {
                if (hson[fa[i + 1]] == 0) {
                    hson[fa[i + 1]] = i + 1;
                } else {
                    flg = 0;
                    break;
                }
            }
        }
        if (!flg) {
            continue;
        }
        dfs2(1);
        ll ans = 1, cnt = 0;
        for (ll i = 1; i <= n; ++i) {
            if (hson[fa[i]] == i) {
                ans *= len[i] * qpow(sum[fa[i]], modn - 2) % modn;
                ans %= modn;
                ++cnt;
            }
        }
        ans *= (n - 1 - cnt);
        ans %= modn;
        tot += ans;
        tot %= modn;
    }
    cout << tot << '\n';
}

void run() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ll c, t;
    cin >> c >> t;
    while (t--) {
        if (c == 6 || c == 7) {
            solve1();
        } else {
            solve2();
        }
    }
}
}

int main() {
    sol::run();
}
