//GZ-025 贵阳市华师一学校 孙宇宸
#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ull = unsigned long long;
using pii = pair<ui, ui>;

constexpr ui N = 5000 + 10, P = 998'244'353;

ui qPow(ui a, ui b) {
    ui res = 1;
    for ( ; b; b >>= 1) {
        if (b & 1) {
            res = (ull)res * a % P;
        }
        a = (ull)a * a % P;
    }
    return res;
}

ui inv[N], a[N], pick[N], sz[N];
vector<ui> adj[N];
unordered_map<ui, ui> prob[N];

void solve() {
    ui n;
    cin >> n;
    for (ui i = 1; i <= n; ++i) {
        adj[i].clear();
        prob[i].clear();
        pick[i] = 0;
    }
    for (ui i = 1; i < n; ++i) {
        ui u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    auto redu = [](ui x) {
        return x >= P ? x - P : x;
    };
    auto add = [&](ui &x, ui y) {
        x = redu(x + y);
    };
    __uint128_t ans = 0;
    auto dfs = [&](auto &&self, ui u) -> void {
        sz[u] = 1;
        for (ui v : adj[u]) {
            adj[v].erase(find(adj[v].begin(), adj[v].end(), u));
            self(self, v);
            sz[u] += sz[v];
        }
        if (sz[u] == 1) {
            prob[u][1] = 1;
            return ;
        }
        ui s = (ui)adj[u].size();
        auto re = [&](auto &&rec, ui dep, ui p, ui sm) {
            if (dep == s) {
                for (ui i = 0; i < s; ++i) {
                    ui pr = (ull)a[i] * inv[sm] % P * p % P;
                    add(prob[u][a[i] + 1], pr);
                    add(pick[adj[u][i]], pr);
                }
                return ;
            }
            for (const auto &[key, val] : prob[adj[u][dep]]) {
                a[dep] = key;
                rec(rec, dep + 1, (ull)p * val % P, sm + key);
            }
        };
        re(re, 0, 1, 0);
    };
    dfs(dfs, 1);
    for (ui i = 2; i <= n; ++i) {
        ans += (P + 1 - pick[i]) * (ull)sz[i];
    }
    cout << (ui)(ans % P) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    for (ui i = 1; i < N; ++i) {
        inv[i] = qPow(i, P - 2);
    }

    ui c, t;
    cin >> c >> t;
    while (t--) {
        solve();
    }
    return 0;
}