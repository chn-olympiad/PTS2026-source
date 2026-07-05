#include <bits/stdc++.h>

#define debug(x) (cout << #x << " " << x << "\n");

using namespace std;

using ll = long long;

const int N = 1e5 + 5;

ll n, c, m;

vector<ll> nbr[N], val[N];

ll cmp(vector<ll> a, vector<ll> b) {
    for (ll i = 0; i < min(a.size(), b.size()); i++) {
        if (a[i] < b[i]) return 1;
        if (a[i] > b[i]) return 0;
    }
    if (a.size() == b.size()) return 0;
    return a.size() < b.size();
}

void dfs(ll cur, ll fa) {
    for (auto nxt : nbr[cur]) if (nxt != fa) {
        dfs(nxt, cur);
        for (auto v : val[nxt]) val[cur].emplace_back(v);
    }
    if (val[cur].empty()) val[cur].emplace_back(0);
}

int main() {
    freopen("industry1.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> n;
    for (ll i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        nbr[u].emplace_back(v);
        nbr[v].emplace_back(u);
    }
    cin >> m;
    while (m --) {
        ll s, t, Ox, Oy, r;
        cin >> s >> t >> Ox >> Oy >> r;
        dfs(s, 0);
        ll ans = 1;
        for (ll i = 1; i <= n; i++) {
            ans += cmp(val[t], val[i]);
        }
        cout << (ans <= r ? 1 : 0) << "\n";
    }
    return 0;
}