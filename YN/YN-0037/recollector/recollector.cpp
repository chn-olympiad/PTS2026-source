#include <bits/stdc++.h>
using namespace std;

const int mod = 988244353;
int T, ans, f[5020], l[5020], dep[5020];
vector<pair<int, double>> tree[5020];

void dfs1(int u, int fa) {
    f[u] = fa;
    if (tree[u].size() == 1) {
        l[u] = 1;
        return;
    }
    for (auto v : tree[u]) {
        if (v.first == fa) continue;
        dfs1(v.first, u);
    }
}

void dfs2(int u) {
    int sum = 0;
    for (auto v : tree[u]) {
        if (v.first == f[u]) continue;
        dfs2(v.first);
        sum += l[v.first];
    }
    for (auto v : tree[u]) {
        if (v.first == f[u]) continue;
        v.second = l[v.first] / sum;
        l[u] = max(l[u], l[v.first] + 1);
    }
}

void dfs(int u) {
    for (auto v : tree[u]) {
        if (v.first == f[u]) continue;
        for (int i = 0; i <= l[u]; i++) {
            (ans += v.second * l[v.first]) %= mod;
        }
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int c;
    cin >> c >> T;
    while (T--) {
        int n;
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            tree[u].push_back({v, 0});
            tree[v].push_back({u, 0});
        }

        dfs1(1, 0);
        dfs2(1);

        for (int i = 2; i <= n; i++) {
            dfs(i);
            ans %= mod;
        }

        cout << (int)ans % mod << '\n';
    }

    return 0;
}
